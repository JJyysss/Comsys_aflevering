#include <stdint.h>

#define RISCV_RUNTIME 1
#define ENABLE_JIT 0
#define RUN_TESTS 0
#define RUN_JIT_TESTS 0
#define CODE_BUFFER_SIZE 1024

#define PROGRAM_FIBONACCI 0
#define PROGRAM_SUM 1
#define PROGRAM_ARRAY_SUM 2

#define TEST_PROGRAM PROGRAM_ARRAY_SUM
#define INPUT_SIZE 0

// RISC-V register identifiers
#define RV_T0 5
#define RV_T1 6
#define RV_A0 10
#define RV_A1 11
#define RV_A2 12

#if RUN_TESTS
#include <stdio.h>
int print_translation = 0;
#endif

uint32_t code_buffer[CODE_BUFFER_SIZE];
int code_buffer_pos = 0;

uint16_t Mem[65536];
uint16_t Regs[16];

// Type of function simulating an instruction
typedef uint16_t (*sim_func)(uint16_t, uint16_t*, uint16_t*);

// Installed simulator functions - one entry for each possible instruction start address
sim_func simulators[65536];

void simulate(uint16_t* Mem, uint16_t* Regs);
void PrintString(const char* str);
void Exit();

void init_mem(uint16_t* Mem) { // just an example. Will print fib(20). You can put a different MiniRISC program here.
#if TEST_PROGRAM == PROGRAM_FIBONACCI
  Mem[0] = 0xF200; Mem[1] = INPUT_SIZE; Mem[2] = 0xF10A; Mem[3] = 0x000D; Mem[4] = 0xF700;
  Mem[5] = 0x000B; Mem[6] = 0xA000; Mem[7] = 0xF700; Mem[8] = 0x000C; Mem[9] = 0xA000;
  Mem[10] = 0xF700; Mem[11] = 0x000A; Mem[12] = 0xA000; Mem[13] = 0xF300; Mem[14] = 0x0002;
  Mem[15] = 0xE223; Mem[16] = 0x002A; Mem[17] = 0xFFF1; Mem[18] = 0x0003; Mem[19] = 0xF1F9;
  Mem[20] = 0x0000; Mem[21] = 0xF2F9; Mem[22] = 0x0001; Mem[23] = 0xF221; Mem[24] = 0x0001;
  Mem[25] = 0xF10A; Mem[26] = 0x000D; Mem[27] = 0xF2F9; Mem[28] = 0x0002; Mem[29] = 0xF2F8;
  Mem[30] = 0x0001; Mem[31] = 0xF221; Mem[32] = 0x0002; Mem[33] = 0xF10A; Mem[34] = 0x000D;
  Mem[35] = 0xF3F8; Mem[36] = 0x0002; Mem[37] = 0x0223; Mem[38] = 0xF1F8; Mem[39] = 0x0000;
  Mem[40] = 0xFFF0; Mem[41] = 0x0003; Mem[42] = 0xF01A; Mem[43] = 0x0000;
#elif TEST_PROGRAM == PROGRAM_SUM
  Mem[0] = 0xF100; Mem[1] = INPUT_SIZE; Mem[2] = 0xF200; Mem[3] = 0x0000; Mem[4] = 0xF300;
  Mem[5] = 0x0000; Mem[6] = 0xE531; Mem[7] = 0x000D; Mem[8] = 0xF330; Mem[9] = 0x0001;
  Mem[10] = 0x0223; Mem[11] = 0xF00A; Mem[12] = 0x0006; Mem[13] = 0xF700; Mem[14] = 0x000B;
  Mem[15] = 0xA000; Mem[16] = 0xF700; Mem[17] = 0x000C; Mem[18] = 0xA000; Mem[19] = 0xF700;
  Mem[20] = 0x000A; Mem[21] = 0xA000;
#elif TEST_PROGRAM == PROGRAM_ARRAY_SUM
  Mem[0] = 0xF100; Mem[1] = INPUT_SIZE; Mem[2] = 0xF200; Mem[3] = 0x0000; Mem[4] = 0xF300;
  Mem[5] = 0x0000; Mem[6] = 0xF400; Mem[7] = 0x0400; Mem[8] = 0xE531; Mem[9] = 0x0011;
  Mem[10] = 0xF530; Mem[11] = 0x0001; Mem[12] = 0x9543; Mem[13] = 0xF330; Mem[14] = 0x0001;
  Mem[15] = 0xF00A; Mem[16] = 0x0008; Mem[17] = 0xF300; Mem[18] = 0x0000; Mem[19] = 0xE531;
  Mem[20] = 0x001B; Mem[21] = 0x8543; Mem[22] = 0x0225; Mem[23] = 0xF330; Mem[24] = 0x0001;
  Mem[25] = 0xF00A; Mem[26] = 0x0013; Mem[27] = 0xF700; Mem[28] = 0x000B; Mem[29] = 0xA000;
  Mem[30] = 0xF700; Mem[31] = 0x000C; Mem[32] = 0xA000; Mem[33] = 0xF700; Mem[34] = 0x000A;
  Mem[35] = 0xA000;
#else
  #error "Ivalid test program"
#endif
}

