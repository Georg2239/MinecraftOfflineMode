#ifndef CAPSTONE_6502_H
#define CAPSTONE_6502_H

/* Capstone Disassembly Engine */
/* 6502 Backend by Your Name <your@email.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include "platform.h"

/// 6502 registers and special registers
typedef enum cs6502_reg {
    CS6502_REG_INVALID = 0,
    CS6502_REG_ACC,    ///< Accumulator
    CS6502_REG_X,      ///< X index register
    CS6502_REG_Y,      ///< Y index register
    CS6502_REG_P,      ///< Processor status register
    CS6502_REG_SP,     ///< Stack pointer
    CS6502_REG_ENDING, ///< Mark the end of registers
} cs6502_reg;

/// 6502 Addressing Modes
typedef enum cs6502_address_mode {
    CS6502_AM_NONE = 0,   ///< No addressing mode
    CS6502_AM_IMP,        ///< Implied (no operand)
    CS6502_AM_ACC,        ///< Accumulator
    CS6502_AM_IMM,        ///< Immediate (8-bit)
    CS6502_AM_ZP,         ///< Zero page
    CS6502_AM_ZP_X,       ///< Zero page,X
    CS6502_AM_ZP_Y,       ///< Zero page,Y
    CS6502_AM_REL,        ///< Relative (for branches)
    CS6502_AM_ABS,        ///< Absolute
    CS6502_AM_ABS_X,      ///< Absolute,X
    CS6502_AM_ABS_Y,      ///< Absolute,Y
    CS6502_AM_IND,        ///< Indirect
    CS6502_AM_IND_X,      ///< (Indirect,X)
    CS6502_AM_IND_Y,      ///< (Indirect),Y
    CS6502_AM_IND_ABS,    ///< Indirect absolute (JMP only)
} cs6502_address_mode;

/// 6502 Instruction Set
typedef enum cs6502_insn {
    CS6502_INS_INVALID = 0,
    CS6502_INS_ADC,      ///< Add with Carry
    CS6502_INS_AND,      ///< Logical AND
    CS6502_INS_ASL,      ///< Arithmetic Shift Left
    CS6502_INS_BCC,      ///< Branch if Carry Clear
    CS6502_INS_BCS,      ///< Branch if Carry Set
    CS6502_INS_BEQ,      ///< Branch if Equal
    CS6502_INS_BIT,      ///< Bit Test
    CS6502_INS_BMI,      ///< Branch if Minus
    CS6502_INS_BNE,      ///< Branch if Not Equal
    CS6502_INS_BPL,      ///< Branch if Positive
    CS6502_INS_BRK,      ///< Break
    CS6502_INS_BVC,      ///< Branch if Overflow Clear
    CS6502_INS_BVS,      ///< Branch if Overflow Set
    CS6502_INS_CLC,      ///< Clear Carry
    CS6502_INS_CLD,      ///< Clear Decimal
    CS6502_INS_CLI,      ///< Clear Interrupt
    CS6502_INS_CLV,      ///< Clear Overflow
    CS6502_INS_CMP,      ///< Compare
    CS6502_INS_CPX,      ///< Compare X
    CS6502_INS_CPY,      ///< Compare Y
    CS6502_INS_DEC,      ///< Decrement
    CS6502_INS_DEX,      ///< Decrement X
    CS6502_INS_DEY,      ///< Decrement Y
    CS6502_INS_EOR,      ///< Exclusive OR
    CS6502_INS_INC,      ///< Increment
    CS6502_INS_INX,      ///< Increment X
    CS6502_INS_INY,      ///< Increment Y
    CS6502_INS_JMP,      ///< Jump
    CS6502_INS_JSR,      ///< Jump to Subroutine
    CS6502_INS_LDA,      ///< Load Accumulator
    CS6502_INS_LDX,      ///< Load X
    CS6502_INS_LDY,      ///< Load Y
    CS6502_INS_LSR,      ///< Logical Shift Right
    CS6502_INS_NOP,      ///< No Operation
    CS6502_INS_ORA,      ///< Logical OR
    CS6502_INS_PHA,      ///< Push Accumulator
    CS6502_INS_PHP,      ///< Push Processor Status
    CS6502_INS_PLA,      ///< Pull Accumulator
    CS6502_INS_PLP,      ///< Pull Processor Status
    CS6502_INS_ROL,      ///< Rotate Left
    CS6502_INS_ROR,      ///< Rotate Right
    CS6502_INS_RTI,      ///< Return from Interrupt
    CS6502_INS_RTS,      ///< Return from Subroutine
    CS6502_INS_SBC,      ///< Subtract with Carry
    CS6502_INS_SEC,      ///< Set Carry
    CS6502_INS_SED,      ///< Set Decimal
    CS6502_INS_SEI,      ///< Set Interrupt
    CS6502_INS_STA,      ///< Store Accumulator
    CS6502_INS_STX,      ///< Store X
    CS6502_INS_STY,      ///< Store Y
    CS6502_INS_TAX,      ///< Transfer A to X
    CS6502_INS_TAY,      ///< Transfer A to Y
    CS6502_INS_TSX,      ///< Transfer SP to X
    CS6502_INS_TXA,      ///< Transfer X to A
    CS6502_INS_TXS,      ///< Transfer X to SP
    CS6502_INS_TYA,      ///< Transfer Y to A
    CS6502_INS_ENDING,   ///< End of instructions
} cs6502_insn;

/// Operand type for instruction's operands
typedef enum cs6502_op_type {
    CS6502_OP_INVALID = 0, ///< Invalid operand
    CS6502_OP_REG,         ///< Register operand
    CS6502_OP_IMM,         ///< Immediate operand
    CS6502_OP_MEM,         ///< Memory operand
} cs6502_op_type;

/// Instruction operand
typedef struct cs6502_op {
    cs6502_op_type type;   ///< Operand type
    union {
        cs6502_reg reg;    ///< Register value
        uint16_t imm;      ///< Immediate value
        uint16_t mem;      ///< Memory address
    };
} cs6502_op;

/// 6502 instruction groups
typedef enum cs6502_group {
    CS6502_GRP_INVALID = 0, ///< Invalid group
    CS6502_GRP_JUMP,        ///< Jump instructions
    CS6502_GRP_CALL,        ///< Call instructions
    CS6502_GRP_RET,         ///< Return instructions
    CS6502_GRP_INT,         ///< Interrupt instructions
    CS6502_GRP_IRET,        ///< Interrupt return
    CS6502_GRP_BRANCH_REL,  ///< Relative branches
    CS6502_GRP_ENDING,      ///< End of groups
} cs6502_group;

/// The 6502 instruction structure
typedef struct cs6502 {
    cs6502_address_mode am; ///< Addressing mode
    bool modifies_flags;    ///< Does this instruction modify flags?
    
    uint8_t op_count;       ///< Number of operands (0-2)
    cs6502_op operands[2];  ///< Operands
    
    uint8_t cycles;         ///< Base clock cycles
    uint8_t page_cycles;    ///< Additional cycles on page crossing
    uint8_t branch_cycles;  ///< Additional cycles for taken branches
} cs6502;

#ifdef __cplusplus
}
#endif

#endif // CAPSTONE_6502_H