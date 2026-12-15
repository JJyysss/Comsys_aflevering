static int tests_passed = 0;
static int tests_total = 0;

static void check_result(const char* name,
                         uint32_t actual,
                         uint32_t expected) {
    tests_total++;

    if (actual == expected) {
        tests_passed++;
        printf("%s: PASSED\n", name);
    } else {
        printf("%s: FAILED\n", name);
        printf("  Expected: 0x%08X\n", expected);
        printf("  Actual:   0x%08X\n", actual);
    }
}

void test_encoders(void) {
    printf("\nEncoding tests:\n");
    // small ADD encoding tests
    check_result("ADD test 1", encode_r_type(5, 5, 6, 0u, 0u, 0x33u), 0x006282B3u);
    check_result("ADD test 2", encode_r_type(3, 1, 2, 0u, 0u, 0x33u), 0x002081B3u);
    check_result("ADD test 3", encode_r_type(0, 0, 0, 0u, 0u, 0x33u), 0x00000033u);
    check_result("ADD test 4", encode_r_type(31, 31, 31, 0u, 0u, 0x33u), 0x01FF8FB3u);

    // small SUB encoding tests
    check_result("SUB test 1", encode_r_type(5, 5, 6, 0x20u, 0u, 0x33u), 0x406282B3u);
    check_result("SUB test 2", encode_r_type(3, 1, 2, 0x20u, 0u, 0x33u), 0x402081B3u);
    check_result("SUB test 3", encode_r_type(0, 0, 0, 0x20u, 0u, 0x33u), 0x40000033u);
    check_result("SUB test 4", encode_r_type(31, 31, 31, 0x20u, 0u, 0x33u), 0x41FF8FB3u);

    // small AND encoding tests
    check_result("AND test 1", encode_r_type(5, 5, 6, 0u, 0x7u, 0x33u), 0x0062F2B3u);
    check_result("AND test 2", encode_r_type(3, 1, 2, 0u, 0x7u, 0x33u), 0x0020F1B3u);
    check_result("AND test 3", encode_r_type(0, 0, 0, 0u, 0x7u, 0x33u), 0x00007033u);
    check_result("AND test 4", encode_r_type(31, 31, 31, 0u, 0x7u, 0x33u), 0x01FFFFB3u);

    // small OR encoding tests
    check_result("OR test 1", encode_r_type(5, 5, 6, 0u, 0x6u, 0x33u), 0x0062E2B3u);
    check_result("OR test 2", encode_r_type(3, 1, 2, 0u, 0x6u, 0x33u), 0x0020E1B3u);
    check_result("OR test 3", encode_r_type(0, 0, 0, 0u, 0x6u, 0x33u), 0x00006033u);
    check_result("OR test 4", encode_r_type(31, 31, 31, 0u, 0x6u, 0x33u), 0x01FFEFB3u);

    // small XOR encoding tests
    check_result("XOR test 1", encode_r_type(5, 5, 6, 0u, 0x4u, 0x33u), 0x0062C2B3u);
    check_result("XOR test 2", encode_r_type(3, 1, 2, 0u, 0x4u, 0x33u), 0x0020C1B3u);
    check_result("XOR test 3", encode_r_type(0, 0, 0, 0u, 0x4u, 0x33u), 0x00004033u);
    check_result("XOR test 4", encode_r_type(31, 31, 31, 0u, 0x4u, 0x33u), 0x01FFCFB3u);

    // small SLL encoding tests
    check_result("SLL test 1", encode_r_type(5, 5, 6, 0u, 1u, 0x33u), 0x006292B3u);
    check_result("SLL test 2", encode_r_type(3, 1, 2, 0u, 1u, 0x33u), 0x002091B3u);

    // small SRA encoding tests
    check_result("SRA test 1", encode_r_type(5, 5, 6, 0x20u, 5u, 0x33u), 0x4062D2B3u);
    check_result("SRA test 2", encode_r_type(3, 1, 2, 0x20u, 5u, 0x33u), 0x4020D1B3u);

    // small SRL encoding tests
    check_result("SRL test 1", encode_r_type(5, 5, 6, 0u, 5u, 0x33u), 0x0062D2B3u);
    check_result("SRL test 2", encode_r_type(3, 1, 2, 0u, 5u, 0x33u), 0x0020D1B3u);

    // Memory address calculation
    check_result("SLLI memory offset", encode_i_type(5, 5, 1, 0x1u, 0x13u), 0x00129293u);
    check_result("ADD memory address", encode_r_type(5, 11, 5, 0u, 0u, 0x33u), 0x005582B3u);

    // Memory load and store
    check_result("LHU memory value", encode_i_type(6, 5, 0, 0x5u, 0x03u), 0x0002D303u);
    check_result("SH memory value", encode_s_type(6, 5, 0, 0x1u, 0x23u), 0x00629023u);

    // small LH encoding tests
    check_result("LH test 1", encode_i_type(5, 12, 2, 1u, 0x03u), 0x00261283u);
    check_result("LH test 2", encode_i_type(5, 12, 0, 1u, 0x03u), 0x00061283u);
    check_result("LH test 3", encode_i_type(5, 12, 30, 1u, 0x03u), 0x01E61283u);
    check_result("LH test 4", encode_i_type(5, 12, -2, 1u, 0x03u), 0xFFE61283u);

    // small LHU encoding tests
    check_result("LHU test 1", encode_i_type(5, 12, 2, 0x5u, 0x3u), 0x00265283u); // ADD example
    check_result("LHU test 2", encode_i_type(6, 12, 4, 0x5u, 0x3u), 0x00465303u); // 
    check_result("LHU test 3", encode_i_type(5, 12, 0, 0x5u, 0x3u), 0x00065283u); // zero offset
    check_result("LHU test 4", encode_i_type(5, 12, 30, 0x5u, 0x3u), 0x01E65283u); // max register offset
    check_result("LHU test 5", encode_i_type(5, 12, -2, 0x5u, 0x3u), 0xFFE65283u); // negative immediate

    // small SH encoding tests
    check_result("SH test 1", encode_s_type(5, 12, 6, 0x1u, 0x23u), 0x00561323u); // ADD example
    check_result("SH test 2", encode_s_type(5, 12, 0, 0x1u, 0x23u), 0x00561023u); // zero offset
    check_result("SH test 3", encode_s_type(5, 12, 30, 0x1u, 0x23u), 0x00561F23u); // max register offset
    check_result("SH test 4", encode_s_type(5, 12, 32, 0x1u, 0x23u), 0x02561023u); // upper immediate field
    check_result("SH test 5", encode_s_type(5, 12, 42, 0x1u, 0x23u), 0x02561523u); // both immediate fields
    check_result("SH test 6", encode_s_type(5, 12, -2, 0x1u, 0x23u), 0xFE561F23u); // negative immediate

    // small ADDI encoding tests
    check_result("ADDI test 1", encode_i_type(10, 10, 1, 0u, 0x13u), 0x00150513u);
    check_result("ADDI test 2", encode_i_type(5, 6, 0, 0u, 0x13u), 0x00030293u);
    check_result("ADDI test 3", encode_i_type(10, 10, -1, 0u, 0x13u), 0xFFF50513u);
    check_result("ADDI test 4", encode_i_type(5, 6, 2047, 0u, 0x13u), 0x7FF30293u); // immediate upper bound
    check_result("ADDI test 5", encode_i_type(5, 6, -2048, 0u, 0x13u), 0x80030293u); // immediate lower bound

    // small SLLI encoding tests
    check_result("SLLI test 1", encode_i_type(10, 10, 16, 0x1u, 0x13u), 0x01051513u);
    check_result("SLLI test 2", encode_i_type(5, 6, 0, 0x1u, 0x13u), 0x00031293u); // zero shift
    check_result("SLLI test 3", encode_i_type(5, 6, 1, 0x1u, 0x13u), 0x00131293u); // single-bit shift
    check_result("SLLI test 4", encode_i_type(5, 6, 31, 0x1u, 0x13u), 0x01F31293u); // max shift

    // small SRLI encoding tests
    check_result("SRLI test 1", encode_i_type(10, 10, 16, 0x5u, 0x13u), 0x01055513u);
    check_result("SRLI test 2", encode_i_type(5, 6, 0, 0x5u, 0x13u), 0x00035293u); // zero shift
    check_result("SRLI test 3", encode_i_type(5, 6, 1, 0x5u, 0x13u), 0x00135293u); // single-bit shift
    check_result("SRLI test 4", encode_i_type(5, 6, 31, 0x5u, 0x13u), 0x01F35293u); // max shift

    // small RET encoding test - no inputs, hence one test
    check_result("RET test 1", encode_i_type(0, 1, 0, 0u, 0x67u), 0x00008067u);

    // U-type encoding (LUI)
    check_result("LUI basic", encode_u_type(6, 0x1u, 0x37u), 0x00001337u);
    check_result("LUI zero immediate", encode_u_type(6, 0x0u, 0x37u), 0x00000337u);
    check_result("LUI adjusted upper immediate", encode_u_type(6, 0xBu, 0x37u), 0x0000B337u);
    check_result("LUI maximum MiniRISC upper immediate", encode_u_type(6, 0x10u, 0x37u), 0x00010337u);
    check_result("LUI maximum U-type immediate", encode_u_type(6, 0xFFFFFu, 0x37u), 0xFFFFF337u);
    check_result("LUI zero register", encode_u_type(0, 0x0u, 0x37u), 0x00000037u);
    check_result("LUI maximum register index", encode_u_type(31, 0x1u, 0x37u), 0x00001FB7u);

    check_result("BEQ encoding", encode_b_type(5, 6, 8, 0x0u, 0x63u), 0x00628463);
    check_result("BNE encoding", encode_b_type(5, 6, 8, 0x1u, 0x63u), 0x00629463);
    check_result("BLT encoding", encode_b_type(5, 6, 8, 0x4u, 0x63u), 0x0062C463);
    check_result("BGE encoding", encode_b_type(5, 6, 8, 0x5u, 0x63u), 0x0062D463);
    check_result("BLTU encoding", encode_b_type(5, 6, 8, 0x6u, 0x63u), 0x0062E463);
    check_result("BGEU encoding", encode_b_type(5, 6, 8, 0x7u, 0x63u), 0x0062F463);

    // Immediate boundary cases
    check_result("B-type zero offset", encode_b_type(5, 6, 0, 0x0u, 0x63u), 0x00628063);
    check_result("B-type negative offset", encode_b_type(5, 6, -8, 0x0u, 0x63u), 0xFE628CE3);
    check_result("B-type maximum offset", encode_b_type(5, 6, 4094, 0x0u, 0x63u), 0x7E628FE3);
    check_result("B-type minimum offset", encode_b_type(5, 6, -4096, 0x0u, 0x63u), 0x80628063);

    // Verify individual immediate fields
    check_result("B-type immediate bit 1", encode_b_type(5, 6, 2, 0x0u, 0x63u), 0x00628163);
    check_result("B-type immediate bit 5", encode_b_type(5, 6, 32, 0x0u, 0x63u), 0x02628063);
    check_result("B-type immediate bit 11", encode_b_type(5, 6, 2048, 0x0u, 0x63u), 0x006280E3);
}

