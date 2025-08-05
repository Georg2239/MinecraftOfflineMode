#ifndef MY_PPC_H
#define MY_PPC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

// Базовые типы инструкций PPC
typedef enum {
    PPC_OP_INVALID = 0,
    PPC_OP_REG,
    PPC_OP_IMM,
    PPC_OP_MEM,
    PPC_OP_CR,
    PPC_OP_FP
} ppc_op_type;

// Регистры PPC
typedef enum {
    PPC_REG_INVALID = 0,
    PPC_REG_R0,
    PPC_REG_R1,
    // ... другие регистры ...
    PPC_REG_R31,
    PPC_REG_CR0,
    // ... другие CR регистры ...
    PPC_REG_CR7,
    PPC_REG_F0,
    // ... другие FP регистры ...
    PPC_REG_F31,
    PPC_REG_LR,
    PPC_REG_CTR,
    PPC_REG_XER,
    PPC_REG_VRSAVE
} ppc_reg;

// Условные ветвления
typedef enum {
    PPC_PRED_LT = 0,
    PPC_PRED_LE,
    PPC_PRED_EQ,
    PPC_PRED_GE,
    PPC_PRED_GT,
    PPC_PRED_NE,
    PPC_PRED_SO,
    PPC_PRED_NS,
    PPC_PRED_UN,
    PPC_PRED_NU
} ppc_pred;

// Операция для памяти
typedef struct {
    ppc_reg base;
    int32_t disp;
    ppc_reg index;
} ppc_op_mem;

// Операнд инструкции
typedef struct {
    ppc_op_type type;
    union {
        ppc_reg reg;
        int64_t imm;
        ppc_op_mem mem;
    };
} ppc_op;

// Информация о ветвлении
typedef struct {
    uint8_t bo;
    uint8_t bi;
    ppc_pred pred;
    bool absolute;
    bool link;
} ppc_bc;

// Основная структура инструкции
typedef struct {
    ppc_bc bc;          // информация о ветвлении
    bool update_cr0;     // обновляет ли CR0
    uint8_t op_count;    // количество операндов
    ppc_op operands[8];  // операнды
} cs_ppc;

// Группы инструкций
typedef enum {
    PPC_GRP_INVALID = 0,
    PPC_GRP_JUMP,
    PPC_GRP_CALL,
    PPC_GRP_INT,
    PPC_GRP_FP,
    PPC_GRP_ALTIVEC,
    PPC_GRP_VSX,
    PPC_GRP_PRIVILEGE,
    PPC_GRP_BRANCH_RELATIVE,
    PPC_GRP_ENDING
} ppc_insn_group;

// Вспомогательные функции
static inline bool ppc_is_branch(uint32_t opcode) {
    return (opcode & 0xFC000000) == 0x48000000;
}

static inline bool ppc_is_conditional_branch(uint32_t opcode) {
    return (opcode & 0xFC000000) == 0x40000000;
}

#ifdef __cplusplus
}
#endif

#endif // MY_PPC_H