#ifndef CAPSTONE_ZPSE_H
#define CAPSTONE_ZPSE_H

/* Capstone Disassembly Engine */
/* By Your Name <your.email@example.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(_MSC_VER) || !defined(_KERNEL_MODE)
#include <stdint.h>
#endif

#include "cs_operand.h"
#include "platform.h"

#ifdef _MSC_VER
#pragma warning(disable : 4201)
#endif

#define MAX_ZPSE_OPS 4

//> Operand type for instruction's operands
typedef enum zpse_op_type {
    ZPSE_OP_INVALID = CS_OP_INVALID, ///< CS_OP_INVALID (Uninitialized).
    ZPSE_OP_REG = CS_OP_REG,         ///< CS_OP_REG (Register operand).
    ZPSE_OP_IMM = CS_OP_IMM,         ///< CS_OP_IMM (Immediate operand).
    ZPSE_OP_MEM = CS_OP_MEM,         ///< CS_OP_MEM (Memory operand).
} zpse_op_type;

// Instruction operand
typedef struct cs_zpse_op {
    zpse_op_type type; // operand type
    union {
        unsigned int reg; // register value for REG operand
        int32_t imm;      // immediate value for IMM operand
        struct {
            unsigned int base;
            int32_t disp;
        } mem;           // memory value for MEM operand
    };
    enum cs_ac_type access;
} cs_zpse_op;

// Instruction structure
typedef struct cs_zpse {
    // Number of operands of this instruction,
    // or 0 when instruction has no operand.
    uint8_t op_count;
    cs_zpse_op operands[MAX_ZPSE_OPS]; // operands for this instruction.
} cs_zpse;

//> ZPSE registers
typedef enum zpse_reg {
    // generated content <ZPSEGenCSRegEnum.inc> begin
    // clang-format off

    ZPSE_REG_INVALID = 0,
    ZPSE_REG_R0 = 1,
    ZPSE_REG_R1 = 2,
    ZPSE_REG_R2 = 3,
    ZPSE_REG_R3 = 4,
    ZPSE_REG_R4 = 5,
    ZPSE_REG_R5 = 6,
    ZPSE_REG_R6 = 7,
    ZPSE_REG_R7 = 8,
    ZPSE_REG_R8 = 9,
    ZPSE_REG_R9 = 10,
    ZPSE_REG_R10 = 11,
    ZPSE_REG_R11 = 12,
    ZPSE_REG_R12 = 13,
    ZPSE_REG_R13 = 14,
    ZPSE_REG_R14 = 15,
    ZPSE_REG_R15 = 16,
    ZPSE_REG_SP = 17,   // Stack Pointer
    ZPSE_REG_LR = 18,   // Link Register
    ZPSE_REG_PC = 19,   // Program Counter
    ZPSE_REG_PSW = 20,  // Program Status Word
    ZPSE_REG_ENDING,    // 21

    // clang-format on
    // generated content <ZPSEGenCSRegEnum.inc> end
} zpse_reg;

//> ZPSE instruction
typedef enum zpse_insn {
    // generated content <ZPSEGenCSInsnEnum.inc:GET_INSTR_ENUM> begin
    // clang-format off

    ZPSE_INS_INVALID,
    ZPSE_INS_MOV,
    ZPSE_INS_ADD,
    ZPSE_INS_SUB,
    ZPSE_INS_AND,
    ZPSE_INS_OR,
    ZPSE_INS_XOR,
    ZPSE_INS_NOT,
    ZPSE_INS_LSL,
    ZPSE_INS_LSR,
    ZPSE_INS_ASR,
    ZPSE_INS_CMP,
    ZPSE_INS_JMP,
    ZPSE_INS_JEQ,
    ZPSE_INS_JNE,
    ZPSE_INS_JGT,
    ZPSE_INS_JLT,
    ZPSE_INS_JGE,
    ZPSE_INS_JLE,
    ZPSE_INS_CALL,
    ZPSE_INS_RET,
    ZPSE_INS_PUSH,
    ZPSE_INS_POP,
    ZPSE_INS_LDR,
    ZPSE_INS_STR,
    ZPSE_INS_LDB,
    ZPSE_INS_STB,
    ZPSE_INS_NOP,
    ZPSE_INS_HALT,
    ZPSE_INS_IRET,
    ZPSE_INS_CLI,
    ZPSE_INS_STI,
    ZPSE_INS_MUL,
    ZPSE_INS_DIV,
    ZPSE_INS_MOD,
    ZPSE_INS_BSWAP,
    ZPSE_INS_ADC,
    ZPSE_INS_SBC,
    ZPSE_INS_TST,
    ZPSE_INS_TEQ,
    ZPSE_INS_REV,
    ZPSE_INS_SEXT,
    ZPSE_INS_ZEXT,
    ZPSE_INS_BRK,
    ZPSE_INS_WFI,

    // clang-format on
    // generated content <ZPSEGenCSInsnEnum.inc:GET_INSTR_ENUM> end
    ZPSE_INS_ENDING, // <-- mark the end of the list of instructions
} zpse_insn;

//> Group of ZPSE instructions
typedef enum zpse_insn_group {
    ZPSE_GRP_INVALID, ///< = CS_GRP_INVALID
    //> Generic groups
    ZPSE_GRP_CALL, ///< = CS_GRP_CALL
    ZPSE_GRP_JUMP, ///< = CS_GRP_JUMP
    ZPSE_GRP_BRANCH_RELATIVE, ///< = CS_GRP_BRANCH_RELATIVE
    ZPSE_GRP_INT, ///< Interrupt related instructions
    ZPSE_GRP_PRIVILEGE, ///< Privileged instructions
    ZPSE_GRP_ENDING, ///< = mark the end of the list of groups
} zpse_insn_group;

#ifdef __cplusplus
}
#endif

#endif