void test_immediate_encoding(void) {
    printf("\nImmediate encoding tests:\n");

    uint16_t immediates[] = {
        0x0000, 0x07FF, 0x0800,
        0x1234, 0xABCD, 0xFFFF
    };

    uint32_t expected_lui[] = {
        0x00000337u,
        0x00000337u,
        0x00001337u,
        0x00001337u,
        0x0000B337u,
        0x00010337u
    };

    uint32_t expected_addi[] = {
        0x00030313u,
        0x7FF30313u,
        0x80030313u,
        0x23430313u,
        0xBCD30313u,
        0xFFF30313u
    };

    for (int i = 0; i < 6; i++) {
        code_buffer_pos = 0;

        Mem[0] = 0xF310;
        Mem[1] = immediates[i];

        Regs[0] = 0;
        Regs[1] = 0;
        Regs[3] = 0;

        uint16_t next_pc = translate_insn(0, Mem, Regs);

        printf("Immediate 0x%04X:\n", immediates[i]);

        check_result("LUI encoding",
                     code_buffer[1], expected_lui[i]);

        check_result("ADDI encoding",
                     code_buffer[2], expected_addi[i]);

        check_result("Register result",
                     Regs[3], immediates[i]);

        check_result("Next PC", next_pc, 2);

        check_result("Buffer position",
                     code_buffer_pos, 9);
    }
}

