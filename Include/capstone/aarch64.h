#ifndef CAPSTONE_RISCV_H
#define CAPSTONE_RISCV_H

/* Capstone Disassembly Engine */
/* By Your Name <your@email.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include "cs_operand.h"
#include "platform.h"

#include <assert.h>

#ifdef _MSC_VER
#pragma warning(disable : 4201)
#endif

/// RISC-V shift type
typedef enum riscv_shifter {
  RISCV_SFT_INVALID = 0,
  RISCV_SFT_SLL = 1,    // Shift Left Logical
  RISCV_SFT_SRL = 2,    // Shift Right Logical
  RISCV_SFT_SRA = 3,    // Shift Right Arithmetic
} riscv_shifter;

/// RISC-V operand type
typedef enum riscv_op_type {
  RISCV_OP_INVALID = CS_OP_INVALID,
  RISCV_OP_REG = CS_OP_REG,
  RISCV_OP_IMM = CS_OP_IMM,
  RISCV_OP_MEM = CS_OP_MEM,
  RISCV_OP_FP = CS_OP_FP,
  RISCV_OP_CIMM = CS_OP_SPECIAL + 0,  // Compressed immediate
  RISCV_OP_UIMM = CS_OP_SPECIAL + 1,  // Unsigned immediate
} riscv_op_type;

/// RISC-V registers
typedef enum riscv_reg {
  RISCV_REG_INVALID = 0,
  
  // Integer registers
  RISCV_REG_X0,
  RISCV_REG_X1,
  RISCV_REG_X2,
  // ... up to X31
  RISCV_REG_X31,
  
  // Floating point registers
  RISCV_REG_F0,
  RISCV_REG_F1,
  // ... up to F31
  RISCV_REG_F31,
  
  // Control and status registers
  RISCV_REG_CSR0,
  RISCV_REG_CSR1,
  // ... other CSRs
  RISCV_REG_CSR4095,
  
  // Aliases
  RISCV_REG_ZERO = RISCV_REG_X0,
  RISCV_REG_RA = RISCV_REG_X1,
  RISCV_REG_SP = RISCV_REG_X2,
  RISCV_REG_GP = RISCV_REG_X3,
  RISCV_REG_TP = RISCV_REG_X4,
  RISCV_REG_T0 = RISCV_REG_X5,
  // ... other aliases
  
  RISCV_REG_ENDING
} riscv_reg;

/// RISC-V instruction operand
typedef struct riscv_op_mem {
  riscv_reg base;
  riscv_reg index;
  int32_t disp;
} riscv_op_mem;

/// Instruction operand
typedef struct cs_riscv_op {
  riscv_op_type type;
  union {
    riscv_reg reg;       // register value
    int64_t imm;         // immediate value
    double fp;           // floating point value
    riscv_op_mem mem;    // memory operand
  };
  
  /// How is this operand accessed? (READ, WRITE or READ|WRITE)
  uint8_t access;
} cs_riscv_op;

#define MAX_RISCV_OPS 8

/// Instruction structure
typedef struct cs_riscv {
  bool update_flags;     // does this insn update flags?
  
  /// Number of operands
  uint8_t op_count;
  
  cs_riscv_op operands[MAX_RISCV_OPS]; // operands for this instruction
} cs_riscv;

/// RISC-V instructions
typedef enum riscv_insn {
  RISCV_INS_INVALID = 0,
  
  // Integer instructions
  RISCV_INS_ADD,
  RISCV_INS_ADDI,
  RISCV_INS_SUB,
  RISCV_INS_LUI,
  RISCV_INS_AUIPC,
  
  // Load/store instructions
  RISCV_INS_LB,
  RISCV_INS_LH,
  RISCV_INS_LW,
  RISCV_INS_LD,
  RISCV_INS_SB,
  RISCV_INS_SH,
  RISCV_INS_SW,
  RISCV_INS_SD,
  
  // Branch instructions
  RISCV_INS_BEQ,
  RISCV_INS_BNE,
  RISCV_INS_BLT,
  RISCV_INS_BGE,
  RISCV_INS_BLTU,
  RISCV_INS_BGEU,
  
  // Jump instructions
  RISCV_INS_JAL,
  RISCV_INS_JALR,
  
  // System instructions
  RISCV_INS_ECALL,
  RISCV_INS_EBREAK,
  
  // ... many more instructions
  
  RISCV_INS_ENDING
} riscv_insn;

#ifdef __cplusplus
}
#endif

#endif // CAPSTONE_RISCV_H