#ifndef CCM_BACKEND_VIEWS_H
#define CCM_BACKEND_VIEWS_H
#include "compiler_abi.h"
/* An expression begins with its type header. Its operand words can contain
 * register IDs, constants, or pointers. */
_Static_assert(sizeof(SdsTypeHeader) == 8, "backend type header size");
_Static_assert(sizeof(SdsExpression) == 48, "backend expression size");
_Static_assert(__builtin_offsetof(SdsExpression, type_header) == 0,
               "an expression begins with its type header");

#define BACKEND_EXPRESSION(header) ((SdsExpression *)(header))
#define BACKEND_NODE_OPCODE(header) (BACKEND_EXPRESSION(header)->opcode)
#define BACKEND_NODE_OPCODE_SIGNED(header) ((signed char)BACKEND_NODE_OPCODE(header))
#define BACKEND_NODE_FLAGS(header) (BACKEND_EXPRESSION(header)->flags)
#define BACKEND_LEFT_WORD(header) (BACKEND_EXPRESSION(header)->value_or_left)
#define BACKEND_RIGHT_WORD(header) (BACKEND_EXPRESSION(header)->high_word_or_right)
#define BACKEND_THIRD_WORD(header) (BACKEND_EXPRESSION(header)->flags_or_third)
#define BACKEND_OPCODE_U(address) (((const SdsExpression *)(address))->opcode)
#define BACKEND_OPCODE_S(address) ((signed char)BACKEND_OPCODE_U(address))
typedef struct {
    int byte_count;
    int region_begin;
    int region_end;
} SavedStackAdjustment;
#endif
