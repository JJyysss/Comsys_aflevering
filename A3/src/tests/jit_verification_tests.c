void test_jit_add(void) {
    PrintString("\nBasic JIT ADD test:\n");

    code_buffer_pos = 0;

    Mem[0] = 0x0312;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[0] = &translate_insn;

    uint16_t next_pc = simulators[0](0, Mem, Regs);

    if (Regs[3] == 12) {
        PrintString("Register result: PASSED\n");
    } else {
        PrintString("Register result: FAILED\n");
    }

    if (next_pc == 1) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[0] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    if (code_buffer_pos == 8) {
        PrintString("Buffer position: PASSED\n");
    } else {
        PrintString("Buffer position: FAILED\n");
    }
}

void test_jit_sub(void) {
    PrintString("\nJIT SUB test:\n");

    simulators[4] = 0;
    code_buffer_pos = 0;

    Mem[5] = 0x1312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[5] = &translate_insn;

    // Test 1: Positive result
    uint16_t next_pc = simulators[5](5, Mem, Regs);

    if (Regs[3] == 5) {
        PrintString("Positive result: PASSED\n");
    } else {
        PrintString("Positive result: FAILED\n");
    }

    if (next_pc == 6) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[5] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    sim_func cached = simulators[5];

    // Test 2: Arithmetic underflow
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[5](5, Mem, Regs);

    if (Regs[3] == 65534) {
        PrintString("Arithmetic underflow: PASSED\n");
    } else {
        PrintString("Arithmetic underflow: FAILED\n");
    }

    // Test 3: Zero result
    Regs[1] = 7;
    Regs[2] = 7;
    Regs[3] = 1;

    simulators[5](5, Mem, Regs);

    if (Regs[3] == 0) {
        PrintString("Zero result: PASSED\n");
    } else {
        PrintString("Zero result: FAILED\n");
    }

    if (code_buffer_pos == 8 &&
        simulators[5] == cached) {
        PrintString("Cache reuse: PASSED\n");
    } else {
        PrintString("Cache reuse: FAILED\n");
    }
}

void test_jit_and(void) {
    PrintString("\nJIT AND test:\n");

    simulators[5] = 0;
    code_buffer_pos = 0;

    Mem[6] = 0x2312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    simulators[6] = &translate_insn;

    // Test 1: Partially overlapping bits
    uint16_t next_pc = simulators[6](6, Mem, Regs);

    if (Regs[3] == 8) {
        PrintString("Partial overlap: PASSED\n");
    } else {
        PrintString("Partial overlap: FAILED\n");
    }

    if (next_pc == 7) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[6] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    sim_func cached = simulators[6];

    // Test 2: No overlapping bits
    Regs[1] = 0xAAAA;
    Regs[2] = 0x5555;
    Regs[3] = 1;

    simulators[6](6, Mem, Regs);

    if (Regs[3] == 0) {
        PrintString("No overlap: PASSED\n");
    } else {
        PrintString("No overlap: FAILED\n");
    }

    // Test 3: All bits overlapping
    Regs[1] = 0xFFFF;
    Regs[2] = 0xFFFF;
    Regs[3] = 0;

    simulators[6](6, Mem, Regs);

    if (Regs[3] == 0xFFFF) {
        PrintString("Full overlap: PASSED\n");
    } else {
        PrintString("Full overlap: FAILED\n");
    }

    if (code_buffer_pos == 8 &&
        simulators[6] == cached) {
        PrintString("Cache reuse: PASSED\n");
    } else {
        PrintString("Cache reuse: FAILED\n");
    }
}

void test_jit_or(void) {
    PrintString("\nJIT OR test:\n");

    code_buffer_pos = 0;

    Mem[7] = 0x3312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    simulators[7] = &translate_insn;

    // Test 1: Partial overlap
    uint16_t next_pc = simulators[7](7, Mem, Regs);

    if (Regs[3] == 14) {
        PrintString("Partial overlap: PASSED\n");
    } else {
        PrintString("Partial overlap: FAILED\n");
    }

    if (next_pc == 8) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[7] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    sim_func cached = simulators[7];

    // Test 2: No overlap
    Regs[1] = 0xAAAA;
    Regs[2] = 0x5555;
    Regs[3] = 0;

    simulators[7](7, Mem, Regs);

    if (Regs[3] == 0xFFFF) {
        PrintString("No overlap: PASSED\n");
    } else {
        PrintString("No overlap: FAILED\n");
    }

    // Test 3: Full overlap
    Regs[1] = 0xFFFF;
    Regs[2] = 0xFFFF;
    Regs[3] = 0;

    simulators[7](7, Mem, Regs);

    if (Regs[3] == 0xFFFF) {
        PrintString("Full overlap: PASSED\n");
    } else {
        PrintString("Full overlap: FAILED\n");
    }

    // Test 4: Zero operand
    Regs[1] = 0xAAAA;
    Regs[2] = 0;
    Regs[3] = 0;

    simulators[7](7, Mem, Regs);

    if (Regs[3] == 0xAAAA) {
        PrintString("Zero operand: PASSED\n");
    } else {
        PrintString("Zero operand: FAILED\n");
    }

    if (code_buffer_pos == 8 &&
        simulators[7] == cached) {
        PrintString("Cache reuse: PASSED\n");
    } else {
        PrintString("Cache reuse: FAILED\n");
    }

    simulators[7] = 0;
}