void init_regs(uint16_t* Regs) {
  Regs[0] = 0;       // should appear always as 0
  Regs[15] = 0xFFFF; // stack pointer, should point to end of memory
}

#if RUN_TESTS
// forward declarations for verification tests
uint16_t translate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs);
uint32_t encode_r_type(int rd, int rs1, int rs2,
                       uint32_t func7, uint32_t func3, uint32_t opcode);
uint32_t encode_i_type(int rd, int rs1, int imm,
                       uint32_t func3, uint32_t opcode);
uint32_t encode_s_type(int rs2, int rs1, int imm,
                       uint32_t func3, uint32_t opcode);
uint32_t encode_u_type(int rd, int imm, uint32_t opcode);
uint32_t encode_b_type(int rs1, int rs2, int imm,
                       uint32_t func3, uint32_t opcode);
int emit(uint32_t insn);
void emit_immediate(int rd, uint16_t imm);
void emit_return(void);
int has_capacity(int required);

#include "tests/verification_tests.c"
#endif

#if RUN_JIT_TESTS
uint16_t translate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs);

#include "tests/jit_verification_tests.c"
#endif

void main() {
  #if RUN_TESTS
    run_verification_tests();
  #endif

  #if RUN_JIT_TESTS
    run_jit_verification_tests();
  #endif

  init_mem(Mem);
  init_regs(Regs);
  simulate(Mem, Regs);

  // don't come here, but if we do
  PrintString("Simulation went to 0\n");
  Exit();
}

// little helpers
void syscall();
int eval_condition(int condition, uint16_t x, uint16_t y);

