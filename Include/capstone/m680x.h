#ifndef CAPSTONE_Z80_H
#define CAPSTONE_Z80_H

/* Capstone Disassembly Engine */
/* Z80 Backend by Your Name <your@email.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include "platform.h"

#ifdef _MSC_VER
#pragma warning(disable:4201)
#endif

#define Z80_OPERAND_COUNT 3

/// Z80 registers and special registers
typedef enum z80_reg {
    Z80_REG_INVALID = 0,

    // Main registers
    Z80_REG_A,
    Z80_REG_B,
    Z80_REG_C,
    Z80_REG_D,
    Z80_REG_E,
    Z80_REG_H,
    Z80_REG_L,
    Z80_REG_F,

    // 16-bit register pairs
    Z80_REG_AF,
    Z80_REG_BC,
    Z80_REG_DE,
    Z80_REG_HL,
    Z80_REG_AF2,   // Alternate AF
    Z80_REG_BC2,   // Alternate BC
    Z80_REG_DE2,   // Alternate DE
    Z80_REG_HL2,   // Alternate HL

    // Index registers
    Z80_REG_IX,
    Z80_REG_IY,
    Z80_REG_IXH,
    Z80_REG_IXL,
    Z80_REG_IYH,
    Z80_REG_IYL,

    // Special registers
    Z80_REG_I,
    Z80_REG_R,
    Z80_REG_SP,
    Z80_REG_PC,

    // Condition flags
    Z80_REG_NZ,
    Z80_REG_Z,
    Z80_REG_NC,
    Z80_REG_C,
    Z80_REG_PO,
    Z80_REG_PE,
    Z80_REG_P,
    Z80_REG_M,

    Z80_REG_ENDING,   // <-- mark the end of the list of registers
} z80_reg;

/// Operand type for instruction's operands
typedef enum z80_op_type {
    Z80_OP_INVALID = 0,  ///< = CS_OP_INVALID (Uninitialized).
    Z80_OP_REG,          ///< = Register operand.
    Z80_OP_IMM,          ///< = Immediate operand.
    Z80_OP_MEM,          ///< = Memory operand.
    Z80_OP_DISP,         ///< = Displacement operand.
    Z80_OP_REL,          ///< = Relative address operand.
    Z80_OP_INDIRECT,     ///< = Indirect addressing operand.
    Z80_OP_COND,         ///< = Condition flag operand.
} z80_op_type;

/// Instruction's operand referring to memory
typedef struct z80_op_mem {
    z80_reg base;        ///< base register (or Z80_REG_INVALID if irrelevant)
    int16_t disp;        ///< displacement value
    bool indirect;       ///< true if indirect addressing
} z80_op_mem;

/// Instruction's operand referring to displacement
typedef struct z80_op_disp {
    z80_reg base;        ///< base register (IX or IY)
    int8_t disp;         ///< 8-bit displacement
} z80_op_disp;

/// Instruction operand
typedef struct cs_z80_op {
    z80_op_type type;
    union {
        uint16_t imm;           ///< immediate value for IMM operand
        z80_reg reg;            ///< register value for REG operand
        z80_op_mem mem;         ///< memory operand
        z80_op_disp disp;       ///< displacement operand
        int16_t rel;            ///< relative address
        uint8_t cond;           ///< condition flag
    };
    uint8_t size;               ///< size of this operand (in bytes)
    uint8_t access;             ///< access type (READ, WRITE or READ|WRITE)
} cs_z80_op;

/// Group of Z80 instructions
typedef enum z80_group_type {
    Z80_GRP_INVALID = 0,  ///< = CS_GRP_INVALID
    
    // Generic groups
    Z80_GRP_JUMP,         ///< = CS_GRP_JUMP
    Z80_GRP_CALL,         ///< = CS_GRP_CALL
    Z80_GRP_RET,          ///< = CS_GRP_RET
    Z80_GRP_INT,          ///< = CS_GRP_INT
    Z80_GRP_IRET,         ///< = CS_GRP_IRET
    Z80_GRP_BRANCH_REL,   ///< = CS_GRP_BRANCH_RELATIVE
    
    // Architecture-specific groups
    Z80_GRP_8BIT,         ///< 8-bit operations
    Z80_GRP_16BIT,        ///< 16-bit operations
    Z80_GRP_ALU,          ///< Arithmetic/logic operations
    Z80_GRP_BIT,          ///< Bit operations
    Z80_GRP_INDEX,        ///< Index register operations
    Z80_GRP_BLOCK,        ///< Block transfer/operations
    Z80_GRP_INOUT,        ///< I/O operations

    Z80_GRP_ENDING,       // <-- mark the end of the list of groups
} z80_group_type;

/// The Z80 instruction and its operands
typedef struct cs_z80 {
    uint8_t op_count;     ///< number of operands for the instruction or 0
    cs_z80_op operands[Z80_OPERAND_COUNT]; ///< operands for this instruction
    uint8_t prefix;       ///< prefix byte (0xDD for IX, 0xFD for IY)
    uint8_t opcode;       ///< primary opcode
    uint8_t opcode2;      ///< extended opcode (for ED/CB/DDCB/FDCB prefixes)
} cs_z80;

/// Z80 instruction IDs
typedef enum z80_insn {
    Z80_INS_INVALID = 0,

    // 8-bit load group
    Z80_INS_LD,
    Z80_INS_LDI,
    Z80_INS_LDIR,
    Z80_INS_LDD,
    Z80_INS_LDDR,

    // 16-bit load group
    Z80_INS_PUSH,
    Z80_INS_POP,

    // Exchange group
    Z80_INS_EX,
    Z80_INS_EXX,

    // 8-bit arithmetic/logic group
    Z80_INS_ADD,
    Z80_INS_ADC,
    Z80_INS_SUB,
    Z80_INS_SBC,
    Z80_INS_AND,
    Z80_INS_XOR,
    Z80_INS_OR,
    Z80_INS_CP,
    Z80_INS_INC,
    Z80_INS_DEC,
    Z80_INS_DAA,
    Z80_INS_CPL,
    Z80_INS_NEG,
    Z80_INS_CCF,
    Z80_INS_SCF,

    // 16-bit arithmetic group
    Z80_INS_ADD16,
    Z80_INS_ADC16,
    Z80_INS_SBC16,
    Z80_INS_INC16,
    Z80_INS_DEC16,

    // Rotate and shift group
    Z80_INS_RLCA,
    Z80_INS_RLA,
    Z80_INS_RRCA,
    Z80_INS_RRA,
    Z80_INS_RLC,
    Z80_INS_RL,
    Z80_INS_RRC,
    Z80_INS_RR,
    Z80_INS_SLA,
    Z80_INS_SRA,
    Z80_INS_SRL,
    Z80_INS_RLD,
    Z80_INS_RRD,

    // Bit manipulation group
    Z80_INS_BIT,
    Z80_INS_SET,
    Z80_INS_RES,

    // Jump group
    Z80_INS_JP,
    Z80_INS_JR,
    Z80_INS_DJNZ,

    // Call and return group
    Z80_INS_CALL,
    Z80_INS_RET,
    Z80_INS_RETI,
    Z80_INS_RETN,
    Z80_INS_RST,

    // Input/output group
    Z80_INS_IN,
    Z80_INS_INI,
    Z80_INS_INIR,
    Z80_INS_IND,
    Z80_INS_INDR,
    Z80_INS_OUT,
    Z80_INS_OUTI,
    Z80_INS_OTIR,
    Z80_INS_OUTD,
    Z80_INS_OTDR,

    // CPU control group
    Z80_INS_NOP,
    Z80_INS_HALT,
    Z80_INS_DI,
    Z80_INS_EI,
    Z80_INS_IM,

    // Undocumented/illegal instructions
    Z80_INS_SLL,  // Shift Left Logical (undocumented)

    Z80_INS_ENDING,   // <-- mark the end of the list of instructions
} z80_insn;

#ifdef __cplusplus
}
#endif

#endif