#ifndef BLOCKCHAIN_VM_H
#define BLOCKCHAIN_VM_H

/* Blockchain Virtual Machine Disassembly Engine */
/* By Your Name <your.email@example.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include "platform.h"

#ifdef _MSC_VER
#pragma warning(disable:4201)
#endif

/// Extended instruction structure with gas and stack info
typedef struct bcvm_insn_detail {
    uint8_t stack_pop;     ///< Number of items popped from stack
    uint8_t stack_push;    ///< Number of items pushed to stack
    uint32_t gas_cost;     ///< Gas cost of the instruction
    uint8_t mem_read;      ///< Memory read operations count
    uint8_t mem_write;     ///< Memory write operations count
    uint8_t storage_access;///< Storage access operations count
} bcvm_insn_detail;

/// Blockchain VM instructions
typedef enum bcvm_insn {
    BCVM_INS_STOP = 0,
    BCVM_INS_ADD = 1,
    BCVM_INS_MUL = 2,
    BCVM_INS_SUB = 3,
    BCVM_INS_DIV = 4,
    BCVM_INS_SDIV = 5,
    BCVM_INS_MOD = 6,
    BCVM_INS_SMOD = 7,
    BCVM_INS_ADDMOD = 8,
    BCVM_INS_MULMOD = 9,
    BCVM_INS_EXP = 10,
    BCVM_INS_SIGNEXTEND = 11,
    
    // Comparison operations
    BCVM_INS_LT = 16,
    BCVM_INS_GT = 17,
    BCVM_INS_SLT = 18,
    BCVM_INS_SGT = 19,
    BCVM_INS_EQ = 20,
    BCVM_INS_ISZERO = 21,
    
    // Bitwise operations
    BCVM_INS_AND = 22,
    BCVM_INS_OR = 23,
    BCVM_INS_XOR = 24,
    BCVM_INS_NOT = 25,
    BCVM_INS_BYTE = 26,
    BCVM_INS_SHL = 27,
    BCVM_INS_SHR = 28,
    BCVM_INS_SAR = 29,
    
    // Cryptographic operations
    BCVM_INS_SHA3 = 32,
    BCVM_INS_KECCAK = 33,
    BCVM_INS_RIPEMD160 = 34,
    
    // Context operations
    BCVM_INS_ADDRESS = 48,
    BCVM_INS_BALANCE = 49,
    BCVM_INS_ORIGIN = 50,
    BCVM_INS_CALLER = 51,
    BCVM_INS_CALLVALUE = 52,
    BCVM_INS_CALLDATALOAD = 53,
    BCVM_INS_CALLDATASIZE = 54,
    BCVM_INS_CALLDATACOPY = 55,
    
    // Code operations
    BCVM_INS_CODESIZE = 56,
    BCVM_INS_CODECOPY = 57,
    BCVM_INS_GASPRICE = 58,
    BCVM_INS_EXTCODESIZE = 59,
    BCVM_INS_EXTCODECOPY = 60,
    
    // Return data operations
    BCVM_INS_RETURNDATASIZE = 61,
    BCVM_INS_RETURNDATACOPY = 62,
    
    // Block operations
    BCVM_INS_BLOCKHASH = 64,
    BCVM_INS_COINBASE = 65,
    BCVM_INS_TIMESTAMP = 66,
    BCVM_INS_NUMBER = 67,
    BCVM_INS_DIFFICULTY = 68,
    BCVM_INS_GASLIMIT = 69,
    
    // Stack operations
    BCVM_INS_POP = 80,
    BCVM_INS_MLOAD = 81,
    BCVM_INS_MSTORE = 82,
    BCVM_INS_MSTORE8 = 83,
    BCVM_INS_SLOAD = 84,
    BCVM_INS_SSTORE = 85,
    
    // Control flow
    BCVM_INS_JUMP = 86,
    BCVM_INS_JUMPI = 87,
    BCVM_INS_PC = 88,
    BCVM_INS_MSIZE = 89,
    BCVM_INS_GAS = 90,
    BCVM_INS_JUMPDEST = 91,
    
    // Push operations (1-32 bytes)
    BCVM_INS_PUSH1 = 96,
    BCVM_INS_PUSH2 = 97,
    // ... intermediate push instructions ...
    BCVM_INS_PUSH32 = 127,
    
    // Duplicate operations
    BCVM_INS_DUP1 = 128,
    BCVM_INS_DUP2 = 129,
    // ... intermediate dup instructions ...
    BCVM_INS_DUP16 = 143,
    
    // Swap operations
    BCVM_INS_SWAP1 = 144,
    BCVM_INS_SWAP2 = 145,
    // ... intermediate swap instructions ...
    BCVM_INS_SWAP16 = 159,
    
    // Logging operations
    BCVM_INS_LOG0 = 160,
    BCVM_INS_LOG1 = 161,
    BCVM_INS_LOG2 = 162,
    BCVM_INS_LOG3 = 163,
    BCVM_INS_LOG4 = 164,
    
    // System operations
    BCVM_INS_CREATE = 240,
    BCVM_INS_CALL = 241,
    BCVM_INS_CALLCODE = 242,
    BCVM_INS_RETURN = 243,
    BCVM_INS_DELEGATECALL = 244,
    BCVM_INS_STATICCALL = 250,
    BCVM_INS_REVERT = 253,
    BCVM_INS_SELFDESTRUCT = 255,
    
    // Extended operations
    BCVM_INS_CHAINID = 0x100,
    BCVM_INS_SELFBALANCE = 0x101,
    BCVM_INS_BASEFEE = 0x102,
    
    BCVM_INS_INVALID = 0xFFFF,
    BCVM_INS_ENDING   // Marks the end of instruction list
} bcvm_insn;

/// Instruction groups
typedef enum bcvm_insn_group {
    BCVM_GRP_INVALID = 0,  ///< Invalid group
    
    // Basic groups
    BCVM_GRP_ARITHMETIC,   ///< Arithmetic operations
    BCVM_GRP_COMPARISON,   ///< Comparison operations
    BCVM_GRP_BITWISE,      ///< Bitwise operations
    BCVM_GRP_CRYPTO,       ///< Cryptographic operations
    BCVM_GRP_CONTROL_FLOW, ///< Control flow operations
    BCVM_GRP_STACK,        ///< Stack operations
    BCVM_GRP_MEMORY,       ///< Memory operations
    BCVM_GRP_STORAGE,      ///< Storage operations
    BCVM_GRP_SYSTEM,       ///< System operations
    BCVM_GRP_LOGGING,      ///< Logging operations
    
    // Extended groups
    BCVM_GRP_CONSTANT,     ///< Constant loading operations
    BCVM_GRP_DUP,          ///< Duplication operations
    BCVM_GRP_SWAP,         ///< Swap operations
    BCVM_GRP_PUSH,         ///< Push operations
    BCVM_GRP_CREATION,     ///< Contract creation operations
    BCVM_GRP_CALL,         ///< Call operations
    
    BCVM_GRP_ENDING        ///< Marks the end of group list
} bcvm_insn_group;

#ifdef __cplusplus
}
#endif

#endif // BLOCKCHAIN_VM_H