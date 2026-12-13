#ifndef CCM_MATCHER_VIEWS_H
#define CCM_MATCHER_VIEWS_H
#include "ccm_backend_views.h"
/* Operand matching saves this copy of the pending result. The expansion
 * storage and type header are only initialized when a rule supplies them. */
typedef struct backend_match_state32 {
    ccm1q_u32 operand_text_address;
    ccm1q_u32 expansion_storage;
    ccm1q_u32 operand_register_mask;
    ccm1q_type_header_view operand_type;
    ccm1q_u32 matched_node_address;
    ccm1q_u32 matched_rule_address;
    ccm1q_u32 packed_score;
} backend_match_state32;
typedef union backend_node_snapshot48 {
    ccm1q_expression_view physical_node;
    SdsTypeHeader headers[6];
} backend_node_snapshot48;
typedef char backend_match_state_size[(sizeof(backend_match_state32)==32)?1:-1];
typedef char backend_match_node_offset[(__builtin_offsetof(backend_match_state32,matched_node_address)==20)?1:-1];
typedef char backend_match_rule_offset[(__builtin_offsetof(backend_match_state32,matched_rule_address)==24)?1:-1];
typedef char backend_match_score_offset[(__builtin_offsetof(backend_match_state32,packed_score)==28)?1:-1];
typedef char backend_snapshot_node_size[(sizeof(backend_node_snapshot48)==48)?1:-1];
#endif
