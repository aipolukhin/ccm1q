#ifndef CCM_BACKEND_VIEWS_H
#define CCM_BACKEND_VIEWS_H
#include "compiler_abi.h"
/* An expression begins with its type header. Its operand words can contain
 * register IDs, constants, or pointers. */
typedef char backend_header8[(sizeof(SdsTypeHeader)==8)?1:-1];
typedef char backend_node48[(sizeof(ccm1q_expression_view)==48)?1:-1];
typedef char backend_opcode10[(__builtin_offsetof(ccm1q_expression_view,opcode)==10)?1:-1];
typedef char backend_flags8[(__builtin_offsetof(ccm1q_expression_view,flags)==8)?1:-1];
/* These accessors take a pointer to the expression's type header. */
#define BACKEND_NODE_OPCODE(header) CCM1Q_LOW_U8((header)[1].derivation_index)
#define BACKEND_NODE_OPCODE_SIGNED(header) CCM1Q_LOW_CHAR((header)[1].derivation_index)
#define BACKEND_NODE_FLAGS(header) (*(ccm_host_u16 *)&(header)[1].kind_qualifiers)
#define BACKEND_LEFT_CARRIER(header) ((header)[3].derivation_table)
#define BACKEND_LEFT_WORD(header) (*(ccm_host_u32 *)&(header)[3].derivation_table)
#define BACKEND_RIGHT_WORD(header) (*(ccm_host_u32 *)&(header)[4].kind_qualifiers)
#define BACKEND_RIGHT_TYPE_VIEW(header) (*(SdsTypeHeader **)&(header)[4].kind_qualifiers)
#define BACKEND_THIRD_CARRIER(header) ((header)[4].derivation_table)
/* Use the signed accessor for tests against negative opcode values. */
#define BACKEND_OPCODE_U(address) (((ccm1q_expression_view *)(address))->opcode)
#define BACKEND_OPCODE_S(address) ((signed char)BACKEND_OPCODE_U(address))
typedef struct {
    int byte_count;
    int region_begin;
    int region_end;
} SavedStackAdjustment;
#endif
