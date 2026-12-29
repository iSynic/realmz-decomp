// Query helper for Realmz122 Ghidra 12.2 project.
// Usage via analyzeHeadless.bat -process realmz_122.elf -noanalysis -readOnly
//   -scriptPath tools/ghidra -postScript DecompileQuery.java <addr_hex_or_name>
//@category Realmz

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;

public class DecompileQuery extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length == 0) {
            println("Usage: DecompileQuery.java <0xADDR | function_name>");
            return;
        }
        String target = args[0].trim();
        FunctionManager fm = currentProgram.getFunctionManager();
        Function func = null;

        if (target.toLowerCase().startsWith("0x")) {
            Address addr = toAddr(Long.parseUnsignedLong(target.substring(2), 16));
            func = fm.getFunctionContaining(addr);
        } else {
            SymbolIterator syms = currentProgram.getSymbolTable().getSymbols(target);
            while (syms.hasNext()) {
                Symbol s = syms.next();
                func = fm.getFunctionAt(s.getAddress());
                if (func != null) break;
            }
        }

        if (func == null) {
            println("Function not found for: " + target);
            return;
        }

        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        DecompileResults res = decomp.decompileFunction(func, 60, monitor);
        println("=== " + func.getName() + " @ " + func.getEntryPoint() + " ===");
        if (res.decompileCompleted()) {
            println(res.getDecompiledFunction().getC());
        } else {
            println("Decompile failed: " + res.getErrorMessage());
        }
        decomp.dispose();
    }
}
