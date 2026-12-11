#ifndef CCM1Q_TYPES_H
#define CCM1Q_TYPES_H
/* PE32 i386 host ABI. Emitted target code is MC68332/CPU32. */
typedef unsigned char ccm1q_u8;
typedef unsigned short ccm1q_u16;
typedef unsigned int ccm1q_u32;
typedef short ccm1q_i16;
typedef int ccm1q_i32;
typedef signed char ccm1q_i8;
typedef char ccm1q_u16_width_check[(sizeof(ccm1q_u16) == 2) ? 1 : -1];
typedef char ccm1q_u32_width_check[(sizeof(ccm1q_u32) == 4) ? 1 : -1];
typedef char ccm1q_pointer_width_check[(sizeof(void *) == 4) ? 1 : -1];

/* Candidate names deliberately retain uncertainty about field semantics.
 * Layouts below are the reviewed physical offsets from HANDOFF-ida.md.
 * Constructors do not necessarily initialize every byte. */
typedef struct ccm1q_derivation_entry_candidate {
    ccm1q_i32 kind_or_flags_00;
    ccm1q_u32 payload_04;
} ccm1q_derivation_entry_candidate;

typedef struct ccm1q_type_header_candidate {
    ccm1q_u8 kind_qualifiers_00;
    ccm1q_u8 derivation_count_01;
    ccm1q_i16 derivation_index_02;
    ccm1q_derivation_entry_candidate *derivation_table_04;
} ccm1q_type_header_candidate;

enum {
    CCM1Q_TYPE_BASE_MASK = 0x0f,
    CCM1Q_TYPE_UNSIGNED = 0x20,
    CCM1Q_TYPE_CONST = 0x40,
    CCM1Q_TYPE_VOLATILE = 0x80
};

typedef struct ccm1q_node_candidate {
    ccm1q_type_header_candidate type_00;
    ccm1q_u16 flags_08;
    ccm1q_u8 opcode_0a;
    ccm1q_u8 unknown_0b;
    ccm1q_u32 source_or_rewrite_0c;
    union { ccm1q_u32 pending_effects_10; ccm1q_u32 unknown_10; };
    union { ccm1q_u32 source_use_14; ccm1q_u32 unknown_14; };
    ccm1q_u32 unknown_18;
    ccm1q_u32 value_or_left_1c;
    ccm1q_u32 high_or_right_20;
    ccm1q_u32 third_or_mode_24;
    ccm1q_u32 context_dependent_28;
    ccm1q_u32 saved_type_class_or_unknown_2c;
} ccm1q_node_candidate;

typedef struct ccm1q_action_candidate {
    struct ccm1q_action_candidate *next_00;
    struct ccm1q_action_candidate *previous_04;
    ccm1q_u32 unknown_08;
    ccm1q_u32 polymorphic_0c;
    ccm1q_u32 polymorphic_10;
    ccm1q_u8 flags_14;
    ccm1q_u8 kind_15;
    ccm1q_u8 unknown_16[2];
    ccm1q_u32 payload_18;
    ccm1q_u32 unknown_1c;
    ccm1q_u32 sequence_or_payload_20;
    ccm1q_u32 unknown_24;
    ccm1q_u32 unknown_28;
} ccm1q_action_candidate;

typedef struct ccm1q_owner_candidate {
    struct ccm1q_owner_candidate *next_00;
    ccm1q_u32 unknown_04;
    struct ccm1q_owner_candidate *identity_next_08;
    ccm1q_node_candidate *promotion_expression_0c;
    ccm1q_u32 expression_identity_10;
    ccm1q_u8 binding_flags_14;
    ccm1q_u8 unknown_15[3];
    ccm1q_u32 event_index_18;
    ccm1q_u32 ordinal_1c;
    ccm1q_u32 membership_20;
    void *source_analysis_or_payload_24;
    ccm1q_u32 guarded_alias_class_28;
    ccm1q_i32 selected_register_2c;
    ccm1q_i8 source_cost_kind_30;
    ccm1q_u8 unknown_31[3];
    struct ccm1q_owner_candidate *cost_parent_34;
    ccm1q_i32 cost_scale_first_38;
    ccm1q_i32 cost_scale_second_3c;
    ccm1q_u32 unknown_40;
    ccm1q_u32 guarded_source_value_44;
    ccm1q_u32 register_set_or_grouping_key_48;
    ccm1q_u32 unknown_4c;
    void *related_records_50;
    void *related_record_mask_54;
    void *first_binding_58;
    void *second_binding_5c;
    ccm1q_u32 unknown_60;
} ccm1q_owner_candidate;

