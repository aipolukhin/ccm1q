#ifndef CCM_MATCHER_VIEWS_H
#define CCM_MATCHER_VIEWS_H
#include "ccm_backend_views.h"
/* Operand matching saves this copy of the pending result. The expansion
 * storage and type header are only initialized when a rule supplies them. */
typedef struct BackendMatchState {
    ccm1q_u32 operand_text_address;
    ccm1q_u32 expansion_storage;
    ccm1q_u32 operand_register_mask;
    ccm1q_type_header_view operand_type;
    ccm1q_u32 matched_node_address;
    ccm1q_u32 matched_rule_address;
    ccm1q_u32 packed_score;
} BackendMatchState;
_Static_assert(sizeof(BackendMatchState) == 32, "backend match state size");
_Static_assert(__builtin_offsetof(BackendMatchState, matched_node_address) == 20
               && __builtin_offsetof(BackendMatchState, matched_rule_address) == 24
               && __builtin_offsetof(BackendMatchState, packed_score) == 28,
               "backend match result layout");
#endif