// Called one insn at a time to simulate it.
uint16_t simulate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs) {

    uint16_t IR = Mem[PC];
    int d = 0xF & (IR >> 8);
    int a = 0xF & (IR >> 4);
    int b = 0xF & IR;
    int c = d;
    uint16_t NextPC = PC + 1;
    switch (IR >> 12) {
      case 0: Regs[d] = Regs[a] + Regs[b]; break;
      case 1: Regs[d] = Regs[a] - Regs[b]; break;
      case 2: Regs[d] = Regs[a] & Regs[b]; break;
      case 3: Regs[d] = Regs[a] | Regs[b]; break;
      case 4: Regs[d] = Regs[a] ^ Regs[b]; break;
      case 5: Regs[d] = Regs[a] << Regs[b]; break;
      case 6: Regs[d] = ((int16_t)Regs[a]) >>  Regs[b]; break;;
      case 7: Regs[d] = Regs[a] >> Regs[b]; break;
      case 8: Regs[d] = Mem[Regs[a] + Regs[b]]; break;
      case 9: Mem[Regs[a] + Regs[b]] = Regs[d]; break;
      case 0xA: syscall();
      case 0xB: case 0xC: break; case 0xD: break; // nop
      case 0xE: 
        NextPC = PC+2;
        if (eval_condition(c, Regs[a], Regs[b])) {
          uint16_t IR2 = Mem[PC+1];
          NextPC = IR2;
        }
        break;
      case 0xF: {
        uint16_t IR2 = Mem[PC+1]; NextPC = PC+2;
        switch (b) {
          case 0: Regs[d] = Regs[a] + IR2; break;
          case 1: Regs[d] = Regs[a] - IR2; break;
          case 2: Regs[d] = Regs[a] & IR2; break;
          case 3: Regs[d] = Regs[a] | IR2; break;
          case 4: Regs[d] = Regs[a] ^ IR2; break;
          case 5: Regs[d] = Regs[a] << IR2; break;
          case 6: Regs[d] = ((int16_t)Regs[a]) >> IR2; break;
          case 7: Regs[d] = Regs[a] >> IR2; break;
          case 8: Regs[d] = Mem[Regs[a] + IR2]; break;
          case 9: Mem[Regs[a] + IR2] = Regs[d]; break;
          case 0xA: if (d) Regs[d] = NextPC; NextPC = Regs[a] + IR2; break;
        }
      }
    }
    Regs[0] = 0; // r0 is always zero!
    return NextPC;
}

// General type-based RISC-V encoding functions
// Encoder register arguments follow RISC-V assembly operand order.
//
// R-type: rd, rs1, rs2
// I-type: rd, rs1
// S-type: rs2, rs1 (value, base address)
// U-type: rd
// B-type: rs1, rs2
//
// Immediate values precede function and opcode fields.
uint32_t encode_r_type(int rd, int rs1, int rs2,
                       uint32_t func7, uint32_t func3, uint32_t opcode) {
  return (func7 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) |
         (rd << 7) | opcode;
}
uint32_t encode_i_type(int rd, int rs1, int imm,
                       uint32_t func3, uint32_t opcode) {
  return (((uint32_t)imm & 0xFFFu) << 20) |
         (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;
}
uint32_t encode_s_type(int rs2, int rs1, int imm,
                       uint32_t func3, uint32_t opcode) {
  uint32_t imm12 = (uint32_t)imm & 0xFFFu;
  uint32_t imm_lo = imm12 & 0x1Fu;
  uint32_t imm_hi = imm12 >> 5;
  return (imm_hi << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) |
         (imm_lo << 7) | opcode;
}
uint32_t encode_u_type(int rd, int imm, uint32_t opcode) {
  return (((uint32_t)imm & 0xFFFFFu) << 12) | (rd << 7) | opcode;
}
uint32_t encode_b_type(int rs1, int rs2, int imm,
                       uint32_t func3, uint32_t opcode) {
  uint32_t imm13 = (uint32_t)imm & 0x1FFFu;
  uint32_t imm_12   = (imm13 >> 12) & 0x1u;
  uint32_t imm_10_5 = (imm13 >> 5)  & 0x3Fu;
  uint32_t imm_4_1  = (imm13 >> 1)  & 0xFu;
  uint32_t imm_11   = (imm13 >> 11) & 0x1u;
  return (imm_12 << 31) | (imm_10_5 << 25) | (rs2 << 20) | (rs1 << 15) |
         (func3 << 12) | (imm_4_1 << 8) | (imm_11 << 7) | opcode;
}

// helper functions for emitting an instruction
int emit(uint32_t insn) {
  if (code_buffer_pos >= CODE_BUFFER_SIZE) {
#if RUN_TESTS
    PrintString("\nInstruction rejected - no more buffer capacity\n");
#endif
    return 0;
  }
  code_buffer[code_buffer_pos++] = insn;
  return 1;
}
void emit_immediate(int rd, uint16_t imm) {
  uint32_t upper = ((uint32_t)imm + 0x800u) >> 12;
  uint32_t lower = imm & 0xFFFu;
  emit(encode_u_type(rd, upper, 0x37u));
  emit(encode_i_type(rd, rd, lower, 0x0u, 0x13u));
}
void emit_return(void) {
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x1u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x5u, 0x13u));
  emit(encode_i_type(0, 1, 0, 0x0u, 0x67u));
}

