#ifndef DISASM_ENGINE_H
#define DISASM_ENGINE_H

/* Custom Disassembly Engine */
/* By Your Name <your.email@example.com>, 2023 */

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "de_operand.h"
#include "de_platform.h"

// API decoration for different compilers
#ifdef _MSC_VER
#pragma warning(disable:4201)
#pragma warning(disable:4100)
#define DE_API __cdecl
#ifdef DE_SHARED
#define DE_EXPORT __declspec(dllexport)
#else
#define DE_EXPORT
#endif
#else
#define DE_API
#if (defined(__GNUC__) || defined(__IBMC__)) && !defined(DE_STATIC)
#define DE_EXPORT __attribute__((visibility("default")))
#else
#define DE_EXPORT
#endif
#endif

// Deprecation marker
#if (defined(__GNUC__) || defined(__IBMC__))
#define DE_DEPRECATED __attribute__((deprecated))
#elif defined(_MSC_VER)
#define DE_DEPRECATED __declspec(deprecated)
#else
#define DE_DEPRECATED
#endif

// Engine API version
#define DE_API_MAJOR 1
#define DE_API_MINOR 0

// Package version
#define DE_VERSION_MAJOR DE_API_MAJOR
#define DE_VERSION_MINOR DE_API_MINOR
#define DE_VERSION_PATCH 0

// Macro to create combined version
#define DE_MAKE_VERSION(major, minor) ((major << 8) + minor)

// Maximum size of instruction mnemonic
#define DE_MNEMONIC_SIZE 32

// Handle for all API calls
typedef size_t deh;

/// Supported architectures
typedef enum de_arch {
    DE_ARCH_X86 = 0,       ///< x86 architecture (32/64-bit)
    DE_ARCH_ARM,           ///< ARM architecture (including Thumb)
    DE_ARCH_AARCH64,       ///< ARM64 architecture
    DE_ARCH_MIPS,          ///< MIPS architecture
    DE_ARCH_PPC,           ///< PowerPC architecture
    DE_ARCH_RISCV,         ///< RISC-V architecture
    DE_ARCH_CUSTOM,        ///< Custom architecture backend
    DE_ARCH_MAX,
    DE_ARCH_ALL = 0xFFFF,  ///< All architectures - for feature checks
} de_arch;

/// Support queries
#define DE_SUPPORT_DIET (DE_ARCH_ALL + 1)  ///< Check for diet mode
#define DE_SUPPORT_SAFE (DE_ARCH_ALL + 2)  ///< Check for safety features

/// Architecture modes
typedef enum de_mode {
    DE_MODE_LITTLE_ENDIAN = 0,  ///< Little-endian mode (default)
    DE_MODE_16 = 1 << 1,        ///< 16-bit mode
    DE_MODE_32 = 1 << 2,        ///< 32-bit mode
    DE_MODE_64 = 1 << 3,        ///< 64-bit mode
    DE_MODE_THUMB = 1 << 4,     ///< ARM Thumb mode
    DE_MODE_BIG_ENDIAN = 1U << 31, ///< Big-endian mode
} de_mode;

/// Memory management callbacks
typedef void* (DE_API *de_malloc_t)(size_t size);
typedef void* (DE_API *de_calloc_t)(size_t nmemb, size_t size);
typedef void* (DE_API *de_realloc_t)(void *ptr, size_t size);
typedef void (DE_API *de_free_t)(void *ptr);
typedef int (DE_API *de_vsnprintf_t)(char *str, size_t size, const char *format, va_list ap);

/// Custom memory management options
typedef struct de_opt_mem {
    de_malloc_t malloc;
    de_calloc_t calloc;
    de_realloc_t realloc;
    de_free_t free;
    de_vsnprintf_t vsnprintf;
} de_opt_mem;

/// Instruction mnemonic customization
typedef struct de_opt_mnem {
    unsigned int id;         ///< Instruction ID to customize
    const char *mnemonic;    ///< Custom mnemonic string
} de_opt_mnem;

/// Runtime options
typedef enum de_opt_type {
    DE_OPT_INVALID = 0,      ///< Invalid option
    DE_OPT_SYNTAX,           ///< Output syntax style
    DE_OPT_DETAIL,           ///< Detailed instruction info
    DE_OPT_MODE,             ///< Architecture mode
    DE_OPT_MEM,              ///< Custom memory management
    DE_OPT_SKIPDATA,         ///< Skip data mode
    DE_OPT_SAFETY,           ///< Enable safety checks
    DE_OPT_MNEMONIC,         ///< Customize mnemonics
} de_opt_type;

/// Option values
typedef enum de_opt_value {
    DE_OPT_OFF = 0,          ///< Turn option off
    DE_OPT_ON = 1 << 0,      ///< Turn option on
    DE_OPT_SYNTAX_INTEL = 1 << 1,  ///< Intel syntax
    DE_OPT_SYNTAX_ATT = 1 << 2,    ///< AT&T syntax
    DE_OPT_SYNTAX_DEFAULT = 1 << 3,///< Default syntax
} de_opt_value;

/// Instruction groups
typedef enum de_group_type {
    DE_GRP_INVALID = 0,      ///< Invalid group
    DE_GRP_JUMP,             ///< Jump instructions
    DE_GRP_CALL,             ///< Call instructions
    DE_GRP_RET,              ///< Return instructions
    DE_GRP_INT,              ///< Interrupt instructions
    DE_GRP_PRIVILEGE,        ///< Privileged instructions
    DE_GRP_BRANCH_RELATIVE,  ///< Relative branch instructions
} de_group_type;