/* Scanner token view and semantic symbol view have separate identities.
 * A captured 56-byte scanner window does not prove an allocation size. */
typedef struct ccm1q_scanner_token_view {
    ccm1q_u16 token_00;
    ccm1q_u16 spelling_length_02;
    ccm1q_u8 unknown_04[12];
    char spelling_10[1];
} ccm1q_scanner_token_view;

typedef struct ccm1q_source_symbol_candidate {
    void *next_00;
    ccm1q_u32 payload_04;
    ccm1q_u32 flags_08;
    ccm1q_u8 unknown_0c[4];
    ccm1q_u16 scope_id_10;
    ccm1q_u16 auxiliary_12;
    ccm1q_i8 record_class_14;
    ccm1q_u8 context_tag_15;
    ccm1q_u8 unknown_16[2];
    ccm1q_type_header_candidate type_18;
    struct ccm1q_source_symbol_candidate *hash_next_20;
    ccm1q_u8 unknown_24[8];
    ccm1q_u32 declaration_context_2c;
    char name_30[1];
} ccm1q_source_symbol_candidate;

typedef struct ccm1q_rule_candidate {
    ccm1q_u32 type_class_mask_00;
    ccm1q_u8 type_selector_04;
    ccm1q_u8 node_opcode_05;
    ccm1q_u8 opcode_aux_06;
    ccm1q_u8 temporary_selector_07;
    struct ccm1q_rule_candidate **left_rules_08;
    struct ccm1q_rule_candidate **right_rules_0c;
    const char *template_10;
    ccm1q_u32 unknown_14;
} ccm1q_rule_candidate;

/* File header loaded by host reader 0x418554 from argv[1]. The file can
 * contain bytes after this 128-byte header. */
typedef struct ccm1q_options_header_candidate {
    ccm1q_u8 unknown_00[0x50];
    ccm1q_u8 policy_50;
    ccm1q_u8 unknown_51[0x11];
    ccm1q_u8 option_62;
    ccm1q_u8 unknown_63[0x19];
    ccm1q_u32 magic_7c;
} ccm1q_options_header_candidate;
enum { CCM1Q_OPTIONS_MAGIC = 0x13371512 };

#define CCM1Q_OFFSETOF(type, field) __builtin_offsetof(type, field)
typedef char ccm1q_type_header_size_check[(sizeof(ccm1q_type_header_candidate) == 8) ? 1 : -1];
typedef char ccm1q_node_size_check[(sizeof(ccm1q_node_candidate) == 48) ? 1 : -1];
typedef char ccm1q_action_size_check[(sizeof(ccm1q_action_candidate) == 44) ? 1 : -1];
typedef char ccm1q_owner_size_check[(sizeof(ccm1q_owner_candidate) == 100) ? 1 : -1];
typedef char ccm1q_rule_size_check[(sizeof(ccm1q_rule_candidate) == 24) ? 1 : -1];
typedef char ccm1q_options_size_check[(sizeof(ccm1q_options_header_candidate) == 128) ? 1 : -1];
typedef char ccm1q_node_opcode_offset_check[(CCM1Q_OFFSETOF(ccm1q_node_candidate, opcode_0a) == 0x0a) ? 1 : -1];
typedef char ccm1q_owner_register_offset_check[(CCM1Q_OFFSETOF(ccm1q_owner_candidate, selected_register_2c) == 0x2c) ? 1 : -1];
typedef char ccm1q_rule_arg1_offset_check[(CCM1Q_OFFSETOF(ccm1q_rule_candidate, left_rules_08) == 8) ? 1 : -1];
typedef char ccm1q_scanner_spelling_offset_check[(CCM1Q_OFFSETOF(ccm1q_scanner_token_view, spelling_10) == 0x10) ? 1 : -1];
typedef char ccm1q_symbol_name_offset_check[(CCM1Q_OFFSETOF(ccm1q_source_symbol_candidate, name_30) == 0x30) ? 1 : -1];
typedef char ccm1q_options_magic_offset_check[(CCM1Q_OFFSETOF(ccm1q_options_header_candidate, magic_7c) == 0x7c) ? 1 : -1];
#endif