// helper function for capacity check
int has_capacity(int required) {
  return CODE_BUFFER_SIZE - code_buffer_pos >= required;
}

// helper function for translating instructions
uint32_t* translate_operation(int d, int a, int b,
                             int opcode, int is_imm) {

  static const uint32_t funct7[8] =
    {0x00u, 0x20u, 0x00u, 0x00u, 0x00u, 0x00u, 0x20u, 0x00u};
  static const uint32_t funct3[8] =
    {0x0u, 0x0u, 0x7u, 0x6u, 0x4u, 0x1u, 0x5u, 0x5u};
  
  if (opcode < 0 || opcode > 0xA) {
    return 0;
  }

  if (opcode == 0xA && !is_imm) {
    return 0;
  }

  int required;

  if (opcode == 0xA) {
    required = (d == 0) ? 7 : 9;
  } else {
    if (opcode == 8) {
      required = (d == 0) ? 10 : 11;
    } else if (opcode == 9) {
      required = 11;
    } else {
      required = (d == 0) ? 7 : 8;
    }
    if (is_imm) {
      required++;
    }
  }

  if (!has_capacity(required)) {
    return 0;
  }

  uint32_t* start = &code_buffer[code_buffer_pos];

  if (opcode == 0xA && d != 0) {
    emit(encode_i_type(RV_T0, RV_A0, 2, 0x0u, 0x13u));
    emit(encode_s_type(RV_T0, RV_A2, 2*d, 0x1u, 0x23u));
  }

  emit(encode_i_type(RV_T0, RV_A2, 2*a, opcode == 6 ? 0x1u : 0x5u, 0x03u));
  
  if (is_imm) {
    emit_immediate(RV_T1, b);
  } else {
    emit(encode_i_type(RV_T1, RV_A2, 2*b, 0x5u, 0x03u));
  }
  
  if (opcode <= 7) {
    emit(encode_r_type(RV_T0, RV_T0, RV_T1,
                       funct7[opcode], funct3[opcode], 0x33u));
    if (d != 0) {
      emit(encode_s_type(RV_T0, RV_A2, 2*d, 0x1u, 0x23u));
    }
  } else if (opcode <= 9) {
    emit(encode_r_type(RV_T0, RV_T0, RV_T1, 0x00u, 0x0u, 0x33u));
    emit(encode_i_type(RV_T0, RV_T0, 1, 0x1u, 0x13u));
    emit(encode_r_type(RV_T0, RV_A1, RV_T0, 0x00u, 0x0u, 0x33u));
    if (opcode == 8) {
      emit(encode_i_type(RV_T1, RV_T0, 0, 0x5u, 0x03u));
      if (d != 0) {
        emit(encode_s_type(RV_T1, RV_A2, 2*d, 0x1u, 0x23u));
      }
    } else {
      emit(encode_i_type(RV_T1, RV_A2, 2*d, 0x5u, 0x03u));
      emit(encode_s_type(RV_T1, RV_T0, 0, 0x1u, 0x23u));
    }
  } else if (opcode == 0xA) {
    emit(encode_r_type(RV_A0, RV_T0, RV_T1, 0x00u, 0x0u, 0x33u));
  }

  if (opcode != 0xA) {
    emit(encode_i_type(RV_A0, RV_A0, is_imm ? 2 : 1, 0x0u, 0x13u));
  }

  emit_return();

  return start;
}