/// Skip data callback
typedef size_t (DE_API *de_skipdata_cb_t)(const uint8_t *code, size_t code_size, size_t offset, void *user_data);

/// Skip data options
typedef struct de_opt_skipdata {
    const char *mnemonic;    ///< Mnemonic for skipped data
    de_skipdata_cb_t callback; ///< Callback function
    void *user_data;         ///< User data for callback
} de_opt_skipdata;

/// Instruction detail information
typedef struct de_detail {
    uint16_t regs_read[20];      ///< Implicitly read registers
    uint8_t regs_read_count;     ///< Count of read registers
    
    uint16_t regs_write[20];     ///< Implicitly written registers
    uint8_t regs_write_count;    ///< Count of written registers
    
    uint8_t groups[8];           ///< Instruction groups
    uint8_t groups_count;        ///< Count of groups
    
    bool writeback;              ///< Has writeback operands
    
    /// Architecture-specific details
    union {
        de_x86 x86;             ///< x86 details
        de_arm arm;             ///< ARM details
        de_aarch64 aarch64;     ///< ARM64 details
        de_mips mips;           ///< MIPS details
        de_ppc ppc;             ///< PowerPC details
        de_riscv riscv;         ///< RISC-V details
        de_custom custom;       ///< Custom arch details
    };
} de_detail;

/// Disassembled instruction
typedef struct de_insn {
    unsigned int id;             ///< Instruction ID
    uint64_t address;            ///< Instruction address
    uint16_t size;               ///< Instruction size
    uint8_t bytes[16];           ///< Instruction bytes
    char mnemonic[DE_MNEMONIC_SIZE]; ///< Mnemonic string
    char op_str[160];            ///< Operands string
    de_detail *detail;           ///< Detailed info (when enabled)
} de_insn;

/// Error codes
typedef enum de_err {
    DE_ERR_OK = 0,              ///< No error
    DE_ERR_MEM,                 ///< Memory error
    DE_ERR_ARCH,                ///< Unsupported arch
    DE_ERR_HANDLE,              ///< Invalid handle
    DE_ERR_MODE,                ///< Invalid mode
    DE_ERR_OPTION,              ///< Invalid option
    DE_ERR_DETAIL,              ///< Detail not available
    DE_ERR_MEMSETUP,            ///< Memory setup error
    DE_ERR_VERSION,             ///< Version mismatch
} de_err;

// Include architecture-specific headers
#include "de_x86.h"
#include "de_arm.h"
#include "de_aarch64.h"
#include "de_mips.h"
#include "de_ppc.h"
#include "de_riscv.h"
#include "de_custom.h"

// API Functions

/// Get engine version
DE_EXPORT
unsigned int DE_API de_version(int *major, int *minor);

/// Check feature support
DE_EXPORT
bool DE_API de_support(int query);

/// Initialize engine handle
DE_EXPORT
de_err DE_API de_open(de_arch arch, de_mode mode, deh *handle);

/// Close engine handle
DE_EXPORT
de_err DE_API de_close(deh *handle);

/// Set engine option
DE_EXPORT
de_err DE_API de_option(deh handle, de_opt_type type, size_t value);

/// Get last error
DE_EXPORT
de_err DE_API de_errno(deh handle);

/// Get error string
DE_EXPORT
const char * DE_API de_strerror(de_err code);

/// Disassemble code
DE_EXPORT
size_t DE_API de_disasm(deh handle,
        const uint8_t *code, size_t code_size,
        uint64_t address,
        size_t count,
        de_insn **insn);

/// Free disassembly results
DE_EXPORT
void DE_API de_free(de_insn *insn, size_t count);

/// Allocate single instruction
DE_EXPORT
de_insn * DE_API de_malloc(deh handle);

/// Iterative disassembly
DE_EXPORT
bool DE_API de_disasm_iter(deh handle,
    const uint8_t **code, size_t *size,
    uint64_t *address, de_insn *insn);

/// Get register name
DE_EXPORT
const char * DE_API de_reg_name(deh handle, unsigned int reg_id);

/// Get instruction name
DE_EXPORT
const char * DE_API de_insn_name(deh handle, unsigned int insn_id);

/// Get group name
DE_EXPORT
const char * DE_API de_group_name(deh handle, unsigned int group_id);

/// Check instruction group
DE_EXPORT
bool DE_API de_insn_group(deh handle, const de_insn *insn, unsigned int group_id);

/// Check register read
DE_EXPORT
bool DE_API de_reg_read(deh handle, const de_insn *insn, unsigned int reg_id);

/// Check register write
DE_EXPORT
bool DE_API de_reg_write(deh handle, const de_insn *insn, unsigned int reg_id);

/// Count operands of type
DE_EXPORT
int DE_API de_op_count(deh handle, const de_insn *insn, unsigned int op_type);

/// Get operand index
DE_EXPORT
int DE_API de_op_index(deh handle, const de_insn *insn, unsigned int op_type,
        unsigned int position);

/// Get register access info
DE_EXPORT
de_err DE_API de_regs_access(deh handle, const de_insn *insn,
        uint16_t *regs_read, uint8_t *regs_read_count,
        uint16_t *regs_write, uint8_t *regs_write_count);

#ifdef __cplusplus
}
#endif

#endif // DISASM_ENGINE_H