void test_jit_xor(void) {
    PrintString("\nJIT XOR test:\n");

    code_buffer_pos = 0;

    Mem[8] = 0x4312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    simulators[8] = &translate_insn;

    // Test 1: Partial overlap
    uint16_t next_pc = simulators[8](8, Mem, Regs);

    if (Regs[3] == 6) {
        PrintString("Partial overlap: PASSED\n");
    } else {
        PrintString("Partial overlap: FAILED\n");
    }

    if (next_pc == 9) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[8] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    sim_func cached = simulators[8];

    // Test 2: No overlap
    Regs[1] = 0xAAAA;
    Regs[2] = 0x5555;
    Regs[3] = 0;

    simulators[8](8, Mem, Regs);

    if (Regs[3] == 0xFFFF) {
        PrintString("No overlap: PASSED\n");
    } else {
        PrintString("No overlap: FAILED\n");
    }

    // Test 3: Full overlap
    Regs[1] = 0xFFFF;
    Regs[2] = 0xFFFF;
    Regs[3] = 1;

    simulators[8](8, Mem, Regs);

    if (Regs[3] == 0) {
        PrintString("Full overlap: PASSED\n");
    } else {
        PrintString("Full overlap: FAILED\n");
    }

    // Test 4: Zero operand
    Regs[1] = 0xAAAA;
    Regs[2] = 0;
    Regs[3] = 0;

    simulators[8](8, Mem, Regs);

    if (Regs[3] == 0xAAAA) {
        PrintString("Zero operand: PASSED\n");
    } else {
        PrintString("Zero operand: FAILED\n");
    }

    if (code_buffer_pos == 8 &&
        simulators[8] == cached) {
        PrintString("Cache reuse: PASSED\n");
    } else {
        PrintString("Cache reuse: FAILED\n");
    }

    simulators[8] = 0;
}

void test_jit_ld(void) {
    PrintString("\nJIT LD test:\n");

    code_buffer_pos = 0;

    Mem[20] = 0x8312;
    Mem[15] = 42;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;
    Regs[3] = 0;

    simulators[20] = &translate_insn;

    // First execution
    uint16_t next_pc = simulators[20](20, Mem, Regs);

    PrintString(Regs[3] == 42
        ? "Register result: PASSED\n"
        : "Register result: FAILED\n");

    PrintString(next_pc == 21
        ? "Next PC: PASSED\n"
        : "Next PC: FAILED\n");

    PrintString(simulators[20] == (sim_func)&code_buffer[0]
        ? "Function pointer: PASSED\n"
        : "Function pointer: FAILED\n");

    PrintString(code_buffer_pos == 11
        ? "Buffer position: PASSED\n"
        : "Buffer position: FAILED\n");

    sim_func cached = simulators[20];

    // Cached execution with changed address and value
    Regs[1] = 30;
    Regs[2] = 5;
    Mem[35] = 100;

    next_pc = simulators[20](20, Mem, Regs);

    PrintString(Regs[3] == 100
        ? "Cached execution: PASSED\n"
        : "Cached execution: FAILED\n");

    // Minimum memory address
    Regs[1] = 0;
    Regs[2] = 0;
    Mem[0] = 42;

    simulators[20](20, Mem, Regs);

    PrintString(Regs[3] == 42
        ? "Minimum address: PASSED\n"
        : "Minimum address: FAILED\n");

    // Maximum memory address
    Regs[1] = 65530;
    Regs[2] = 5;
    Mem[65535] = 0xFFFF;

    simulators[20](20, Mem, Regs);

    PrintString(Regs[3] == 0xFFFF
        ? "Maximum address: PASSED\n"
        : "Maximum address: FAILED\n");

    // Zero value
    Mem[65535] = 0;

    simulators[20](20, Mem, Regs);

    PrintString(Regs[3] == 0
        ? "Zero value: PASSED\n"
        : "Zero value: FAILED\n");

    PrintString(simulators[20] == cached &&
                code_buffer_pos == 11
        ? "Cache unchanged: PASSED\n"
        : "Cache unchanged: FAILED\n");

    simulators[20] = 0;
}

void test_jit_st(void) {
    PrintString("\nJIT ST test:\n");

    code_buffer_pos = 0;

    Mem[21] = 0x9312;
    Mem[15] = 0;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;
    Regs[3] = 42;

    simulators[21] = &translate_insn;

    // First execution
    uint16_t next_pc = simulators[21](21, Mem, Regs);

    PrintString(Mem[15] == 42
        ? "Memory result: PASSED\n"
        : "Memory result: FAILED\n");

    PrintString(next_pc == 22
        ? "Next PC: PASSED\n"
        : "Next PC: FAILED\n");

    PrintString(simulators[21] == (sim_func)&code_buffer[0]
        ? "Function pointer: PASSED\n"
        : "Function pointer: FAILED\n");

    PrintString(code_buffer_pos == 11
        ? "Buffer position: PASSED\n"
        : "Buffer position: FAILED\n");

    sim_func cached = simulators[21];

    // Cached execution with changed address and value
    Regs[1] = 30;
    Regs[2] = 5;
    Regs[3] = 100;
    Mem[35] = 0;

    next_pc = simulators[21](21, Mem, Regs);

    PrintString(Mem[35] == 100 && Mem[15] == 42
        ? "Cached execution: PASSED\n"
        : "Cached execution: FAILED\n");

    // Minimum memory address
    Regs[1] = 0;
    Regs[2] = 0;
    Regs[3] = 42;

    simulators[21](21, Mem, Regs);

    PrintString(Mem[0] == 42
        ? "Minimum address: PASSED\n"
        : "Minimum address: FAILED\n");

    // Maximum memory address
    Regs[1] = 65530;
    Regs[2] = 5;
    Regs[3] = 0xFFFF;

    simulators[21](21, Mem, Regs);

    PrintString(Mem[65535] == 0xFFFF
        ? "Maximum address: PASSED\n"
        : "Maximum address: FAILED\n");

    // Zero value
    Regs[3] = 0;

    simulators[21](21, Mem, Regs);

    PrintString(Mem[65535] == 0
        ? "Zero value: PASSED\n"
        : "Zero value: FAILED\n");

    PrintString(simulators[21] == cached &&
                code_buffer_pos == 11
        ? "Cache unchanged: PASSED\n"
        : "Cache unchanged: FAILED\n");

    simulators[21] = 0;
}

