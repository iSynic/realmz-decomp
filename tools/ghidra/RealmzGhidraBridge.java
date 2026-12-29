// Persistent local JSON-RPC bridge for the Realmz122 Ghidra 12.2 project.
// Keeps a warm DecompInterface on 68000:BE:32:Mac for sub-100ms queries and
// persists symbol renames/comments directly into build/ghidra_projects/Realmz122.
//
// Usage:
//   analyzeHeadless.bat build\ghidra_projects Realmz122 -process realmz_122.elf \
//     -noanalysis -scriptPath tools\ghidra -postScript RealmzGhidraBridge.java 18422
//@category Realmz

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.util.LinkedHashSet;
import java.util.Set;

import com.google.gson.Gson;
import com.google.gson.JsonArray;
import com.google.gson.JsonElement;
import com.google.gson.JsonObject;
import com.google.gson.JsonParser;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.CommentType;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolTable;

public class RealmzGhidraBridge extends GhidraScript {
    private static final Gson GSON = new Gson();
    private DecompInterface decomp;
    private volatile boolean running = true;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        int port = (args.length > 0 && !args[0].trim().isEmpty())
            ? Integer.parseInt(args[0].trim())
            : 18422;

        decomp = new DecompInterface();
        decomp.toggleCCode(true);
        decomp.toggleSyntaxTree(false);
        decomp.openProgram(currentProgram);

