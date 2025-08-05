/* Custom Disassembly Engine */
/* Operand Types Definition */
/* By Your Name <your.email@example.com>, 2023 */

#ifndef DISASM_OPERAND_H
#define DISASM_OPERAND_H

/// Common instruction operand types - consistent across all architectures
typedef enum de_op_type {
    DE_OP_INVALID = 0,   ///< Invalid/uninitialized operand
    DE_OP_REG = 1,       ///< Register operand
    DE_OP_IMM = 2,       ///< Immediate operand
    DE_OP_FP = 3,        ///< Floating-point operand
    DE_OP_PRED = 4,      ///< Predicate operand (for conditional execution)
    DE_OP_LABEL = 5,     ///< Code label (for branches/calls)
    DE_OP_SPECIAL = 0x10,///< Architecture-specific operand types start here
    
    // Memory operand flags (can be combined with other types)
    DE_OP_MEM = 0x80,    ///< Base memory operand flag
    DE_OP_MEM_REG = DE_OP_MEM | DE_OP_REG,  ///< Memory reference with register
    DE_OP_MEM_IMM = DE_OP_MEM | DE_OP_IMM,  ///< Memory reference with immediate
    DE_OP_MEM_LABEL = DE_OP_MEM | DE_OP_LABEL, ///< Memory reference with label
    
    // Extended operand types for specific architectures
    DE_OP_VEC = 0x40,    ///< Vector operand flag
    DE_OP_VEC_REG = DE_OP_VEC | DE_OP_REG,  ///< Vector register
    DE_OP_VEC_MEM = DE_OP_VEC | DE_OP_MEM,  ///< Vector memory operand
} de_op_type;

/// Instruction operand access types
typedef enum de_ac_type {
    DE_AC_INVALID = 0,     ///< Invalid access type
    DE_AC_READ = 1 << 0,   ///< Operand is read
    DE_AC_WRITE = 1 << 1,  ///< Operand is written
    DE_AC_READ_WRITE = DE_AC_READ | DE_AC_WRITE, ///< Operand is read and written
    
    // Special access types
    DE_AC_COND_READ = 1 << 2,  ///< Conditional read (only if condition is met)
    DE_AC_COND_WRITE = 1 << 3, ///< Conditional write
    DE_AC_IMPLICIT = 1 << 4,   ///< Implicit access (not visible in instruction)
} de_ac_type;

/// Operand size information
typedef enum de_op_size {
    DE_SIZE_INVALID = 0,  ///< Invalid/unknown size
    DE_SIZE_8,            ///< 8-bit operand
    DE_SIZE_16,           ///< 16-bit operand
    DE_SIZE_32,           ///< 32-bit operand
    DE_SIZE_64,           ///< 64-bit operand
    DE_SIZE_128,          ///< 128-bit operand
    DE_SIZE_256,          ///< 256-bit operand
    DE_SIZE_512,          ///< 512-bit operand
    DE_SIZE_VAR,          ///< Variable size operand
} de_op_size;

#endif // DISASM_OPERAND_H