void test_jit_cache(void) {
    PrintString("\nJIT cache reuse test:\n");

    code_buffer_pos = 0;

    Mem[0] = 0x0312;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[0] = &translate_insn;

    // First execution: generate and execute
    simulators[0](0, Mem, Regs);

    sim_func cached = simulators[0];
    int previous_pos = code_buffer_pos;

    // Change register values
    Regs[1] = 10;
    Regs[2] = 20;
    Regs[3] = 0;

    // Second execution: reuse generated code
    uint16_t next_pc = simulators[0](0, Mem, Regs);

    if (Regs[3] == 30) {
        PrintString("Register result: PASSED\n");
    } else {
        PrintString("Register result: FAILED\n");
    }

    if (next_pc == 1) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[0] == cached &&
        cached == (sim_func) &code_buffer[0]) {
        PrintString("Cached pointer: PASSED\n");
    } else {
        PrintString("Cached pointer: FAILED\n");
    }

    if (code_buffer_pos == previous_pos &&
        previous_pos == 8) {
        PrintString("No retranslation: PASSED\n");
    } else {
        PrintString("No retranslation: FAILED\n");
    }
}

void test_jit_register_offsets(void) {
    PrintString("\nJIT register offsets test:\n");

    code_buffer_pos = 0;

    Mem[1] = 0x0432;

    Regs[0] = 0;
    Regs[2] = 7;
    Regs[3] = 12;
    Regs[4] = 0;

    simulators[0] = 0;
    simulators[1] = &translate_insn;

    uint16_t next_pc = simulators[1](1, Mem, Regs);

    if (Regs[4] == 19) {
        PrintString("Register result: PASSED\n");
    } else {
        PrintString("Register result: FAILED\n");
    }

    if (Regs[2] == 7 && Regs[3] == 12) {
        PrintString("Source registers: PASSED\n");
    } else {
        PrintString("Source registers: FAILED\n");
    }

    if (next_pc == 2) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[1] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    if (code_buffer_pos == 8) {
        PrintString("Buffer position: PASSED\n");
    } else {
        PrintString("Buffer position: FAILED\n");
    }
}

void test_jit_zero_register(void) {
    PrintString("\nJIT zero register test:\n");

    code_buffer_pos = 0;

    Mem[2] = 0x0012;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;

    simulators[1] = 0;
    simulators[2] = &translate_insn;

    uint16_t next_pc = simulators[2](2, Mem, Regs);

    if (Regs[0] == 0) {
        PrintString("Zero register: PASSED\n");
    } else {
        PrintString("Zero register: FAILED\n");
    }

    if (Regs[1] == 5 && Regs[2] == 7) {
        PrintString("Source registers: PASSED\n");
    } else {
        PrintString("Source registers: FAILED\n");
    }

    if (next_pc == 3) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[2] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    if (code_buffer_pos == 7) {
        PrintString("Buffer position: PASSED\n");
    } else {
        PrintString("Buffer position: FAILED\n");
    }
}

void test_jit_memory_zero_register(void) {
    PrintString("\nJIT memory zero-register test:\n");

    // LD with d = 0
    code_buffer_pos = 0;

    Mem[22] = 0x8012;
    Mem[15] = 42;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;

    simulators[22] = &translate_insn;

    uint16_t next_pc = simulators[22](22, Mem, Regs);

    PrintString(Regs[0] == 0 && Mem[15] == 42
        ? "LD zero register: PASSED\n"
        : "LD zero register: FAILED\n");

    PrintString(code_buffer_pos == 10 && next_pc == 23
        ? "LD translation: PASSED\n"
        : "LD translation: FAILED\n");

    simulators[22] = 0;

    // ST with d = 0
    code_buffer_pos = 0;

    Mem[23] = 0x9012;
    Mem[15] = 42;

    simulators[23] = &translate_insn;

    next_pc = simulators[23](23, Mem, Regs);

    PrintString(Mem[15] == 0 && Regs[0] == 0
        ? "ST zero register: PASSED\n"
        : "ST zero register: FAILED\n");

    PrintString(code_buffer_pos == 11 && next_pc == 24
        ? "ST translation: PASSED\n"
        : "ST translation: FAILED\n");

    simulators[23] = 0;
}

void test_jit_arithmetic_overflow(void) {
    PrintString("\nJIT arithmetic overflow test:\n");

    code_buffer_pos = 0;

    Mem[3] = 0x0312;

    Regs[0] = 0;
    Regs[1] = 65535;
    Regs[2] = 2;
    Regs[3] = 0;

    simulators[2] = 0;
    simulators[3] = &translate_insn;

    uint16_t next_pc = simulators[3](3, Mem, Regs);

    if (Regs[3] == 1) {
        PrintString("Arithmetic overflow: PASSED\n");
    } else {
        PrintString("Arithmetic overflow: FAILED\n");
    }

    if (Regs[1] == 65535 && Regs[2] == 2) {
        PrintString("Source registers: PASSED\n");
    } else {
        PrintString("Source registers: FAILED\n");
    }

    if (next_pc == 4) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[3] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    if (code_buffer_pos == 8) {
        PrintString("Buffer position: PASSED\n");
    } else {
        PrintString("Buffer position: FAILED\n");
    }
}

