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