void test_code_buffer(void) {
    code_buffer_pos = 0;
    // small code buffer tests
    emit(encode_i_type(5, 12, 2, 0x5u, 0x3u));
    emit(encode_i_type(6, 12, 4, 0x5u, 0x3u));
    emit(encode_r_type(5, 5, 6, 0u, 0u, 0x33u));
    emit(encode_s_type(5, 12, 6, 0x1u, 0x23u));
    emit(encode_i_type(10, 10, 1, 0u, 0x13u));
    emit(encode_i_type(10, 10, 16, 0x1u, 0x13u));
    emit(encode_i_type(10, 10, 16, 0x5u, 0x13u));
    emit(encode_i_type(0, 1, 0, 0u, 0x67u));

    printf("\nCode buffer tests:\n");
    const uint32_t expected[] = {
        0x00265283u, 0x00465303u, 0x006282B3u, 0x00561323u,
        0x00150513u, 0x01051513u, 0x01055513u, 0x00008067u
    };
    for (int i = 0; i < 8; i++) {
        char name[32];
        snprintf(name, sizeof(name), "code_buffer[%d]", i);
        check_result(name, code_buffer[i], expected[i]);
    }
    check_result("Buffer position", code_buffer_pos, 8);
    check_result("Buffer capacity (bytes)", sizeof(code_buffer), 4096);

    code_buffer_pos = 0; // Reset buffer after testing
}