void test_jit_pc_overflow(void) {
    PrintString("\nJIT PC overflow test:\n");

    code_buffer_pos = 0;

    Mem[65535] = 0x0312;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[3] = 0;
    simulators[65535] = &translate_insn;

    uint16_t next_pc = simulators[65535](65535, Mem, Regs);

    if (Regs[3] == 12) {
        PrintString("Register result: PASSED\n");
    } else {
        PrintString("Register result: FAILED\n");
    }

    if (next_pc == 0) {
        PrintString("PC overflow: PASSED\n");
    } else {
        PrintString("PC overflow: FAILED\n");
    }

    if (simulators[65535] == (sim_func) &code_buffer[0]) {
        PrintString("Function pointer: PASSED\n");
    } else {
        PrintString("Function pointer: FAILED\n");
    }

    if (code_buffer_pos == 8) {
        PrintString("Buffer position: PASSED\n");
    } else {
        PrintString("Buffer position: FAILED\n");
    }
}

void test_jit_buffer_capacity(void) {
    PrintString("\nJIT buffer capacity test:\n");

    simulators[65535] = 0;

    code_buffer_pos = CODE_BUFFER_SIZE - 4;
    int previous_pos = code_buffer_pos;

    Mem[4] = 0x0312;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;

    simulators[4] = &translate_insn;

    uint16_t next_pc = simulators[4](4, Mem, Regs);

    if (Regs[3] == 12) {
        PrintString("Fallback result: PASSED\n");
    } else {
        PrintString("Fallback result: FAILED\n");
    }

    if (next_pc == 5) {
        PrintString("Next PC: PASSED\n");
    } else {
        PrintString("Next PC: FAILED\n");
    }

    if (simulators[4] == &translate_insn) {
        PrintString("Function pointer unchanged: PASSED\n");
    } else {
        PrintString("Function pointer unchanged: FAILED\n");
    }

    if (code_buffer_pos == previous_pos) {
        PrintString("Buffer position unchanged: PASSED\n");
    } else {
        PrintString("Buffer position unchanged: FAILED\n");
    }
}

void test_jit_memory_capacity(void) {
    PrintString("\nJIT memory capacity test:\n");

    code_buffer_pos = CODE_BUFFER_SIZE - 10;

    Mem[24] = 0x8312;
    Mem[25] = 0x9312;
    Mem[15] = 42;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;
    Regs[3] = 0;

    // LD fallback
    simulators[24] = &translate_insn;

    uint16_t next_pc = simulators[24](24, Mem, Regs);

    PrintString(Regs[3] == 42 && next_pc == 25
        ? "LD fallback result: PASSED\n"
        : "LD fallback result: FAILED\n");

    PrintString(code_buffer_pos == CODE_BUFFER_SIZE - 10 &&
                simulators[24] == &translate_insn
        ? "LD capacity handling: PASSED\n"
        : "LD capacity handling: FAILED\n");

    // ST fallback
    Regs[3] = 100;
    simulators[25] = &translate_insn;

    next_pc = simulators[25](25, Mem, Regs);

    PrintString(Mem[15] == 100 && next_pc == 26
        ? "ST fallback result: PASSED\n"
        : "ST fallback result: FAILED\n");

    PrintString(code_buffer_pos == CODE_BUFFER_SIZE - 10 &&
                simulators[25] == &translate_insn
        ? "ST capacity handling: PASSED\n"
        : "ST capacity handling: FAILED\n");

    simulators[24] = 0;
    simulators[25] = 0;
}

