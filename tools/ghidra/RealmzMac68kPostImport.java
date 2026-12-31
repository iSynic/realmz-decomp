// Ghidra 12.x Post-Import Script for Realmz 1.2.2 (THINK C 68k + Classic Mac A-Traps)
// Pure Java GhidraScript (zero Jython/PyGhidra dependency).
// Sets A5 = 0x80000000 across all executable .code* blocks, annotates every 0xAxxx
// Classic Mac A-trap with its Inside Macintosh name, and exports a sample decompilation
// of CODE 13 (CtoPstr/PtoCstr/MacTraps) and main entry to build/ghidra_smoke.txt.
//@category Realmz

import java.io.*;
import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Symbol;

public class RealmzMac68kPostImport extends GhidraScript {

    private Map<Integer, String> loadTraps(Path path) throws IOException {
        Map<Integer, String> traps = new HashMap<>();
        if (!Files.exists(path)) {
            return traps;
        }
        for (String line : Files.readAllLines(path, StandardCharsets.UTF_8)) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            String[] parts = line.split(",");
            if (parts.length >= 2) {
                try {
                    String hex = parts[0].trim().toLowerCase();
                    if (hex.startsWith("0x")) hex = hex.substring(2);
                    int code = Integer.parseInt(hex, 16);
                    traps.put(code, parts[1].trim());
                } catch (NumberFormatException ignored) {}
            }
        }
        return traps;
    }

    @Override
    protected void run() throws Exception {
        Path scriptDir = sourceFile.getFile(false).toPath().getParent();
        Path repoRoot = scriptDir.getParent().getParent().normalize();
        Path syscallsPath = scriptDir.resolve("m68k_mac_ref").resolve("m68k_mac_syscalls");

        Map<Integer, String> traps = loadTraps(syscallsPath);
        println("Loaded " + traps.size() + " Classic Mac A-trap definitions");

        // 1. Set A5 = 0x80000000 across all executable memory blocks
        Register a5 = currentProgram.getRegister("A5");
        ProgramContext ctx = currentProgram.getProgramContext();
        BigInteger a5Val = BigInteger.valueOf(0x80000000L);
        if (a5 != null) {
            for (MemoryBlock block : currentProgram.getMemory().getBlocks()) {
                if (block.isExecute()) {
                    try {
                        ctx.setValue(a5, block.getStart(), block.getEnd(), a5Val);
                    } catch (Exception e) {
                        println("Warning setting A5 on " + block.getName() + ": " + e.getMessage());
                    }
                }
            }
        }

        // 2. Annotate every A-trap (syscall #0xAxxx) with EOL comment
        Listing listing = currentProgram.getListing();
        int annotated = 0;
        InstructionIterator it = listing.getInstructions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Instruction ins = it.next();
            if ("syscall".equals(ins.getMnemonicString())) {
                byte[] raw = ins.getBytes();
                if (raw.length >= 2) {
                    int word = ((raw[0] & 0xFF) << 8) | (raw[1] & 0xFF);
                    String name = traps.getOrDefault(word, String.format("ATRAP_%04X", word));
                    ins.setComment(CommentType.EOL, String.format("MacTrap: %s (0x%04X)", name, word));
                    annotated++;
                }
            }
        }
        println("Annotated " + annotated + " Mac A-trap instructions");

        // 3. Export summary + sample decompilation of CODE 13 functions to build/ghidra_smoke.txt
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        StringBuilder sb = new StringBuilder();
        int funcCount = currentProgram.getFunctionManager().getFunctionCount();
        sb.append("Program: ").append(currentProgram.getName()).append("\n");
        sb.append("Language: ").append(currentProgram.getLanguageID()).append("\n");
        sb.append("Functions discovered: ").append(funcCount).append("\n");
        sb.append("Mac A-traps annotated: ").append(annotated).append("\n\n");

        Address c13Start = toAddr(0xA00D0004L);
        Address c13End = toAddr(0xA00D014EL);
        FunctionIterator fit = currentProgram.getFunctionManager().getFunctions(c13Start, true);
        int dumped = 0;
        while (fit.hasNext() && dumped < 5) {
            Function f = fit.next();
            if (f.getEntryPoint().compareTo(c13End) > 0) break;
            DecompileResults res = decomp.decompileFunction(f, 30, monitor);
            sb.append("=== ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" ===\n");
            if (res.decompileCompleted()) {
                sb.append(res.getDecompiledFunction().getC()).append("\n");
            } else {
                sb.append("// Decompile failed: ").append(res.getErrorMessage()).append("\n");
            }
            dumped++;
        }
        decomp.dispose();

        String[] sargs = getScriptArgs();
        String smokeName = (sargs != null && sargs.length > 0 && !sargs[0].isEmpty()) ? sargs[0] : "ghidra_smoke.txt";
        Path outPath = repoRoot.resolve("build").resolve(smokeName);
        Files.writeString(outPath, sb.toString(), StandardCharsets.UTF_8);
        println("Wrote Ghidra smoke report to " + outPath + " (functions=" + funcCount + ", traps=" + annotated + ")");
    }
}
