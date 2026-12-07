void test_encoders(void) {
    // small ADD encoding tests
    printf("ADD test 1: 0x%08X\n", encode_add(5, 5, 6));
    printf("ADD test 2: 0x%08X\n", encode_add(3, 1, 2));
    printf("ADD test 3: 0x%08X\n\n", encode_add(0, 0, 0));

    // small LHU encoding tests
    printf("LHU test 1: 0x%08X\n", encode_lhu(5, 12, 2)); // ADD example
    printf("LHU test 2: 0x%08X\n", encode_lhu(6, 12, 4)); // 
    printf("LHU test 3: 0x%08X\n", encode_lhu(5, 12, 0)); // zero offset
    printf("LHU test 4: 0x%08X\n", encode_lhu(5, 12, 30)); // max register offset
    printf("LHU test 5: 0x%08X\n\n", encode_lhu(5, 12, -2)); // negative immediate

    // small SH encoding tests
    printf("SH test 1: 0x%08X\n", encode_sh(5, 12, 6)); // ADD example
    printf("SH test 2: 0x%08X\n", encode_sh(5, 12, 0)); // zero offset
    printf("SH test 3: 0x%08X\n", encode_sh(5, 12, 30)); // max register offset
    printf("SH test 4: 0x%08X\n", encode_sh(5, 12, 32)); // upper immediate field
    printf("SH test 5: 0x%08X\n", encode_sh(5, 12, 42)); // both immediate fields
    printf("SH test 6: 0x%08X\n\n", encode_sh(5, 12, -2)); // negative immediate

    // small ADDI encoding tests
    printf("ADDI test 1: 0x%08X\n", encode_addi(10, 10, 1));
    printf("ADDI test 2: 0x%08X\n", encode_addi(5, 6, 0));
    printf("ADDI test 3: 0x%08X\n", encode_addi(10, 10, -1));
    printf("ADDI test 4: 0x%08X\n", encode_addi(5, 6, 2047)); // immediate upper bound
    printf("ADDI test 5: 0x%08X\n\n", encode_addi(5, 6, -2048)); // immediate lower bound

    // small SLLI encoding tests
    printf("SLLI test 1: 0x%08X\n", encode_slli(10, 10, 16));
    printf("SLLI test 2: 0x%08X\n", encode_slli(5, 6, 0)); // zero shift
    printf("SLLI test 3: 0x%08X\n", encode_slli(5, 6, 1)); // single-bit shift
    printf("SLLI test 4: 0x%08X\n\n", encode_slli(5, 6, 31)); // max shift

    // small SRLI encoding tests
    printf("SRLI test 1: 0x%08X\n", encode_srli(10, 10, 16));
    printf("SRLI test 2: 0x%08X\n", encode_srli(5, 6, 0)); // zero shift
    printf("SRLI test 3: 0x%08X\n", encode_srli(5, 6, 1)); // single-bit shift
    printf("SRLI test 4: 0x%08X\n\n", encode_srli(5, 6, 31)); // max shift

    // small RET encoding test - no inputs, hence one test
    printf("RET test 1: 0x%08X\n\n", encode_ret());
}

void test_code_buffer(void) {
    // small code buffer tests
    emit(encode_lhu(5, 12, 2));
    emit(encode_lhu(6, 12, 4));
    emit(encode_add(5, 5, 6));
    emit(encode_sh(5, 12, 6));
    emit(encode_addi(10, 10, 1));
    emit(encode_slli(10, 10, 16));
    emit(encode_srli(10, 10, 16));
    emit(encode_ret());

    printf("Code buffer tests:\n");
    for (int i = 0; i < code_buffer_pos; i++) {
        printf("code_buffer[%d]: 0x%08X\n",
                i, code_buffer[i]);
    }
    printf("Buffer position: %d\n", code_buffer_pos);
    printf("Buffer capacity: %zu bytes\n", sizeof(code_buffer));

    code_buffer_pos = 0; // Reset buffer after testing
}

void test_buffer_capacity(void) {
    // small code buffer capacity test
    code_buffer_pos = 0; // empty buffer
    int result = emit(encode_ret());
    printf("\nResult: %d\n", result);
    printf("Position: %d\n", code_buffer_pos);
    printf("Stored: 0x%08X\n", code_buffer[0]);

    code_buffer_pos = CODE_BUFFER_SIZE-1; // last position
    result = emit(encode_ret());
    printf("\nResult: %d\n", result);
    printf("Position: %d\n", code_buffer_pos);
    printf("Stored: 0x%08X\n", code_buffer[CODE_BUFFER_SIZE-1]);
    
    result = emit(encode_add(5, 5, 6)); // attempt ADD instruction
    printf("\nResult: %d\n", result);
    printf("Position: %d\n", code_buffer_pos);
    printf("Last stored: 0x%08X\n", code_buffer[CODE_BUFFER_SIZE - 1]);
}

void test_dynamic_add(void) {
    print_translation = 1;

    // small add instruction verification tests
    printf("\nDynamic ADD test 1:\n");
    code_buffer_pos = 0;
    Mem[0] = 0x0312;
    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;
    uint16_t next_pc = translate_insn(0, Mem, Regs);
    printf("Regs[3]: %u\n", (unsigned)Regs[3]);
    printf("NextPC: %u\n", (unsigned)next_pc);
    printf("Buffer position: %d\n", code_buffer_pos);

    printf("\nDynamic ADD test 2:\n"); // dynamic register offset
    Mem[1] = 0x0432;
    Regs[4] = 0;
    next_pc = translate_insn(1, Mem, Regs);
    printf("Regs[4]: %u\n", (unsigned)Regs[4]);
    printf("NextPC: %u\n", (unsigned)next_pc);
    printf("Buffer position: %d\n", code_buffer_pos);

    printf("\nDynamic ADD test 3:\n"); // zero-register handling
    Mem[2] = 0x0012;
    next_pc = translate_insn(2, Mem, Regs);
    printf("Regs[0]: %u\n", (unsigned)Regs[0]);
    printf("NextPC: %u\n", (unsigned)next_pc);
    printf("Buffer position: %d\n", code_buffer_pos);

    printf("\nDynamic ADD test 4:\n"); // insuficient buffer capacity
    code_buffer_pos = CODE_BUFFER_SIZE - 4;
    Mem[3] = 0x0312;
    Regs[3] = 0;
    next_pc = translate_insn(3, Mem, Regs);
    printf("Regs[3]: %u\n", (unsigned)Regs[3]);
    printf("NextPC: %u\n", (unsigned)next_pc);
    printf("Buffer position: %d\n", code_buffer_pos);

    code_buffer_pos = 0;
    print_translation = 0;
}

void run_verification_tests(void) {
    test_encoders();
    test_code_buffer();
    test_buffer_capacity();
    test_dynamic_add();

    // Reset test state
    code_buffer_pos = 0;

    for (int i = 0; i < 65536; i++) {
        Mem[i] = 0;
    }

    for (int i = 0; i < 16; i++) {
        Regs[i] = 0;
    }
}