void test_buffer_capacity(void) {
    // small code buffer capacity test
    code_buffer_pos = 0; // empty buffer
    int result = emit(encode_i_type(0, 1, 0, 0u, 0x67u));
    printf("\nEmpty buffer:\n");
    check_result("Emit result", result, 1);
    check_result("Buffer position", code_buffer_pos, 1);
    check_result("Stored instruction", code_buffer[0], 0x00008067u);

    code_buffer_pos = CODE_BUFFER_SIZE-1; // last position
    result = emit(encode_i_type(0, 1, 0, 0u, 0x67u));
    printf("\nLast position:\n");
    check_result("Emit result", result, 1);
    check_result("Buffer position", code_buffer_pos, CODE_BUFFER_SIZE);
    check_result("Stored instruction", code_buffer[CODE_BUFFER_SIZE-1], 0x00008067u);

    result = emit(encode_r_type(5, 5, 6, 0u, 0u, 0x33u)); // attempt ADD instruction
    printf("\nFull buffer:\n");
    check_result("Emit result", result, 0);
    check_result("Buffer position", code_buffer_pos, CODE_BUFFER_SIZE);
    check_result("Stored instruction", code_buffer[CODE_BUFFER_SIZE - 1], 0x00008067u);
}

void test_dynamic_add(void) {
    print_translation = 0;

    // small add instruction verification tests
    printf("\nDynamic ADD test: Basic addition\n");
    code_buffer_pos = 0;
    Mem[0] = 0x0312;
    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;
    Regs[3] = 0;
    uint16_t next_pc = translate_insn(0, Mem, Regs);
    check_result("Register result", Regs[3], 12);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);

    printf("\nDynamic ADD test: Register offsets\n"); // dynamic register offset
    Mem[1] = 0x0432;
    Regs[4] = 0;
    next_pc = translate_insn(1, Mem, Regs);
    check_result("Register result", Regs[4], 19);
    check_result("Next PC", next_pc, 2);
    check_result("Buffer position", code_buffer_pos, 16);

    printf("\nDynamic ADD test: Zero register\n"); // zero-register handling
    Mem[2] = 0x0012;
    next_pc = translate_insn(2, Mem, Regs);
    check_result("Register result", Regs[0], 0);
    check_result("Next PC", next_pc, 3);
    check_result("Buffer position", code_buffer_pos, 23);

    printf("\nDynamic ADD test: Buffer fallback\n"); // insuficient buffer capacity
    code_buffer_pos = CODE_BUFFER_SIZE - 4;
    Mem[3] = 0x0312;
    Regs[3] = 0;
    next_pc = translate_insn(3, Mem, Regs);
    check_result("Register result", Regs[3], 12);
    check_result("Next PC", next_pc, 4);
    check_result("Buffer position", code_buffer_pos, CODE_BUFFER_SIZE - 4);

    code_buffer_pos = 0;
    print_translation = 0;
}

