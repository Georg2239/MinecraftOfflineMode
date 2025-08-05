#ifndef CAPSTONE_ARM_H
#define CAPSTONE_ARM_H

/* Capstone Disassembly Engine */
/* By Your Name <your@email.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include "platform.h"

#ifdef _MSC_VER
#pragma warning(disable:4201)
#endif

#define ARM_OPERAND_COUNT 4

/// ARM registers and special registers
typedef enum arm_reg {
    ARM_REG_INVALID = 0,

    ARM_REG_R0,
    ARM_REG_R1,
    ARM_REG_R2,
    ARM_REG_R3,
    ARM_REG_R4,
    ARM_REG_R5,
    ARM_REG_R6,
    ARM_REG_R7,
    ARM_REG_R8,
    ARM_REG_R9,
    ARM_REG_R10,
    ARM_REG_R11,
    ARM_REG_R12,
    ARM_REG_R13,
    ARM_REG_R14,
    ARM_REG_R15,

    ARM_REG_SP = ARM_REG_R13,
    ARM_REG_LR = ARM_REG_R14,
    ARM_REG_PC = ARM_REG_R15,

    ARM_REG_SPSR,
    ARM_REG_CPSR,

    ARM_REG_D0,
    ARM_REG_D1,
    ARM_REG_D2,
    ARM_REG_D3,
    ARM_REG_D4,
    ARM_REG_D5,
    ARM_REG_D6,
    ARM_REG_D7,

    ARM_REG_S0,
    ARM_REG_S1,
    ARM_REG_S2,
    ARM_REG_S3,
    ARM_REG_S4,
    ARM_REG_S5,
    ARM_REG_S6,
    ARM_REG_S7,
    ARM_REG_S8,
    ARM_REG_S9,
    ARM_REG_S10,
    ARM_REG_S11,
    ARM_REG_S12,
    ARM_REG_S13,
    ARM_REG_S14,
    ARM_REG_S15,

    ARM_REG_ENDING,   // <-- mark the end of the list of registers
} arm_reg;

/// ARM Addressing Modes
typedef enum arm_address_mode {
    ARM_AM_NONE = 0,            ///< No address mode.

    ARM_AM_REG,                 ///< Register direct
    ARM_AM_IMM,                 ///< Immediate value
    ARM_AM_MEM_REG,             ///< Memory - register
    ARM_AM_MEM_IMM,             ///< Memory - immediate offset
    ARM_AM_MEM_REG_PRE,         ///< Memory - register with pre-index
    ARM_AM_MEM_IMM_PRE,         ///< Memory - immediate with pre-index
    ARM_AM_MEM_REG_POST,        ///< Memory - register with post-index
    ARM_AM_MEM_IMM_POST,        ///< Memory - immediate with post-index
    ARM_AM_MEM_REG_OFFSET,      ///< Memory - register with scaled offset
    ARM_AM_MEM_REG_SHIFT,       ///< Memory - register with shifted offset
    ARM_AM_PC_REL,              ///< PC-relative addressing
    ARM_AM_LITERAL_POOL,        ///< Literal pool access
} arm_address_mode;

/// Operand type for instruction's operands
typedef enum arm_op_type {
    ARM_OP_INVALID = 0, ///< = CS_OP_INVALID (Uninitialized).
    ARM_OP_REG,         ///< = CS_OP_REG (Register operand).
    ARM_OP_IMM,         ///< = CS_OP_IMM (Immediate operand).
    ARM_OP_MEM,         ///< = CS_OP_MEM (Memory operand).
    ARM_OP_FP,          ///< Floating-Point operand
    ARM_OP_CIMM,        ///< C-Immediate (coprocessor)
    ARM_OP_PIMM,        ///< P-Immediate (coprocessor)
    ARM_OP_SETEND,      ///< SETEND operand
    ARM_OP_SYSREG,      ///< System register
} arm_op_type;

/// Instruction's operand referring to memory
typedef struct arm_op_mem {
    arm_reg base;       ///< base register
    arm_reg index;      ///< index register (or ARM_REG_INVALID if irrelevant)
    int32_t disp;       ///< displacement/offset value
    uint8_t scale;      ///< scale for index register
    uint8_t shift_type; ///< shift type
    uint8_t shift_amount; ///< shift amount
    uint8_t lshift;     ///< left shift (for register offset)
} arm_op_mem;

/// Instruction operand
typedef struct cs_arm_op {
    union {
        int32_t imm;            ///< immediate value for IMM operand
        double fp;             ///< floating-point value
        arm_reg reg;            ///< register value for REG operand
        arm_op_mem mem;         ///< base/index/scale/disp value for MEM operand
    };

    arm_op_type type;
    arm_address_mode address_mode; ///< ARM addressing mode for this op
    uint8_t shifted;            ///< is shift applied?
    uint8_t shift_type;         ///< shift type
    uint8_t shift_amount;       ///< shift amount
    uint8_t subtracted;         ///< is value subtracted?
    uint8_t vector_index;       ///< vector index for NEON instructions
} cs_arm_op;

/// ARM instruction set
typedef enum arm_insn {
    ARM_INS_INVALID = 0,

    ARM_INS_ADC,
    ARM_INS_ADD,
    ARM_INS_AND,
    ARM_INS_B,
    ARM_INS_BIC,
    ARM_INS_BKPT,
    ARM_INS_BL,
    ARM_INS_BLX,
    ARM_INS_BX,
    ARM_INS_CDP,
    ARM_INS_CLZ,
    ARM_INS_CMN,
    ARM_INS_CMP,
    ARM_INS_EOR,
    ARM_INS_LDC,
    ARM_INS_LDM,
    ARM_INS_LDR,
    ARM_INS_LDRB,
    ARM_INS_LDRD,
    ARM_INS_LDRH,
    ARM_INS_LDRSB,
    ARM_INS_LDRSH,
    ARM_INS_LSL,
    ARM_INS_LSR,
    ARM_INS_MCR,
    ARM_INS_MLA,
    ARM_INS_MOV,
    ARM_INS_MRC,
    ARM_INS_MRS,
    ARM_INS_MSR,
    ARM_INS_MUL,
    ARM_INS_MVN,
    ARM_INS_NOP,
    ARM_INS_ORR,
    ARM_INS_POP,
    ARM_INS_PUSH,
    ARM_INS_ROR,
    ARM_INS_RSB,
    ARM_INS_RSC,
    ARM_INS_SBC,
    ARM_INS_SMLAL,
    ARM_INS_SMULL,
    ARM_INS_STC,
    ARM_INS_STM,
    ARM_INS_STR,
    ARM_INS_STRB,
    ARM_INS_STRD,
    ARM_INS_STRH,
    ARM_INS_SUB,
    ARM_INS_SWI,
    ARM_INS_SWP,
    ARM_INS_TEQ,
    ARM_INS_TST,
    ARM_INS_UMLAL,
    ARM_INS_UMULL,
    ARM_INS_VABS,
    ARM_INS_VADD,
    ARM_INS_VCMP,
    ARM_INS_VCVT,
    ARM_INS_VDIV,
    ARM_INS_VLDR,
    ARM_INS_VMOV,
    ARM_INS_VMUL,
    ARM_INS_VNEG,
    ARM_INS_VPOP,
    ARM_INS_VPUSH,
    ARM_INS_VSTR,
    ARM_INS_VSUB,
    ARM_INS_WFE,
    ARM_INS_WFI,
    ARM_INS_YIELD,

    ARM_INS_ENDING,   // <-- mark the end of the list of instructions
} arm_insn;

/// ARM instruction sets and features
typedef enum arm_insn_group {
    ARM_GRP_INVALID = 0,  ///< CS_GRP_INVALID
    
    // Generic groups
    ARM_GRP_JUMP,         ///< = CS_GRP_JUMP
    ARM_GRP_CALL,         ///< Call instructions
    ARM_GRP_RET,          ///< = CS_GRP_RET
    ARM_GRP_INT,          ///< Interrupt instructions
    ARM_GRP_IRET,         ///< = CS_GRP_IRET
    ARM_GRP_PRIVILEGE,    ///< Privileged instructions
    ARM_GRP_BRANCH_RELATIVE, ///< = CS_GRP_BRANCH_RELATIVE
    
    // Architecture-specific groups
    ARM_GRP_CRYPTO,       ///< Cryptographic instructions
    ARM_GRP_DATABARRIER,  ///< Data barrier instructions
    ARM_GRP_DIVIDE,       ///< Divide instructions
    ARM_GRP_FPARMV8,      ///< ARMv8 FP instructions
    ARM_GRP_MULTPRO,      ///< Multiply prologue
    ARM_GRP_NEON,         ///< NEON instructions
    ARM_GRP_T2EXTRACTPACK,///< Thumb2 extract and pack
    ARM_GRP_THUMB2DSP,    ///< Thumb2 DSP instructions
    ARM_GRP_TRUSTZONE,    ///< TrustZone instructions
    ARM_GRP_V4T,          ///< ARMv4T instructions
    ARM_GRP_V5T,          ///< ARMv5T instructions
    ARM_GRP_V6,           ///< ARMv6 instructions
    ARM_GRP_V6T2,         ///< ARMv6T2 instructions
    ARM_GRP_V7,           ///< ARMv7 instructions
    ARM_GRP_V8,           ///< ARMv8 instructions
    ARM_GRP_VFP2,         ///< VFPv2 instructions
    ARM_GRP_VFP3,         ///< VFPv3 instructions
    ARM_GRP_VFP4,         ///< VFPv4 instructions

    ARM_GRP_ENDING,       // <-- mark the end of the list of groups
} arm_insn_group;

/// The ARM instruction and its operands
typedef struct cs_arm {
    // Number of operands of this instruction or 0 when instruction has no operand.
    cs_arm_op operands[ARM_OPERAND_COUNT]; ///< operands for this instruction.
    uint8_t op_count;     ///< number of operands for the instruction
    uint8_t update_flags; ///< does this instruction update flags?
    uint8_t writeback;    ///< does this instruction have writeback?
    uint8_t cc;           ///< conditional code for this instruction
    uint8_t vector_size;  ///< vector size for NEON instructions
    uint8_t usermode;     ///< does this instruction run in usermode?
} cs_arm;

#ifdef __cplusplus
}
#endif

#endif