#ifndef CAPSTONE_NEWARM_H
#define CAPSTONE_NEWARM_H

/* Capstone Disassembly Engine */
/* By Your Name <your.email@example.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include <assert.h>
#include <string.h>

#include "cs_operand.h"
#include "platform.h"

#ifdef _MSC_VER
#pragma warning(disable:4201)
#endif

// Enums corresponding to condition codes
typedef enum CondCodes {
  NEWARMCC_EQ, // Equal
  NEWARMCC_NE, // Not equal
  NEWARMCC_HS, // Carry set/unsigned higher or same
  NEWARMCC_LO, // Carry clear/unsigned lower
  NEWARMCC_MI, // Minus/negative
  NEWARMCC_PL, // Plus/positive or zero
  NEWARMCC_VS, // Overflow
  NEWARMCC_VC, // No overflow
  NEWARMCC_HI, // Unsigned higher
  NEWARMCC_LS, // Unsigned lower or same
  NEWARMCC_GE, // Signed greater than or equal
  NEWARMCC_LT, // Signed less than
  NEWARMCC_GT, // Signed greater than
  NEWARMCC_LE, // Signed less than or equal
  NEWARMCC_AL, // Always (unconditional)
  NEWARMCC_UNDEF = 15, // Undefined
} NEWARMCC_CondCodes;

inline static NEWARMCC_CondCodes NEWARMCC_getOppositeCondition(NEWARMCC_CondCodes CC)
{
  switch (CC) {
  default:
    assert(0);
  case NEWARMCC_EQ: return NEWARMCC_NE;
  case NEWARMCC_NE: return NEWARMCC_EQ;
  case NEWARMCC_HS: return NEWARMCC_LO;
  case NEWARMCC_LO: return NEWARMCC_HS;
  case NEWARMCC_MI: return NEWARMCC_PL;
  case NEWARMCC_PL: return NEWARMCC_MI;
  case NEWARMCC_VS: return NEWARMCC_VC;
  case NEWARMCC_VC: return NEWARMCC_VS;
  case NEWARMCC_HI: return NEWARMCC_LS;
  case NEWARMCC_LS: return NEWARMCC_HI;
  case NEWARMCC_GE: return NEWARMCC_LT;
  case NEWARMCC_LT: return NEWARMCC_GE;
  case NEWARMCC_GT: return NEWARMCC_LE;
  case NEWARMCC_LE: return NEWARMCC_GT;
  }
}

/// Shift types
typedef enum newarm_shifter {
  NEWARM_SFT_INVALID = 0,
  NEWARM_SFT_ASR,    // Arithmetic shift right
  NEWARM_SFT_LSL,    // Logical shift left
  NEWARM_SFT_LSR,    // Logical shift right
  NEWARM_SFT_ROR,    // Rotate right
  NEWARM_SFT_RRX,    // Rotate right with extend
} newarm_shifter;

/// Operand type for instruction's operands
typedef enum newarm_op_type {
  NEWARM_OP_INVALID = CS_OP_INVALID,
  NEWARM_OP_REG = CS_OP_REG,
  NEWARM_OP_IMM = CS_OP_IMM,
  NEWARM_OP_FP = CS_OP_FP,
  NEWARM_OP_PRED = CS_OP_PRED,
  NEWARM_OP_MEM = CS_OP_MEM,
} newarm_op_type;

/// Instruction operand referring to memory
typedef struct newarm_op_mem {
  unsigned int base;    // base register
  unsigned int index;   // index register
  int scale;           // scale for index register
  int disp;            // displacement/offset value
  int lshift;          // left-shift on index register
} newarm_op_mem;

/// Instruction operand
typedef struct cs_newarm_op {
  int vector_index;    // Vector Index for vector operands

  struct {
    newarm_shifter type;
    unsigned int value;
  } shift;

  newarm_op_type type;  // operand type

  union {
    unsigned int reg;   // register value
    int64_t imm;        // immediate value
    int pred;           // Predicate operand value
    double fp;          // floating point value
    newarm_op_mem mem;  // memory operand
  };

  bool subtracted;     // if TRUE, operand is subtracted from base
  uint8_t access;      // access type (READ/WRITE)
  int8_t lane;         // vector lane index
} cs_newarm_op;

#define MAX_NEWARM_OPS 4

/// Instruction structure
typedef struct cs_newarm {
  NEWARMCC_CondCodes cc;       // conditional code
  bool update_flags;           // does this insn update flags?
  bool post_index;             // post-indexed addressing
  uint8_t op_count;            // number of operands
  cs_newarm_op operands[MAX_NEWARM_OPS]; // operands
} cs_newarm;

/// Registers
typedef enum newarm_reg {
  NEWARM_REG_INVALID = 0,
  
  // General purpose registers
  NEWARM_REG_R0,
  NEWARM_REG_R1,
  NEWARM_REG_R2,
  NEWARM_REG_R3,
  NEWARM_REG_R4,
  NEWARM_REG_R5,
  NEWARM_REG_R6,
  NEWARM_REG_R7,
  NEWARM_REG_R8,
  NEWARM_REG_R9,
  NEWARM_REG_R10,
  NEWARM_REG_R11,
  NEWARM_REG_R12,
  NEWARM_REG_SP,
  NEWARM_REG_LR,
  NEWARM_REG_PC,
  
  // Floating point/vector registers
  NEWARM_REG_S0,
  NEWARM_REG_S1,
  // ... more FP registers ...
  NEWARM_REG_S31,
  
  NEWARM_REG_D0,
  // ... more double registers ...
  NEWARM_REG_D31,
  
  NEWARM_REG_Q0,
  // ... more quad registers ...
  NEWARM_REG_Q15,
  
  // Special registers
  NEWARM_REG_APSR,
  NEWARM_REG_CPSR,
  
  NEWARM_REG_ENDING,
} newarm_reg;

/// Instructions
typedef enum newarm_insn {
  NEWARM_INS_INVALID,
  
  // Data processing
  NEWARM_INS_ADD,
  NEWARM_INS_ADC,
  NEWARM_INS_SUB,
  NEWARM_INS_SBC,
  NEWARM_INS_AND,
  NEWARM_INS_ORR,
  NEWARM_INS_EOR,
  NEWARM_INS_BIC,
  NEWARM_INS_MOV,
  NEWARM_INS_MVN,
  
  // Multiply/divide
  NEWARM_INS_MUL,
  NEWARM_INS_MLA,
  NEWARM_INS_UMULL,
  NEWARM_INS_SDIV,
  NEWARM_INS_UDIV,
  
  // Load/store
  NEWARM_INS_LDR,
  NEWARM_INS_STR,
  NEWARM_INS_LDM,
  NEWARM_INS_STM,
  
  // Branch
  NEWARM_INS_B,
  NEWARM_INS_BL,
  NEWARM_INS_BX,
  
  // Floating point
  NEWARM_INS_VADD,
  NEWARM_INS_VSUB,
  NEWARM_INS_VMUL,
  NEWARM_INS_VMLA,
  NEWARM_INS_VABS,
  
  // System
  NEWARM_INS_SVC,
  NEWARM_INS_CPS,
  
  NEWARM_INS_ENDING,
} newarm_insn;

/// Instruction groups
typedef enum newarm_insn_group {
  NEWARM_GRP_INVALID = 0,
  
  // Generic groups
  NEWARM_GRP_JUMP,
  NEWARM_GRP_CALL,
  NEWARM_GRP_RET,
  NEWARM_GRP_INT,
  NEWARM_GRP_PRIVILEGE,
  NEWARM_GRP_BRANCH_RELATIVE,
  
  // Architecture-specific groups
  NEWARM_FEATURE_HasVFP,
  NEWARM_FEATURE_HasNEON,
  NEWARM_FEATURE_HasThumb2,
  NEWARM_FEATURE_HasDSP,
  
  NEWARM_GRP_ENDING,
} newarm_insn_group;

#ifdef __cplusplus
}
#endif

#endif