void test_jit_immediate(void) {
    PrintString("\nJIT immediate operations:\n");

    const char* names[] = {
        "ADD immediate", "SUB immediate",
        "AND immediate", "OR immediate",
        "XOR immediate", "SL immediate",
        "ASR immediate", "LSR immediate",
        "LD immediate", "ST immediate"
    };

    uint16_t operands[] = {
        12, 12, 12, 12, 12,
        0x800C, 0x800C, 0x800C, 10, 10
    };

    uint16_t immediates[] = {
        7, 7, 10, 10, 10,
        2, 2, 2, 5, 5
    };

    uint16_t expected[] = {
        19, 5, 8, 14, 6,
        0x0030, 0xE003, 0x2003, 42, 42
    };

    for (int opcode = 0; opcode <= 9; opcode++) {
        code_buffer_pos = 0;

        uint16_t PC = 100;

        Mem[PC] = 0xF310 | opcode;
        Mem[PC + 1] = immediates[opcode];

        Regs[0] = 0;
        Regs[1] = operands[opcode];
        Regs[3] = (opcode == 9) ? 42 : 0;

        Mem[15] = (opcode == 8) ? 42 : 0;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        uint16_t result = (opcode == 9) ? Mem[15] : Regs[3];

        PrintString(names[opcode]);

        if (result == expected[opcode] &&
            next_pc == PC + 2 &&
            Regs[0] == 0 &&
            simulators[PC] == (sim_func)&code_buffer[0] &&
            code_buffer_pos == (opcode <= 7 ? 9 : 12)) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_immediate_encoding(void) {
    PrintString("\nJIT immediate encoding boundaries:\n");

    uint16_t immediates[] = {
        0x0000, 0x07FF, 0x0800,
        0x1234, 0xABCD, 0xFFFF
    };

    const char* names[] = {
        "Immediate 0x0000",
        "Immediate 0x07FF",
        "Immediate 0x0800",
        "Immediate 0x1234",
        "Immediate 0xABCD",
        "Immediate 0xFFFF"
    };

    for (int i = 0; i < 6; i++) {
        code_buffer_pos = 0;

        uint16_t PC = 102;

        Mem[PC] = 0xF310;
        Mem[PC + 1] = immediates[i];

        Regs[0] = 0;
        Regs[1] = 0;
        Regs[3] = 0;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        PrintString(names[i]);

        if (Regs[3] == immediates[i] &&
            next_pc == PC + 2 &&
            code_buffer_pos == 9 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_immediate_cache(void) {
    PrintString("\nJIT immediate cache test:\n");

    code_buffer_pos = 0;

    uint16_t PC = 104;

    Mem[PC] = 0xF310;
    Mem[PC + 1] = 7;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[3] = 0;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    sim_func cached = simulators[PC];
    int cached_pos = code_buffer_pos;

    if (Regs[3] == 12 &&
        next_pc == PC + 2 &&
        cached == (sim_func)&code_buffer[0] &&
        cached_pos == 9) {
        PrintString("First execution: PASSED\n");
    } else {
        PrintString("First execution: FAILED\n");
    }

    Regs[1] = 20;
    next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[3] == 27 && next_pc == PC + 2) {
        PrintString("Second execution: PASSED\n");
    } else {
        PrintString("Second execution: FAILED\n");
    }

    Regs[1] = 100;
    next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[3] == 107 && next_pc == PC + 2) {
        PrintString("Third execution: PASSED\n");
    } else {
        PrintString("Third execution: FAILED\n");
    }

    if (simulators[PC] == cached &&
        code_buffer_pos == cached_pos) {
        PrintString("Cache unchanged: PASSED\n");
    } else {
        PrintString("Cache unchanged: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_immediate_overflow(void) {
    PrintString("\nJIT immediate arithmetic overflow:\n");

    uint16_t PC = 106;

    // ADD overflow
    code_buffer_pos = 0;

    Mem[PC] = 0xF310;
    Mem[PC + 1] = 2;

    Regs[0] = 0;
    Regs[1] = 65535;
    Regs[3] = 0;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[3] == 1 && next_pc == PC + 2 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("ADD overflow: PASSED\n");
    } else {
        PrintString("ADD overflow: FAILED\n");
    }

    simulators[PC] = 0;

    // SUB underflow
    code_buffer_pos = 0;

    Mem[PC] = 0xF311;
    Mem[PC + 1] = 7;

    Regs[1] = 5;
    Regs[3] = 0;

    simulators[PC] = &translate_insn;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[3] == 65534 && next_pc == PC + 2 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("SUB underflow: PASSED\n");
    } else {
        PrintString("SUB underflow: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_immediate_zero_register(void) {
    PrintString("\nJIT immediate zero register:\n");

    uint16_t PC = 108;

    // ADD immediate to r0
    code_buffer_pos = 0;

    Mem[PC] = 0xF010;
    Mem[PC + 1] = 7;

    Regs[0] = 0;
    Regs[1] = 5;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[0] == 0 &&
        next_pc == PC + 2 &&
        code_buffer_pos == 8 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("ADD zero register: PASSED\n");
    } else {
        PrintString("ADD zero register: FAILED\n");
    }

    simulators[PC] = 0;

    // LD immediate to r0
    code_buffer_pos = 0;

    Mem[PC] = 0xF018;
    Mem[PC + 1] = 5;

    Regs[1] = 10;
    Mem[15] = 42;

    simulators[PC] = &translate_insn;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[0] == 0 &&
        Mem[15] == 42 &&
        next_pc == PC + 2 &&
        code_buffer_pos == 11 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("LD zero register: PASSED\n");
    } else {
        PrintString("LD zero register: FAILED\n");
    }

    simulators[PC] = 0;

    // ST immediate from r0
    code_buffer_pos = 0;

    Mem[PC] = 0xF019;
    Mem[PC + 1] = 5;

    Mem[15] = 42;

    simulators[PC] = &translate_insn;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[0] == 0 &&
        Mem[15] == 0 &&
        next_pc == PC + 2 &&
        code_buffer_pos == 12 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("ST zero register: PASSED\n");
    } else {
        PrintString("ST zero register: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_immediate_memory(void) {
    PrintString("\nJIT immediate memory boundaries:\n");

    uint16_t PC = 110;

    uint16_t addresses[] = {0, 65535};

    for (int i = 0; i < 2; i++) {
        uint16_t address = addresses[i];

        // LD immediate
        code_buffer_pos = 0;

        Mem[PC] = 0xF318;
        Mem[PC + 1] = address;
        Mem[address] = 42;

        Regs[0] = 0;
        Regs[1] = 0;
        Regs[3] = 0;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        PrintString(i == 0 ? "LD minimum address"
                           : "LD maximum address");

        if (Regs[3] == 42 &&
            next_pc == PC + 2 &&
            code_buffer_pos == 12 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;

        // ST immediate
        code_buffer_pos = 0;

        Mem[PC] = 0xF319;
        Mem[PC + 1] = address;
        Mem[address] = 0;

        Regs[3] = 0xFFFF;

        simulators[PC] = &translate_insn;

        next_pc = simulators[PC](PC, Mem, Regs);

        PrintString(i == 0 ? "ST minimum address"
                           : "ST maximum address");

        if (Mem[address] == 0xFFFF &&
            next_pc == PC + 2 &&
            code_buffer_pos == 12 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_immediate_pc_overflow(void) {
    PrintString("\nJIT immediate PC overflow:\n");

    code_buffer_pos = 0;

    uint16_t PC = 65534;

    Mem[PC] = 0xF310;
    Mem[PC + 1] = 7;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[3] = 0;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    if (Regs[3] == 12 &&
        next_pc == 0 &&
        code_buffer_pos == 9 &&
        simulators[PC] == (sim_func)&code_buffer[0]) {
        PrintString("PC overflow: PASSED\n");
    } else {
        PrintString("PC overflow: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_immediate_capacity(void) {
    PrintString("\nJIT immediate buffer capacity:\n");

    uint16_t PC = 112;

    int opcodes[] = {0, 0, 8, 9};
    int available[] = {9, 8, 11, 11};

    const char* names[] = {
        "ADD exact capacity",
        "ADD insufficient capacity",
        "LD insufficient capacity",
        "ST insufficient capacity"
    };

    for (int i = 0; i < 4; i++) {
        int opcode = opcodes[i];

        code_buffer_pos = CODE_BUFFER_SIZE - available[i];
        int start_pos = code_buffer_pos;

        Mem[PC] = 0xF310 | opcode;
        Mem[PC + 1] = 5;

        Regs[0] = 0;
        Regs[1] = 10;
        Regs[3] = (opcode == 9) ? 42 : 0;

        Mem[15] = (opcode == 8) ? 42 : 0;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        uint16_t result = (opcode == 9) ? Mem[15] : Regs[3];
        uint16_t expected = (opcode == 0) ? 15 : 42;

        int correct_translation;

        if (i == 0) {
            correct_translation =
                code_buffer_pos == CODE_BUFFER_SIZE &&
                simulators[PC] ==
                    (sim_func)&code_buffer[start_pos];
        } else {
            correct_translation =
                code_buffer_pos == start_pos &&
                simulators[PC] == &translate_insn;
        }

        PrintString(names[i]);

        if (result == expected &&
            next_pc == PC + 2 &&
            correct_translation) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_jmp(void) {
    const char* names[] = {
        "JMP basic",
        "JMP without link",
        "JMP absolute",
        "JMP same source and destination",
        "JMP target overflow",
        "JMP link overflow",
        "JMP to zero",
        "JMP large immediate"
    };

    uint16_t pcs[] = {
        100, 100, 100, 100, 100, 65534, 100, 100
    };

    int destinations[] = {3, 0, 3, 1, 3, 3, 0, 3};
    int sources[] =      {1, 1, 0, 1, 1, 1, 0, 1};

    uint16_t operands[] = {
        20, 20, 0, 20, 65535, 20, 0, 2
    };

    uint16_t immediates[] = {
        5, 5, 50, 5, 2, 5, 0, 65535
    };

    uint16_t expected_pc[] = {
        25, 25, 50, 107, 1, 25, 0, 1
    };

    uint16_t expected_link[] = {
        102, 0, 102, 102, 102, 0, 0, 102
    };

    for (int i = 0; i < 8; i++) {
        uint16_t PC = pcs[i];
        int d = destinations[i];
        int a = sources[i];

        code_buffer_pos = 0;

        Mem[PC] = 0xF00A | (d << 8) | (a << 4);
        Mem[PC + 1] = immediates[i];

        Regs[0] = 0;
        Regs[d] = 0;
        Regs[a] = operands[i];

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        PrintString(names[i]);

        if (next_pc == expected_pc[i] &&
            Regs[d] == expected_link[i] &&
            Regs[0] == 0 &&
            (d == a || Regs[a] == operands[i]) &&
            code_buffer_pos == (d == 0 ? 7 : 9) &&
            simulators[PC] == (sim_func)&code_buffer[0]) {

            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_jmp_cache(void) {
    uint16_t PC = 100;

    code_buffer_pos = 0;

    Mem[PC] = 0xF31A;
    Mem[PC + 1] = 5;

    Regs[0] = 0;
    Regs[1] = 20;
    Regs[3] = 0;

    simulators[PC] = &translate_insn;

    // Initial translation
    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    sim_func cached = simulators[PC];
    int cached_pos = code_buffer_pos;

    if (next_pc == 25 &&
        Regs[3] == 102 &&
        cached == (sim_func)&code_buffer[0] &&
        cached_pos == 9) {

        PrintString("JMP initial translation: PASSED\n");
    } else {
        PrintString("JMP initial translation: FAILED\n");
    }

    // First cached execution
    Regs[1] = 100;
    Regs[3] = 0;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (next_pc == 105 && Regs[3] == 102) {
        PrintString("JMP cached execution: PASSED\n");
    } else {
        PrintString("JMP cached execution: FAILED\n");
    }

    // Second cached execution
    Regs[1] = 65535;
    Regs[3] = 0;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (next_pc == 4 && Regs[3] == 102) {
        PrintString("JMP cached overflow: PASSED\n");
    } else {
        PrintString("JMP cached overflow: FAILED\n");
    }

    // Verify that no retranslation occurred
    if (simulators[PC] == cached &&
        code_buffer_pos == cached_pos) {

        PrintString("JMP cache reuse: PASSED\n");
    } else {
        PrintString("JMP cache reuse: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_jmp_capacity(void) {
    uint16_t PC = 100;

    const char* names[] = {
        "JMP exact capacity with link",
        "JMP insufficient capacity with link",
        "JMP exact capacity without link",
        "JMP insufficient capacity without link"
    };

    int destinations[] = {3, 3, 0, 0};
    int available[] = {9, 8, 7, 6};

    for (int i = 0; i < 4; i++) {
        int d = destinations[i];
        int required = (d == 0) ? 7 : 9;

        code_buffer_pos = CODE_BUFFER_SIZE - available[i];
        int start_pos = code_buffer_pos;

        Mem[PC] = 0xF01A | (d << 8);
        Mem[PC + 1] = 5;

        Regs[0] = 0;
        Regs[1] = 20;
        Regs[3] = 0;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        int correct_result =
            next_pc == 25 &&
            Regs[d] == (d == 0 ? 0 : 102) &&
            Regs[0] == 0 &&
            Regs[1] == 20;

        int correct_buffer;

        if (available[i] >= required) {
            correct_buffer =
                code_buffer_pos == start_pos + required &&
                simulators[PC] ==
                    (sim_func)&code_buffer[start_pos];
        } else {
            correct_buffer =
                code_buffer_pos == start_pos &&
                simulators[PC] == &translate_insn;
        }

        PrintString(names[i]);

        if (correct_result && correct_buffer) {
            PrintString(": PASSED\n");
        } else {
            PrintString(": FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_jmp_call_return(void) {
    code_buffer_pos = 0;

    // Function call
    Mem[100] = 0xF30A;
    Mem[101] = 200;

    // Function return
    Mem[200] = 0xF03A;
    Mem[201] = 0;

    Regs[0] = 0;
    Regs[3] = 0;

    simulators[100] = &translate_insn;
    simulators[200] = &translate_insn;

    uint16_t PC = 100;

    // Execute function call
    PC = simulators[PC](PC, Mem, Regs);

    if (PC == 200 &&
        Regs[3] == 102 &&
        code_buffer_pos == 9 &&
        simulators[100] == (sim_func)&code_buffer[0]) {

        PrintString("JMP function call: PASSED\n");
    } else {
        PrintString("JMP function call: FAILED\n");
    }

    // Execute function return
    if (PC == 200) {
        PC = simulators[PC](PC, Mem, Regs);

        if (PC == 102 &&
            Regs[3] == 102 &&
            Regs[0] == 0 &&
            code_buffer_pos == 16 &&
            simulators[200] == (sim_func)&code_buffer[9]) {

            PrintString("JMP function return: PASSED\n");
        } else {
            PrintString("JMP function return: FAILED\n");
        }
    } else {
        PrintString("JMP function return: FAILED\n");
    }

    simulators[100] = 0;
    simulators[200] = 0;
}

void test_jit_conditional(void) {
    uint16_t PC = 100;

    uint16_t operands[] = {
        5, 7, 7, 5, 7, 5,
        5, 7, 7, 5, 5, 7
    };

    for (int i = 0; i < 12; i++) {
        int c = i / 2;

        code_buffer_pos = 0;

        Mem[PC] = 0xE012 | (c << 8);
        Mem[PC + 1] = 200;

        Regs[0] = 0;
        Regs[1] = 5;
        Regs[2] = operands[i];

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);
        uint16_t expected_pc = (i % 2 == 0) ? 200 : 102;

        if (next_pc == expected_pc &&
            Regs[0] == 0 &&
            Regs[1] == 5 &&
            Regs[2] == operands[i] &&
            code_buffer_pos == 9 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {

            PrintString("Conditional execution: PASSED\n");
        } else {
            PrintString("Conditional execution: FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_conditional_signedness(void) {
    uint16_t PC = 100;

    int conditions[] = {2, 3, 4, 5, 2, 3, 4, 5};

    uint16_t first[] = {
        0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
        0x8000, 0x8000, 0x8000, 0x8000
    };

    uint16_t second[] = {
        1, 1, 1, 1,
        0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF
    };

    uint16_t expected[] = {
        200, 102, 102, 200,
        200, 102, 102, 200
    };

    for (int i = 0; i < 8; i++) {
        code_buffer_pos = 0;

        Mem[PC] = 0xE012 | (conditions[i] << 8);
        Mem[PC + 1] = 200;

        Regs[0] = 0;
        Regs[1] = first[i];
        Regs[2] = second[i];

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        if (next_pc == expected[i] &&
            Regs[1] == first[i] &&
            Regs[2] == second[i] &&
            code_buffer_pos == 9 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {

            PrintString("Conditional signedness: PASSED\n");
        } else {
            PrintString("Conditional signedness: FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_conditional_cache(void) {
    uint16_t PC = 100;

    code_buffer_pos = 0;

    Mem[PC] = 0xE012;
    Mem[PC + 1] = 200;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 5;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    sim_func cached = simulators[PC];
    int cached_pos = code_buffer_pos;

    if (next_pc == 200 &&
        cached == (sim_func)&code_buffer[0] &&
        cached_pos == 9) {

        PrintString("Conditional initial translation: PASSED\n");
    } else {
        PrintString("Conditional initial translation: FAILED\n");
    }

    // Change condition from true to false
    Regs[2] = 7;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (next_pc == 102) {
        PrintString("Conditional cached not taken: PASSED\n");
    } else {
        PrintString("Conditional cached not taken: FAILED\n");
    }

    // Change condition back to true
    Regs[2] = 5;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (next_pc == 200) {
        PrintString("Conditional cached taken: PASSED\n");
    } else {
        PrintString("Conditional cached taken: FAILED\n");
    }

    if (simulators[PC] == cached &&
        code_buffer_pos == cached_pos) {

        PrintString("Conditional cache reuse: PASSED\n");
    } else {
        PrintString("Conditional cache reuse: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_conditional_pc(void) {
    uint16_t pcs[] = {
        100, 100, 65534, 65534, 65535
    };

    uint16_t targets[] = {
        0, 65535, 200, 200, 0
    };

    uint16_t operands[] = {5, 5, 7, 5, 7};

    uint16_t expected[] = {0, 65535, 0, 200, 1};

    for (int i = 0; i < 5; i++) {
        uint16_t PC = pcs[i];

        code_buffer_pos = 0;

        Mem[PC] = 0xE012;

        if (PC != 65535) {
            Mem[PC + 1] = targets[i];
        }

        Regs[0] = 0;
        Regs[1] = 5;
        Regs[2] = operands[i];

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        int correct_translation;

        if (PC == 65535) {
            correct_translation =
                code_buffer_pos == 0 &&
                simulators[PC] == &translate_insn;
        } else {
            correct_translation =
                code_buffer_pos == 9 &&
                simulators[PC] == (sim_func)&code_buffer[0];
        }

        if (next_pc == expected[i] && correct_translation) {
            PrintString("Conditional PC boundary: PASSED\n");
        } else {
            PrintString("Conditional PC boundary: FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_conditional_capacity(void) {
    uint16_t PC = 100;

    int available[] = {9, 8, 9};
    int conditions[] = {0, 0, 6};

    uint16_t expected[] = {200, 200, 102};

    for (int i = 0; i < 3; i++) {
        code_buffer_pos = CODE_BUFFER_SIZE - available[i];
        int start_pos = code_buffer_pos;

        Mem[PC] = 0xE012 | (conditions[i] << 8);
        Mem[PC + 1] = 200;

        Regs[0] = 0;
        Regs[1] = 5;
        Regs[2] = 5;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        int correct_buffer;

        if (i == 0) {
            correct_buffer =
                code_buffer_pos == CODE_BUFFER_SIZE &&
                simulators[PC] ==
                    (sim_func)&code_buffer[start_pos];
        } else {
            correct_buffer =
                code_buffer_pos == start_pos &&
                simulators[PC] == &translate_insn;
        }

        if (next_pc == expected[i] && correct_buffer) {
            PrintString("Conditional capacity/fallback: PASSED\n");
        } else {
            PrintString("Conditional capacity/fallback: FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_nop(void) {
    uint16_t pcs[] = {100, 65535, 100};
    uint16_t instructions[] = {0xD000, 0xD000, 0xDFFF};
    uint16_t expected[] = {101, 0, 101};

    for (int i = 0; i < 3; i++) {
        uint16_t PC = pcs[i];

        code_buffer_pos = 0;

        Mem[PC] = instructions[i];

        for (int r = 0; r < 16; r++) {
            Regs[r] = r * 10;
        }

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        int registers_unchanged = 1;

        for (int r = 0; r < 16; r++) {
            if (Regs[r] != r * 10) {
                registers_unchanged = 0;
            }
        }

        if (next_pc == expected[i] &&
            registers_unchanged &&
            Mem[PC] == instructions[i] &&
            code_buffer_pos == 4 &&
            simulators[PC] == (sim_func)&code_buffer[0]) {

            PrintString("NOP execution: PASSED\n");
        } else {
            PrintString("NOP execution: FAILED\n");
        }

        simulators[PC] = 0;
    }
}

void test_jit_nop_cache(void) {
    uint16_t PC = 100;

    code_buffer_pos = 0;

    Mem[PC] = 0xD000;
    Regs[0] = 0;

    simulators[PC] = &translate_insn;

    uint16_t next_pc = simulators[PC](PC, Mem, Regs);

    sim_func cached = simulators[PC];

    if (next_pc == 101 &&
        code_buffer_pos == 4 &&
        cached == (sim_func)&code_buffer[0]) {

        PrintString("NOP initial translation: PASSED\n");
    } else {
        PrintString("NOP initial translation: FAILED\n");
    }

    Regs[1] = 123;

    next_pc = simulators[PC](PC, Mem, Regs);

    if (next_pc == 101 &&
        Regs[1] == 123 &&
        code_buffer_pos == 4 &&
        simulators[PC] == cached) {

        PrintString("NOP cache reuse: PASSED\n");
    } else {
        PrintString("NOP cache reuse: FAILED\n");
    }

    simulators[PC] = 0;
}

void test_jit_nop_capacity(void) {
    uint16_t PC = 100;

    int available[] = {4, 3};

    for (int i = 0; i < 2; i++) {
        code_buffer_pos = CODE_BUFFER_SIZE - available[i];
        int start_pos = code_buffer_pos;

        Mem[PC] = 0xD000;

        Regs[0] = 0;
        Regs[1] = 123;

        simulators[PC] = &translate_insn;

        uint16_t next_pc = simulators[PC](PC, Mem, Regs);

        int correct_buffer;

        if (available[i] == 4) {
            correct_buffer =
                code_buffer_pos == CODE_BUFFER_SIZE &&
                simulators[PC] ==
                    (sim_func)&code_buffer[start_pos];
        } else {
            correct_buffer =
                code_buffer_pos == start_pos &&
                simulators[PC] == &translate_insn;
        }

        if (next_pc == 101 &&
            Regs[1] == 123 &&
            correct_buffer) {

            PrintString("NOP capacity: PASSED\n");
        } else {
            PrintString("NOP capacity: FAILED\n");
        }

        simulators[PC] = 0;
    }
}



void run_jit_verification_tests(void) {
    test_jit_add();
    test_jit_sub();
    test_jit_and();
    test_jit_or();
    test_jit_xor();
    test_jit_ld();
    test_jit_st();

    test_jit_cache();
    test_jit_register_offsets();
    test_jit_zero_register();
    test_jit_memory_zero_register();
    test_jit_arithmetic_overflow();
    test_jit_pc_overflow();
    test_jit_buffer_capacity();
    test_jit_memory_capacity();

    test_jit_immediate();
    test_jit_immediate_encoding();
    test_jit_immediate_cache();
    test_jit_immediate_overflow();
    test_jit_immediate_zero_register();
    test_jit_immediate_memory();
    test_jit_immediate_pc_overflow();
    test_jit_immediate_capacity();

    test_jit_jmp();
    test_jit_jmp_cache();
    test_jit_jmp_capacity();
    test_jit_jmp_call_return();
    
    test_jit_conditional();
    test_jit_conditional_signedness();
    test_jit_conditional_cache();
    test_jit_conditional_pc();
    test_jit_conditional_capacity();

    test_jit_nop();
    test_jit_nop_cache();
    test_jit_nop_capacity();

    // Reset the simulation state
    code_buffer_pos = 0;

    for (int i = 0; i < 65536; i++) {
        Mem[i] = 0;
        simulators[i] = 0;
    }

    for (int i = 0; i < 16; i++) {
        Regs[i] = 0;
    }
}