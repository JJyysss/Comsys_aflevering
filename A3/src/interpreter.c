#include <stdint.h>

#define RISCV_RUNTIME 1
#define RUN_TESTS 0
#define ENABLE_JIT 1
#define RUN_JIT_TESTS 1
#define CODE_BUFFER_SIZE 1024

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
    Mem[0] = 0xF200;
    Mem[1] = 0x0014;
    Mem[2] = 0xF10A;
    Mem[3] = 0x000D;
    Mem[4] = 0xF700;
    Mem[5] = 0x000B;
    Mem[6] = 0xA000;
    Mem[7] = 0xF700;
    Mem[8] = 0x000C;
    Mem[9] = 0xA000;
    Mem[10] = 0xF700;
    Mem[11] = 0x000A;
    Mem[12] = 0xA000;
    Mem[13] = 0xF300;
    Mem[14] = 0x0002;
    Mem[15] = 0xE223;
    Mem[16] = 0x002A;
    Mem[17] = 0xFFF1;
    Mem[18] = 0x0003;
    Mem[19] = 0xF1F9;
    Mem[20] = 0x0000;
    Mem[21] = 0xF2F9;
    Mem[22] = 0x0001;
    Mem[23] = 0xF221;
    Mem[24] = 0x0001;
    Mem[25] = 0xF10A;
    Mem[26] = 0x000D;
    Mem[27] = 0xF2F9;
    Mem[28] = 0x0002;
    Mem[29] = 0xF2F8;
    Mem[30] = 0x0001;
    Mem[31] = 0xF221;
    Mem[32] = 0x0002;
    Mem[33] = 0xF10A;
    Mem[34] = 0x000D;
    Mem[35] = 0xF3F8;
    Mem[36] = 0x0002;
    Mem[37] = 0x0223;
    Mem[38] = 0xF1F8;
    Mem[39] = 0x0000;
    Mem[40] = 0xFFF0;
    Mem[41] = 0x0003;
    Mem[42] = 0xF01A;
    Mem[43] = 0x0000;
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
int emit(uint32_t insn);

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

uint32_t encode_sb_type (int imm, int rs2, int rs1, uint32_t func3, uint32_t opcode){
  uint32_t im13 = (uint32_t)imm & 0x1FFFu;
  uint32_t bit12 = (im13 >> 12) & 0x1u; 
  uint32_t bit10_5 = (im13 >> 5) & 0x3Fu; 
  uint32_t bit11 = (im13 >> 11) & 0x1u;
  uint32_t bit4_1 = (im13 >>1) & 0xFu;
  return (bit12 << 31) | (bit10_5 <<25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (bit4_1 << 8) | (bit11 << 7) | opcode;
} 


// helper for emitting an instruction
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

// helper function for translating instructions
sim_func translate_register(uint16_t PC, int d, int a, int b,
                            int opcode) {

  static const uint32_t funct7[8] =
    {0x00u, 0x20u, 0x00u, 0x00u, 0x00u, 0x00u, 0x20u, 0x00u};
  static const uint32_t funct3[8] =
    {0x0u, 0x0u, 0x7u, 0x6u, 0x4u, 0x1u, 0x5u, 0x5u};
  
  if (opcode < 0 || opcode > 9) {
    return 0;
  }

  int required;

  if (opcode == 8) {
    required = (d == 0) ? 10 : 11;
  } else if (opcode == 9) {
    required = 11;
  } else {
    required = (d == 0) ? 7 : 8;
  }

  if (CODE_BUFFER_SIZE - code_buffer_pos < required) {
    return 0;
  }

  uint32_t* start = &code_buffer[code_buffer_pos];

  emit(encode_i_type(RV_T0, RV_A2, 2*a, opcode == 6 ? 0x1u : 0x5u, 0x03u));
  emit(encode_i_type(RV_T1, RV_A2, 2*b, 0x5u, 0x03u));
  
  if (opcode <= 7) {
    emit(encode_r_type(RV_T0, RV_T0, RV_T1,
                       funct7[opcode], funct3[opcode], 0x33u));
    if (d != 0) {
      emit(encode_s_type(RV_T0, RV_A2, 2*d, 0x1u, 0x23u));
    }
  } else {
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
  }

  emit(encode_i_type(RV_A0, RV_A0, 1, 0x0u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x1u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x5u, 0x13u));
  emit(encode_i_type(0, 1, 0, 0x0u, 0x67u));

#if RISCV_RUNTIME
  sim_func generated = (sim_func) start;
  simulators[PC] = generated;
  return generated;
#else
  (void) PC;
  (void) start;
  return 0;
#endif
}

int emit_lui(int rd, int imm) {
  return emit(encode_u_type(rd, imm, 0b0110111));
}
int emit_srli(int rd, int rs1, int imm) {
  return emit(encode_i_type(rd, rs1, imm, 0b101, 0b0010011));
}

sim_func translate_immediate(uint16_t PC, int d, int a, int opcode_imm, uint16_t IR2) {
  static const uint32_t funct7[8] =
    {0x00u, 0x20u, 0x00u, 0x00u, 0x00u, 0x00u, 0x20u, 0x00u};
  static const uint32_t funct3[8] =
    {0x0u, 0x0u, 0x7u, 0x6u, 0x4u, 0x1u, 0x5u, 0x5u};
  
  if (opcode_imm < 0 || opcode_imm > 0xA) {
    return 0;
  }

  int required;

  if (opcode_imm == 8) {
    required = (d == 0) ? 11 : 12;
  } else if (opcode_imm == 9) {
    required = 12;
  } else if (opcode_imm == 0xA){
    required = (d==0)? 7: 9;
  } else {
    required = (d== 0)? 8: 9;
  }

  if (CODE_BUFFER_SIZE - code_buffer_pos < required) {
    return 0;
  }
  uint32_t* start = &code_buffer[code_buffer_pos];
if (opcode_imm == 0xA && d != 0) {
    emit(encode_i_type(RV_T0, RV_A0, 2, 0b000, 0b0010011));
    emit(encode_s_type(RV_T0, RV_A2, 2*d, 0b001, 0b0100011));
  }
  emit(encode_i_type(RV_T0, RV_A2, 2*a, opcode_imm == 6 ? 0x1u : 0x5u, 0x03u));
  emit_lui(RV_T1, IR2);
  emit_srli(RV_T1, RV_T1, 12);

  
  if (opcode_imm <= 7) {
    emit(encode_r_type(RV_T0, RV_T0, RV_T1,
                       funct7[opcode_imm], funct3[opcode_imm], 0x33u));
    if (d != 0) {
      emit(encode_s_type(RV_T0, RV_A2, 2*d, 0x1u, 0x23u));
    }
  } else if (opcode_imm <= 9) {
    emit(encode_r_type(RV_T0, RV_T0, RV_T1, 0x00u, 0x0u, 0x33u));
    emit(encode_i_type(RV_T0, RV_T0, 1, 0x1u, 0x13u));
    emit(encode_r_type(RV_T0, RV_A1, RV_T0, 0x00u, 0x0u, 0x33u));
    if (opcode_imm == 8) {
      emit(encode_i_type(RV_T1, RV_T0, 0, 0x5u, 0x03u));
      if (d != 0) {
        emit(encode_s_type(RV_T1, RV_A2, 2*d, 0x1u, 0x23u));
      }
    } else {
      emit(encode_i_type(RV_T1, RV_A2, 2*d, 0x5u, 0x03u));
      emit(encode_s_type(RV_T1, RV_T0, 0, 0x1u, 0x23u));
    } 
  } else{
    emit(encode_r_type(RV_A0, RV_T0, RV_T1, 0x00u, 0x0u, 0x33u));
  }

  if (opcode_imm != 0xA) {
  emit(encode_i_type(RV_A0, RV_A0, 2, 0x0u, 0x13u));
}
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x1u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x5u, 0x13u));
  emit(encode_i_type(0, 1, 0, 0x0u, 0x67u));