void test_dynamic_sub(void) {
    printf("\nDynamic SUB test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x1312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 7;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 5);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);

    print_translation = 0;
}

void test_dynamic_and(void) {
    printf("\nDynamic AND test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x2312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 8);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);

    print_translation = 0;
}

void test_dynamic_or(void) {
    printf("\nDynamic OR test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x3312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 14);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);

    print_translation = 0;
}

void test_dynamic_xor(void) {
    printf("\nDynamic XOR test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x4312;

    Regs[0] = 0;
    Regs[1] = 12;
    Regs[2] = 10;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 6);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);

    print_translation = 0;
}

void test_dynamic_sl(void) {
    printf("\nDynamic SL test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x5312;

    Regs[0] = 0;
    Regs[1] = 0x800C;
    Regs[2] = 2;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 0x0030);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);
    check_result("Source load encoding", code_buffer[0], 0x00265283u);
    check_result("Shift instruction encoding", code_buffer[2], 0x006292B3u);
}

void test_dynamic_asr(void) {
    printf("\nDynamic ASR test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x6312;

    Regs[0] = 0;
    Regs[1] = 0x800C;
    Regs[2] = 2;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 0xE003);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);
    check_result("Signed source load encoding", code_buffer[0], 0x00261283u);
    check_result("Shift instruction encoding", code_buffer[2], 0x4062D2B3u);
}

void test_dynamic_lsr(void) {
    printf("\nDynamic LSR test:\n");

    code_buffer_pos = 0;
    print_translation = 0;

    Mem[0] = 0x7312;

    Regs[0] = 0;
    Regs[1] = 0x800C;
    Regs[2] = 2;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 0x2003);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 8);
    check_result("Source load encoding", code_buffer[0], 0x00265283u);
    check_result("Shift instruction encoding", code_buffer[2], 0x0062D2B3u);
}

void test_dynamic_ld(void) {
    printf("\nDynamic LD test:\n");

    code_buffer_pos = 0;

    Mem[0] = 0x8312;
    Mem[15] = 42;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Register result", Regs[3], 42);
    check_result("Memory unchanged", Mem[15], 42);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 11);
    check_result("Byte offset encoding", code_buffer[3], 0x00129293u);
    check_result("Address calculation encoding", code_buffer[4], 0x005582B3u);
    check_result("Memory load encoding", code_buffer[5], 0x0002D303u);
    check_result("Register store encoding", code_buffer[6], 0x00661323u);
}

void test_dynamic_st(void) {
    printf("\nDynamic ST test:\n");

    code_buffer_pos = 0;

    Mem[0] = 0x9312;
    Mem[15] = 0;

    Regs[0] = 0;
    Regs[1] = 10;
    Regs[2] = 5;
    Regs[3] = 42;

    uint16_t next_pc = translate_insn(0, Mem, Regs);

    check_result("Memory result", Mem[15], 42);
    check_result("Register unchanged", Regs[3], 42);
    check_result("Next PC", next_pc, 1);
    check_result("Buffer position", code_buffer_pos, 11);
    check_result("Byte offset encoding", code_buffer[3], 0x00129293u);
    check_result("Address calculation encoding", code_buffer[4], 0x005582B3u);
    check_result("Register load encoding", code_buffer[5], 0x00665303u);
    check_result("Memory store encoding", code_buffer[6], 0x00629023u);
}

void test_dynamic_immediate(void) {
    printf("\nDynamic immediate tests:\n");

    const char* names[] = {
        "ADD", "SUB", "AND", "OR", "XOR",
        "SL", "ASR", "LSR", "LD", "ST"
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

        Mem[0] = 0xF310 | opcode;
        Mem[1] = immediates[opcode];

        Regs[0] = 0;
        Regs[1] = operands[opcode];
        Regs[3] = (opcode == 9) ? 42 : 0;

        Mem[15] = (opcode == 8) ? 42 : 0;

        uint16_t next_pc = translate_insn(0, Mem, Regs);

        printf("%s immediate:\n", names[opcode]);

        if (opcode == 9) {
            check_result("Memory result",
                         Mem[15], expected[opcode]);
        } else {
            check_result("Register result",
                         Regs[3], expected[opcode]);
        }

        check_result("Next PC", next_pc, 2);

        check_result("Buffer position",
                     code_buffer_pos,
                     opcode <= 7 ? 9 : 12);

        check_result("Zero register", Regs[0], 0);
    }
}