        try (ServerSocket server = new ServerSocket(port, 8, InetAddress.getByName("127.0.0.1"))) {
            println("REALMZ_GHIDRA_BRIDGE_READY port=" + port);
            while (running && !monitor.isCancelled()) {
                try (Socket client = server.accept();
                     BufferedReader in = new BufferedReader(
                         new InputStreamReader(client.getInputStream(), StandardCharsets.UTF_8));
                     BufferedWriter out = new BufferedWriter(
                         new OutputStreamWriter(client.getOutputStream(), StandardCharsets.UTF_8))) {
                    String line;
                    while ((line = in.readLine()) != null) {
                        line = line.trim();
                        if (line.isEmpty()) continue;
                        JsonObject resp = handleRequest(line);
                        out.write(GSON.toJson(resp));
                        out.write('\n');
                        out.flush();
                        if (!running) break;
                    }
                } catch (Exception e) {
                    if (running) {
                        println("Bridge client error: " + e.getMessage());
                    }
                }
            }
        } finally {
            if (decomp != null) {
                decomp.dispose();
            }
        }
        println("REALMZ_GHIDRA_BRIDGE_STOPPED");
    }

    private JsonObject handleRequest(String raw) {
        JsonObject resp = new JsonObject();
        JsonElement idEl = null;
        try {
            JsonObject req = JsonParser.parseString(raw).getAsJsonObject();
            idEl = req.get("id");
            if (idEl != null) resp.add("id", idEl);
            String method = req.get("method").getAsString();
            JsonObject params = req.has("params") && req.get("params").isJsonObject()
                ? req.getAsJsonObject("params")
                : new JsonObject();

            JsonObject result;
            switch (method) {
                case "ping":
                    result = opPing();
                    break;
                case "list_functions":
                    result = opListFunctions(params);
                    break;
                case "decompile":
                    result = opDecompile(params);
                    break;
                case "disassemble":
                    result = opDisassemble(params);
                    break;
                case "xrefs":
                    result = opXrefs(params);
                    break;
                case "rename_symbol":
                    result = opRenameSymbol(params);
                    break;
                case "batch_rename":
                    result = opBatchRename(params);
                    break;
                case "set_comment":
                    result = opSetComment(params);
                    break;
                case "search_strings":
                    result = opSearchStrings(params);
                    break;
                case "read_bytes":
                    result = opReadBytes(params);
                    break;
                case "shutdown":
                    running = false;
                    result = new JsonObject();
                    result.addProperty("status", "shutting_down");
                    break;
                default:
                    throw new IllegalArgumentException("Unknown method: " + method);
            }
            resp.add("result", result);
        } catch (Exception e) {
            JsonObject err = new JsonObject();
            err.addProperty("message", e.getMessage() != null ? e.getMessage() : e.toString());
            err.addProperty("type", e.getClass().getSimpleName());
            resp.add("error", err);
        }
        return resp;
    }

    private Address resolveAddress(String target) {
        if (target == null || target.trim().isEmpty()) {
            throw new IllegalArgumentException("Missing target address or symbol name");
        }
        String t = target.trim();
        if (t.startsWith("0x") || t.startsWith("0X")) {
            return toAddr(Long.parseUnsignedLong(t.substring(2), 16));
        }
        if (t.matches("[0-9a-fA-F]{6,8}")) {
            return toAddr(Long.parseUnsignedLong(t, 16));
        }
        SymbolTable st = currentProgram.getSymbolTable();
        SymbolIterator it = st.getSymbols(t);
        if (it.hasNext()) {
            return it.next().getAddress();
        }
        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator fit = fm.getFunctions(true);
        while (fit.hasNext()) {
            Function f = fit.next();
            if (f.getName().equalsIgnoreCase(t)) {
                return f.getEntryPoint();
            }
        }
        throw new IllegalArgumentException("Could not resolve target: " + target);
    }

    private String blockNameFor(Address addr) {
        MemoryBlock blk = currentProgram.getMemory().getBlock(addr);
        return blk != null ? blk.getName() : "";
    }

    private String normalizeSegmentFilter(String seg) {
        if (seg == null) return "";
        String s = seg.trim().toLowerCase();
        if (s.isEmpty()) return "";
        if (s.startsWith("code ")) s = ".code" + s.substring(5).trim();
        else if (s.startsWith("code_")) s = ".code" + Integer.parseInt(s.substring(5).trim());
        else if (s.matches("\\d+")) s = ".code" + Integer.parseInt(s);
        return s;
    }

    private JsonObject opPing() {
        JsonObject out = new JsonObject();
        out.addProperty("program", currentProgram.getName());
        out.addProperty("language", currentProgram.getLanguageID().toString());
        out.addProperty("function_count", currentProgram.getFunctionManager().getFunctionCount());
        JsonArray blocks = new JsonArray();
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            JsonObject bo = new JsonObject();
            bo.addProperty("name", b.getName());
            bo.addProperty("start", "0x" + b.getStart().toString());
            bo.addProperty("size", b.getSize());
            bo.addProperty("execute", b.isExecute());
            blocks.add(bo);
        }
        out.add("blocks", blocks);
        return out;
    }

    private JsonObject opListFunctions(JsonObject params) {
        String segFilter = normalizeSegmentFilter(
            params.has("segment") ? params.get("segment").getAsString() : "");
        String nameFilter = params.has("name_contains")
            ? params.get("name_contains").getAsString().trim().toLowerCase()
            : "";
        int offset = params.has("offset") ? params.get("offset").getAsInt() : 0;
        int limit = params.has("limit") ? Math.min(500, params.get("limit").getAsInt()) : 100;

        JsonArray funcs = new JsonArray();
        int totalMatched = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext()) {
            Function f = it.next();
            String seg = blockNameFor(f.getEntryPoint());
            if (!segFilter.isEmpty() && !seg.equalsIgnoreCase(segFilter)) continue;
            if (!nameFilter.isEmpty() && !f.getName().toLowerCase().contains(nameFilter)) continue;

            if (totalMatched >= offset && funcs.size() < limit) {
                JsonObject fo = new JsonObject();
                fo.addProperty("name", f.getName());
                fo.addProperty("address", "0x" + f.getEntryPoint().toString());
                fo.addProperty("size", f.getBody().getNumAddresses());
                fo.addProperty("segment", seg);
                fo.addProperty("signature", f.getSignature().getPrototypeString());
                funcs.add(fo);
            }
            totalMatched++;
        }
        JsonObject out = new JsonObject();
        out.addProperty("total", totalMatched);
        out.addProperty("offset", offset);
        out.addProperty("returned", funcs.size());
        out.add("functions", funcs);
        return out;
    }

    private JsonObject opDecompile(JsonObject params) {
        String target = params.get("target").getAsString();
        int timeoutSec = params.has("timeout") ? params.get("timeout").getAsInt() : 45;
        Address addr = resolveAddress(target);
        Function func = currentProgram.getFunctionManager().getFunctionContaining(addr);
        if (func == null) {
            throw new IllegalArgumentException("No function containing address 0x" + addr);
        }

        DecompileResults res = decomp.decompileFunction(func, timeoutSec, monitor);
        JsonObject out = new JsonObject();
        out.addProperty("name", func.getName());
        out.addProperty("address", "0x" + func.getEntryPoint().toString());
        out.addProperty("size", func.getBody().getNumAddresses());
        out.addProperty("segment", blockNameFor(func.getEntryPoint()));
        out.addProperty("signature", func.getSignature().getPrototypeString());

        if (res.decompileCompleted() && res.getDecompiledFunction() != null) {
            out.addProperty("c", res.getDecompiledFunction().getC());
        } else {
            out.addProperty("c", "");
            out.addProperty("decompile_error", res.getErrorMessage());
        }

        JsonArray callers = new JsonArray();
        for (Function cf : func.getCallingFunctions(monitor)) {
            JsonObject o = new JsonObject();
            o.addProperty("name", cf.getName());
            o.addProperty("address", "0x" + cf.getEntryPoint().toString());
            callers.add(o);
        }
        JsonArray callees = new JsonArray();
        for (Function cf : func.getCalledFunctions(monitor)) {
            JsonObject o = new JsonObject();
            o.addProperty("name", cf.getName());
            o.addProperty("address", "0x" + cf.getEntryPoint().toString());
            callees.add(o);
        }
        out.add("callers", callers);
        out.add("callees", callees);
        return out;
    }

    private JsonObject opDisassemble(JsonObject params) {
        String target = params.get("target").getAsString();
        int maxInsns = params.has("max_instructions")
            ? Math.min(1000, params.get("max_instructions").getAsInt())
            : 150;
        Address addr = resolveAddress(target);
        Function func = currentProgram.getFunctionManager().getFunctionContaining(addr);
        Listing listing = currentProgram.getListing();

        InstructionIterator it;
        AddressSetView body = null;
        if (func != null && (!params.has("raw") || !params.get("raw").getAsBoolean())) {
            body = func.getBody();
            it = listing.getInstructions(body, true);
        } else {
            it = listing.getInstructions(addr, true);
        }

        JsonArray insns = new JsonArray();
        while (it.hasNext() && insns.size() < maxInsns) {
            Instruction ins = it.next();
            JsonObject io = new JsonObject();
            io.addProperty("address", "0x" + ins.getAddress().toString());
            try {
                byte[] bs = ins.getBytes();
                StringBuilder hex = new StringBuilder(bs.length * 2);
                for (byte b : bs) hex.append(String.format("%02x", b & 0xff));
                io.addProperty("bytes", hex.toString());
            } catch (Exception ignored) {
                io.addProperty("bytes", "");
            }
            io.addProperty("text", ins.toString());
            String eol = listing.getComment(CommentType.EOL, ins.getAddress());
            if (eol != null && !eol.isEmpty()) {
                io.addProperty("comment", eol);
            }
            insns.add(io);
        }

        JsonObject out = new JsonObject();
        out.addProperty("target", target);
        out.addProperty("address", "0x" + (func != null ? func.getEntryPoint().toString() : addr.toString()));
        if (func != null) {
            out.addProperty("function", func.getName());
            out.addProperty("segment", blockNameFor(func.getEntryPoint()));
        }
        out.addProperty("count", insns.size());
        out.add("instructions", insns);
        return out;
    }

    private JsonObject opXrefs(JsonObject params) {
        String target = params.get("target").getAsString();
        String direction = params.has("direction")
            ? params.get("direction").getAsString().toLowerCase()
            : "both";
        int limit = params.has("limit") ? Math.min(500, params.get("limit").getAsInt()) : 100;
        Address addr = resolveAddress(target);
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();

        JsonArray refsTo = new JsonArray();
        if (direction.equals("to") || direction.equals("both")) {
            ReferenceIterator it = rm.getReferencesTo(addr);
            while (it.hasNext() && refsTo.size() < limit) {
                Reference r = it.next();
                JsonObject ro = new JsonObject();
                ro.addProperty("from", "0x" + r.getFromAddress().toString());
                ro.addProperty("to", "0x" + r.getToAddress().toString());
                ro.addProperty("type", r.getReferenceType().getName());
                Function f = fm.getFunctionContaining(r.getFromAddress());
                if (f != null) {
                    ro.addProperty("from_function", f.getName());
                    ro.addProperty("from_segment", blockNameFor(f.getEntryPoint()));
                }
                refsTo.add(ro);
            }
        }

        JsonArray refsFrom = new JsonArray();
        if (direction.equals("from") || direction.equals("both")) {
            Function func = fm.getFunctionContaining(addr);
            if (func != null) {
                Set<String> seen = new LinkedHashSet<>();
                InstructionIterator iit = currentProgram.getListing().getInstructions(func.getBody(), true);
                while (iit.hasNext() && refsFrom.size() < limit) {
                    Instruction ins = iit.next();
                    for (Reference r : rm.getReferencesFrom(ins.getAddress())) {
                        String key = r.getFromAddress() + "->" + r.getToAddress();
                        if (!seen.add(key)) continue;
                        JsonObject ro = new JsonObject();
                        ro.addProperty("from", "0x" + r.getFromAddress().toString());
                        ro.addProperty("to", "0x" + r.getToAddress().toString());
                        ro.addProperty("type", r.getReferenceType().getName());
                        Symbol sym = st.getPrimarySymbol(r.getToAddress());
                        if (sym != null) ro.addProperty("to_symbol", sym.getName());
                        refsFrom.add(ro);
                        if (refsFrom.size() >= limit) break;
                    }
                }
            } else {
                for (Reference r : rm.getReferencesFrom(addr)) {
                    JsonObject ro = new JsonObject();
                    ro.addProperty("from", "0x" + r.getFromAddress().toString());
                    ro.addProperty("to", "0x" + r.getToAddress().toString());
                    ro.addProperty("type", r.getReferenceType().getName());
                    Symbol sym = st.getPrimarySymbol(r.getToAddress());
                    if (sym != null) ro.addProperty("to_symbol", sym.getName());
                    refsFrom.add(ro);
                    if (refsFrom.size() >= limit) break;
                }
            }
        }

        JsonObject out = new JsonObject();
        out.addProperty("address", "0x" + addr.toString());
        Symbol primary = st.getPrimarySymbol(addr);
        if (primary != null) out.addProperty("symbol", primary.getName());
        out.add("refs_to", refsTo);
        out.add("refs_from", refsFrom);
        return out;
    }

    private JsonObject opRenameSymbol(JsonObject params) throws Exception {
        String target = params.get("target").getAsString();
        String newName = params.get("name").getAsString().trim();
        if (newName.isEmpty()) throw new IllegalArgumentException("Empty symbol name");
        Address addr = resolveAddress(target);

        int tx = currentProgram.startTransaction("MCP rename_symbol " + newName);
        boolean ok = false;
        String oldName = "";
        String kind = "label";
        try {
            Function func = currentProgram.getFunctionManager().getFunctionAt(addr);
            if (func != null) {
                oldName = func.getName();
                func.setName(newName, SourceType.USER_DEFINED);
                kind = "function";
            } else {
                SymbolTable st = currentProgram.getSymbolTable();
                Symbol primary = st.getPrimarySymbol(addr);
                if (primary != null && !primary.isDynamic()) {
                    oldName = primary.getName();
                    primary.setName(newName, SourceType.USER_DEFINED);
                } else {
                    oldName = primary != null ? primary.getName() : "";
                    st.createLabel(addr, newName, SourceType.USER_DEFINED);
                }
            }
            if (params.has("comment")) {
                currentProgram.getListing().setComment(
                    addr, CommentType.EOL, params.get("comment").getAsString());
            }
            ok = true;
        } finally {
            currentProgram.endTransaction(tx, ok);
        }
        // Close GhidraScript's outer transaction so currentProgram.save() can lock & flush immediately,
        // then reopen it for subsequent script operations.
        end(true);
        try {
            currentProgram.save("MCP rename " + newName, monitor);
        } finally {
            start();
        }

        JsonObject out = new JsonObject();
        out.addProperty("address", "0x" + addr.toString());
        out.addProperty("kind", kind);
        out.addProperty("old_name", oldName);
        out.addProperty("new_name", newName);
        out.addProperty("saved", true);
        return out;
    }

    private JsonObject opBatchRename(JsonObject params) throws Exception {
        JsonArray items = params.getAsJsonArray("items");
        int tx = currentProgram.startTransaction("MCP batch_rename (" + items.size() + ")");
        boolean ok = false;
        int renamed = 0;
        JsonArray errors = new JsonArray();
        try {
            SymbolTable st = currentProgram.getSymbolTable();
            FunctionManager fm = currentProgram.getFunctionManager();
            Listing listing = currentProgram.getListing();
            for (JsonElement el : items) {
                JsonObject item = el.getAsJsonObject();
                String target = item.get("target").getAsString();
                String newName = item.get("name").getAsString().trim();
                try {
                    Address addr = resolveAddress(target);
                    Function func = fm.getFunctionAt(addr);
                    if (func != null) {
                        func.setName(newName, SourceType.USER_DEFINED);
                    } else {
                        Symbol primary = st.getPrimarySymbol(addr);
                        if (primary != null && !primary.isDynamic()) {
                            primary.setName(newName, SourceType.USER_DEFINED);
                        } else {
                            st.createLabel(addr, newName, SourceType.USER_DEFINED);
                        }
                    }
                    if (item.has("comment")) {
                        listing.setComment(addr, CommentType.EOL, item.get("comment").getAsString());
                    }
                    renamed++;
                } catch (Exception ex) {
                    JsonObject eo = new JsonObject();
                    eo.addProperty("target", target);
                    eo.addProperty("name", newName);
                    eo.addProperty("error", ex.getMessage());
                    errors.add(eo);
                }
            }
            ok = true;
        } finally {
            currentProgram.endTransaction(tx, ok);
        }
        end(true);
        try {
            currentProgram.save("MCP batch_rename (" + renamed + ")", monitor);
        } finally {
            start();
        }
        JsonObject out = new JsonObject();
        out.addProperty("renamed", renamed);
        out.addProperty("errors_count", errors.size());
        out.add("errors", errors);
        out.addProperty("saved", true);
        return out;
    }

    private JsonObject opSetComment(JsonObject params) throws Exception {
        String target = params.get("target").getAsString();
        String comment = params.get("comment").getAsString();
        String kindStr = params.has("kind") ? params.get("kind").getAsString().toLowerCase() : "eol";
        CommentType ctype;
        switch (kindStr) {
            case "pre": ctype = CommentType.PRE; break;
            case "post": ctype = CommentType.POST; break;
            case "plate": ctype = CommentType.PLATE; break;
            default: ctype = CommentType.EOL; break;
        }
        Address addr = resolveAddress(target);
        int tx = currentProgram.startTransaction("MCP set_comment");
        boolean ok = false;
        try {
            currentProgram.getListing().setComment(addr, ctype, comment);
            ok = true;
        } finally {
            currentProgram.endTransaction(tx, ok);
        }
        end(true);
        try {
            currentProgram.save("MCP comment", monitor);
        } finally {
            start();
        }

        JsonObject out = new JsonObject();
        out.addProperty("address", "0x" + addr.toString());
        out.addProperty("kind", kindStr);
        out.addProperty("saved", true);
        return out;
    }

    private JsonObject opSearchStrings(JsonObject params) {
        String query = params.has("query") ? params.get("query").getAsString().toLowerCase() : "";
        int limit = params.has("limit") ? Math.min(200, params.get("limit").getAsInt()) : 50;

        JsonArray hits = new JsonArray();
        MemoryBlock globals = currentProgram.getMemory().getBlock(".globals");
        if (globals != null) {
            // Scan both defined string data and STR_ symbols in .globals
            SymbolIterator sit = currentProgram.getSymbolTable().getSymbolIterator(globals.getStart(), true);
            while (sit.hasNext() && hits.size() < limit) {
                Symbol s = sit.next();
                if (!globals.contains(s.getAddress())) break;
                String sname = s.getName();
                if (!sname.startsWith("STR_") && !sname.startsWith("s_")) continue;
                String text = readAsciiAt(s.getAddress(), 96);
                if (!query.isEmpty()
                    && !text.toLowerCase().contains(query)
                    && !sname.toLowerCase().contains(query)) {
                    continue;
                }
                JsonObject o = new JsonObject();
                o.addProperty("address", "0x" + s.getAddress().toString());
                o.addProperty("a5_offset", String.format("-0x%04X", 0x80000000L - s.getAddress().getOffset()));
                o.addProperty("symbol", sname);
                o.addProperty("text", text);
                hits.add(o);
            }
        }
        if (hits.size() < limit) {
            DataIterator dit = currentProgram.getListing().getDefinedData(true);
            while (dit.hasNext() && hits.size() < limit) {
                Data d = dit.next();
                if (!d.hasStringValue()) continue;
                String bname = blockNameFor(d.getAddress());
                if (bname.startsWith(".strtab") || bname.startsWith(".shstrtab") || bname.startsWith("_elf")) {
                    continue;
                }
                String val = d.getDefaultValueRepresentation();
                if (!query.isEmpty() && !val.toLowerCase().contains(query)) continue;
                JsonObject o = new JsonObject();
                o.addProperty("address", "0x" + d.getAddress().toString());
                if (bname.equals(".globals")) {
                    o.addProperty("a5_offset", String.format("-0x%04X", 0x80000000L - d.getAddress().getOffset()));
                }
                o.addProperty("symbol", d.getLabel() != null ? d.getLabel() : "");
                o.addProperty("text", val);
                hits.add(o);
            }
        }

        JsonObject out = new JsonObject();
        out.addProperty("count", hits.size());
        out.add("strings", hits);
        return out;
    }

    private String readAsciiAt(Address addr, int maxLen) {
        Memory mem = currentProgram.getMemory();
        StringBuilder sb = new StringBuilder();
        try {
            for (int i = 0; i < maxLen; i++) {
                int b = mem.getByte(addr.add(i)) & 0xff;
                if (b == 0) break;
                if (b >= 32 && b < 127) sb.append((char) b);
                else break;
            }
        } catch (Exception ignored) {
        }
        return sb.toString();
    }

    private JsonObject opReadBytes(JsonObject params) throws Exception {
        String target = params.get("target").getAsString();
        int len = params.has("length") ? Math.min(4096, Math.max(1, params.get("length").getAsInt())) : 64;
        Address addr = resolveAddress(target);
        byte[] buf = new byte[len];
        int got = currentProgram.getMemory().getBytes(addr, buf);
        StringBuilder hex = new StringBuilder(got * 2);
        StringBuilder asc = new StringBuilder(got);
        for (int i = 0; i < got; i++) {
            int b = buf[i] & 0xff;
            hex.append(String.format("%02x", b));
            asc.append((b >= 32 && b < 127) ? (char) b : '.');
        }
        JsonObject out = new JsonObject();
        out.addProperty("address", "0x" + addr.toString());
        out.addProperty("length", got);
        out.addProperty("hex", hex.toString());
        out.addProperty("ascii", asc.toString());
        return out;
    }
}
