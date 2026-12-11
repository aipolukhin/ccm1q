#ifndef CCM_MATCHER_VIEWS_H
#define CCM_MATCHER_VIEWS_H
#include "ccm_backend_views.h"
/* Eight-word matcher snapshot. Fields remain bit carriers because the global
 * block and helpers transport pointers and packed scores through DWORD cells.
 * Word04 and some captured-header bytes are not initialized on every path. */
typedef struct backend_match_state32 {
    ccm1q_u32 text_bits_00;
    ccm1q_u32 unknown_04;
    ccm1q_u32 operand_mask_08;
    ccm1q_u32 header_bits_0c;
    ccm1q_u32 header_bits_10;
    ccm1q_u32 node_bits_14;
    ccm1q_u32 rule_bits_18;
    ccm1q_u32 packed_score_1c;
} backend_match_state32;
typedef union backend_node_snapshot48 {
    ccm1q_node_candidate physical_node;
    SdsTypeHeaderCandidate headers[6];
} backend_node_snapshot48;
typedef char backend_match_state_size[(sizeof(backend_match_state32)==32)?1:-1];
typedef char backend_match_node_offset[(__builtin_offsetof(backend_match_state32,node_bits_14)==20)?1:-1];
typedef char backend_match_rule_offset[(__builtin_offsetof(backend_match_state32,rule_bits_18)==24)?1:-1];
typedef char backend_match_score_offset[(__builtin_offsetof(backend_match_state32,packed_score_1c)==28)?1:-1];
typedef char backend_snapshot_node_size[(sizeof(backend_node_snapshot48)==48)?1:-1];
#endif