#if RISCV_RUNTIME
  sim_func generated = (sim_func) start;
  simulators[PC] = generated;
  return generated;
#else
  (void) PC;
  (void) start;
  return 0;
#endif
}

sim_func translate_branch(uint16_t PC,  int a, int b, int c, uint16_t IR2) {
  // beq, bne, blt, bge, bltu, bgeu
  static const uint32_t funct3[6] =
    {0x0u, 0x1u, 0x4u, 0x5u, 0x6u, 0x7u};
  if (c < 0 || c > 5) {
    return 0;
  }
  int required = 10;

  if (CODE_BUFFER_SIZE - code_buffer_pos < required) {
    return 0;
  }
  uint32_t* start = &code_buffer[code_buffer_pos];
  
  if (c == 2 || c == 3){
    // use lh
    emit(encode_i_type(RV_T0, RV_A2, 2*a, 0x1u, 0x03u));
    emit(encode_i_type(RV_T1, RV_A2, 2*b, 0x1u, 0x03u));
  } else{
    emit(encode_i_type(RV_T0, RV_A2, 2*a, 0x5u, 0x03u));
    emit(encode_i_type(RV_T1, RV_A2, 2*b, 0x5u, 0x03u));
  }
  emit(encode_sb_type(20, RV_T1, RV_T0, funct3[c], 0x63u)); 
  emit(encode_i_type(RV_A0, RV_A0, 2, 0x0u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x1u, 0x13u));
  emit(encode_i_type(RV_A0, RV_A0, 16, 0x5u, 0x13u)); 
  emit(encode_i_type(0, 1, 0, 0x0u, 0x67u)); 

  emit_lui(RV_A0, IR2); 
  emit_srli(RV_A0, RV_A0, 12); 
  emit(encode_i_type(0, 1, 0, 0x0u, 0x67u));
  #if RISCV_RUNTIME
  sim_func generated = (sim_func) start;
  simulators[PC] = generated;
  return generated;
  #else
  (void) PC;
  (void) start;
  return 0;
  #endif

}

// JIT instruction translation
uint16_t translate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs) {

  uint16_t IR = Mem[PC];
  int d = 0xF & (IR >> 8);
  int a = 0xF & (IR >> 4);
  int b = 0xF & IR;
  int c = d;
  int opcode = IR >> 12;
  uint16_t NextPC = PC + 1;

  // Attempt translation of register-based instructions
  if (opcode <= 9) {
    sim_func generated = translate_register(PC, d, a, b, opcode);
    if (generated) {
      return generated(PC, Mem, Regs);
    }
  } else if (opcode == 0xF){
   sim_func generated =  translate_immediate(PC, d, a, b, Mem[PC + 1]);
   if (generated) {
      return generated(PC, Mem, Regs);
    }
  } else if (opcode == 0xE){
    sim_func generated = translate_branch(PC, a, b, c, Mem[PC + 1]);
    if (generated) {
      return generated(PC, Mem, Regs);
    }
  }

  // Original interpreter fallback
  switch (opcode) {
    case 0: Regs[d] = Regs[a] + Regs[b]; break;
    case 1: Regs[d] = Regs[a] - Regs[b]; break;
    case 2: Regs[d] = Regs[a] & Regs[b]; break;
    case 3: Regs[d] = Regs[a] | Regs[b]; break;
    case 4: Regs[d] = Regs[a] ^ Regs[b]; break;
    case 5: Regs[d] = Regs[a] << Regs[b]; break;
    case 6: Regs[d] = ((int16_t)Regs[a]) >>  Regs[b]; break;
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