uint32_t* translate_conditional(int c, int a, int b, uint16_t target) {
  static const uint32_t funct3[6] = {0x1u, 0x0u, 0x5u, 0x4u, 0x7u, 0x6u};

  if (c < 0 || c > 5) {
    return 0;
  }

  if (!has_capacity(9)) {
    return 0;
  }

  uint32_t* start = &code_buffer[code_buffer_pos];
  uint32_t load_funct3 = (c == 2 || c == 3) ? 0x1u : 0x5u;

  emit(encode_i_type(RV_T0, RV_A2, 2*a, load_funct3, 0x03u));
  emit(encode_i_type(RV_T1, RV_A2, 2*b, load_funct3, 0x03u));
  emit(encode_i_type(RV_A0, RV_A0, 2, 0x0u, 0x13u));
  emit(encode_b_type(RV_T0, RV_T1, 12, funct3[c], 0x63u));

  emit_immediate(RV_A0, target);
  emit_return();

  return start;
}

// JIT instruction translation
uint16_t translate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs) {

  uint16_t IR = Mem[PC];
  int d = 0xF & (IR >> 8);
  int a = 0xF & (IR >> 4);
  int b = 0xF & IR;
  int opcode = IR >> 12;
  uint32_t* start = 0;

  // Attempt translation of register-based instructions
  if (opcode <= 9) {
    start = translate_operation(d, a, b, opcode, 0);
  } else if (opcode == 0xF && b <= 0xA) {
    start = translate_operation(d, a, Mem[PC + 1], b, 1);
  } else if (opcode == 0xE && PC != 0xFFFFu) {
    start = translate_conditional(d, a, b, Mem[PC + 1]);
  } else if (opcode == 0xD && has_capacity(4)) {
    start = &(code_buffer[code_buffer_pos]);
    emit(encode_i_type(RV_A0, RV_A0, 1, 0x0u, 0x13u));
    emit_return();
  }

#if RISCV_RUNTIME
  if (start) {
    sim_func generated = (sim_func) start;
    simulators[PC] = generated;
    return generated(PC, Mem, Regs);
  }  
#else
  (void) start;
#endif

  // Original interpreter fallback
  return simulate_insn(PC, Mem, Regs);
}

// little helper function for conditional jumps
int eval_condition(int condition, uint16_t x, uint16_t y) {
  switch(condition) {
    case 0 : return x == y;
    case 1 : return x != y;
    case 2 : return (int16_t)x < (int16_t)y;
    case 3 : return (int16_t)x >= (int16_t)y;
    case 4 : return x < y;
    case 5 : return x >= y;
  }
  return 0;
}

// Simulator main loop

int initialization_limit = 0;
void simulate(uint16_t* Mem, uint16_t* Regs) {
  uint16_t PC = 0;
  do {
    // initialize any needed part of the 'simulators' table
    while (initialization_limit <= PC) {
#if ENABLE_JIT
      simulators[initialization_limit++] = &translate_insn;
#else
      simulators[initialization_limit++] = &simulate_insn;
#endif
    }
    PC = (*simulators[PC])(PC, Mem, Regs);
  } while (PC); // jumping to 0 terminates...
}


//-------- Syscalls ------------

#if RISCV_RUNTIME
// variant for CompSys simulator compiled with CompSys cross-compiler

#include "lib.h"
void PrintString(const char* str) { print_string(str);  }
void PrintNL() { PrintString("\n"); }
void PrintInt(int n) {
    char buffer[20]; // more than plenty
    uns_to_str(buffer, n);
    print_string(buffer);
}
void Exit() { terminate(-1); }

#else

// variant for running without simulation
#include <stdlib.h>
#include <stdio.h>
void PrintNL() { printf("\n"); }
void PrintInt(int num) { printf("%d", num); }
void PrintString(const char* str) { printf("%s", str); }
void Exit() { exit(-1); }
#endif


void syscall() {
  switch (Regs[7]) {
    case 12: PrintNL(); break;
    case 11: PrintInt(Regs[2]); break;
    case 10: PrintString("Exit called\n"); Exit(); break;
    default: PrintString("Unknown syscall\n"); Exit(); break;
  }
}