void test_dynamic_jmp(void) {
    code_buffer_pos = 0;

    Mem[100] = 0xF31A;
    Mem[101] = 0x1234;

    Regs[0] = 0;
    Regs[1] = 20;
    Regs[3] = 0;

    uint16_t next_pc = translate_insn(100, Mem, Regs);

    check_result("JMP return address", Regs[3], 102);
    check_result("JMP target", next_pc, 0x1248);
    check_result("JMP source register", Regs[1], 20);
    check_result("JMP buffer position", code_buffer_pos, 9);

    uint32_t expected[] = {
        0x00250293,
        0x00561323,
        0x00265283,
        0x00001337,
        0x23430313,
        0x00628533,
        0x01051513,
        0x01055513,
        0x00008067
    };

    for (int i = 0; i < 9; i++) {
        check_result("JMP generated instruction",
                     code_buffer[i], expected[i]);
    }
}

void test_dynamic_conditional(void) {
    code_buffer_pos = 0;

    Mem[100] = 0xE012;
    Mem[101] = 0x1234;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 5;

    uint16_t next_pc = translate_insn(100, Mem, Regs);

    check_result("Conditional next PC", next_pc, 0x1234);
    check_result("Conditional buffer position", code_buffer_pos, 9);
    check_result("Conditional source register 1", Regs[1], 5);
    check_result("Conditional source register 2", Regs[2], 5);

    uint32_t expected[] = {
        0x00265283u,
        0x00465303u,
        0x00250513u,
        0x00629663u,
        0x00001537u,
        0x23450513u,
        0x01051513u,
        0x01055513u,
        0x00008067u
    };

    for (int i = 0; i < 9; i++) {
        check_result("Conditional generated instruction",
                     code_buffer[i], expected[i]);
    }
}

void test_conditional_conditions(void) {
    uint32_t expected_branch[] = {
        0x00629663u, // BNE
        0x00628663u, // BEQ
        0x0062D663u, // BGE
        0x0062C663u, // BLT
        0x0062F663u, // BGEU
        0x0062E663u  // BLTU
    };

    for (int c = 0; c < 6; c++) {
        code_buffer_pos = 0;

        Mem[100] = 0xE012 | (c << 8);
        Mem[101] = 200;

        Regs[0] = 0;
        Regs[1] = 5;
        Regs[2] = 7;

        translate_insn(100, Mem, Regs);

        uint32_t expected_load1 =
            (c == 2 || c == 3)
                ? 0x00261283u
                : 0x00265283u;

        uint32_t expected_load2 =
            (c == 2 || c == 3)
                ? 0x00461303u
                : 0x00465303u;

        check_result("Conditional first load",
                     code_buffer[0], expected_load1);

        check_result("Conditional second load",
                     code_buffer[1], expected_load2);

        check_result("Conditional inverse branch",
                     code_buffer[3], expected_branch[c]);

        check_result("Conditional buffer position",
                     code_buffer_pos, 9);
    }
}

void test_dynamic_nop(void) {
    code_buffer_pos = 0;

    Mem[100] = 0xD000;

    Regs[0] = 0;
    Regs[1] = 5;
    Regs[2] = 7;

    uint16_t next_pc = translate_insn(100, Mem, Regs);

    check_result("NOP next PC", next_pc, 101);
    check_result("NOP buffer position", code_buffer_pos, 4);
    check_result("NOP register 0", Regs[0], 0);
    check_result("NOP register 1", Regs[1], 5);
    check_result("NOP register 2", Regs[2], 7);
    check_result("NOP memory preservation", Mem[100], 0xD000);

    uint32_t expected[] = {
        0x00150513u,
        0x01051513u,
        0x01055513u,
        0x00008067u
    };

    for (int i = 0; i < 4; i++) {
        check_result("NOP generated instruction",
                     code_buffer[i], expected[i]);
    }
}

void run_verification_tests(void) {
    tests_passed = 0;
    tests_total = 0;
    test_encoders();
    test_immediate_encoding();
    test_code_buffer();
    test_buffer_capacity();
    test_dynamic_add();
    test_dynamic_sub();
    test_dynamic_and();
    test_dynamic_or();
    test_dynamic_xor();
    test_dynamic_sl();
    test_dynamic_asr();
    test_dynamic_lsr();
    test_dynamic_ld();
    test_dynamic_st();
    test_dynamic_immediate();
    test_dynamic_jmp();
    test_dynamic_conditional();
    test_conditional_conditions();
    test_dynamic_nop();

    printf("\nPASSED / TOTAL: %d / %d\n", tests_passed, tests_total);

    // Reset test state
    code_buffer_pos = 0;

    for (int i = 0; i < 65536; i++) {
        Mem[i] = 0;
    }

    for (int i = 0; i < 16; i++) {
        Regs[i] = 0;
    }
}
