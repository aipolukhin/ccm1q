#ifndef CCM1Q_TYPES_H
#define CCM1Q_TYPES_H
/* i386 host ABI. Emitted target code is MC68332/CPU32. */
typedef unsigned char ccm1q_u8;
typedef unsigned short ccm1q_u16;
typedef unsigned int ccm1q_u32;
typedef short ccm1q_i16;
typedef int ccm1q_i32;
typedef signed char ccm1q_i8;
typedef char ccm1q_u16_width_check[(sizeof(ccm1q_u16) == 2) ? 1 : -1];
typedef char ccm1q_u32_width_check[(sizeof(ccm1q_u32) == 4) ? 1 : -1];
typedef char ccm1q_pointer_width_check[(sizeof(void *) == 4) ? 1 : -1];

/* Constructors may initialize only the members used by their expression kind. */
typedef struct ccm1q_derivation_entry_view {
    ccm1q_i32 kind_or_flags;
    ccm1q_u32 payload;
} ccm1q_derivation_entry_view;

typedef struct ccm1q_type_header_view {
    ccm1q_u8 kind_qualifiers;
    ccm1q_u8 derivation_count;
    ccm1q_i16 derivation_index;
    ccm1q_derivation_entry_view *derivation_table;
} ccm1q_type_header_view;

enum CcmTypeKind {
    CCM1Q_TYPE_KIND_UNSPECIFIED = 0,
    CCM1Q_TYPE_KIND_VOID = 1,
    CCM1Q_TYPE_KIND_CHAR = 2,
    CCM1Q_TYPE_KIND_SHORT = 3,
    CCM1Q_TYPE_KIND_INT = 4,
    CCM1Q_TYPE_KIND_LONG = 5,
    CCM1Q_TYPE_KIND_FLOAT = 6,
    CCM1Q_TYPE_KIND_DOUBLE = 7,
    CCM1Q_TYPE_KIND_LONG_DOUBLE = 8,
    CCM1Q_TYPE_KIND_ENUM = 9,
    CCM1Q_TYPE_KIND_STRUCT = 10,
    CCM1Q_TYPE_KIND_BIT_FIELD = 11,
    CCM1Q_TYPE_KIND_UNION = 12,
    CCM1Q_TYPE_KIND_ALTERNATE_CHAR = 13,
    CCM1Q_TYPE_KIND_LONG_LONG = 14,
    CCM1Q_TYPE_KIND_WIDE_CHAR = 15,
    CCM1Q_TYPE_KIND_COUNT
};

enum {
    CCM1Q_TYPE_BASE_MASK = 0x0f,
    CCM1Q_TYPE_IMPLICIT_SIGNEDNESS = 0x10,
    CCM1Q_TYPE_UNSIGNED = 0x20,
    CCM1Q_TYPE_CONST = 0x40,
    CCM1Q_TYPE_VOLATILE = 0x80
};

typedef struct ccm1q_expression_view {
    ccm1q_type_header_view type_header;
    ccm1q_u16 flags;
    ccm1q_u8 opcode;
    ccm1q_u8 unknown_0b;
    ccm1q_u32 source_or_rewrite;
    union { ccm1q_u32 pending_effects; ccm1q_u32 unknown_10; };
    union { ccm1q_u32 source_use; ccm1q_u32 unknown_14; };
    struct SdsSubexpressionOccurrence *subexpression_occurrence;
    ccm1q_u32 value_or_left;
    ccm1q_u32 high_word_or_right;
    ccm1q_u32 third_or_mode;
    struct SdsSourceVariableAnalysis *loaded_variable;
    ccm1q_u32 saved_type_class;
} ccm1q_expression_view;

typedef struct ccm1q_action_view {
    struct ccm1q_action_view *next;
    struct ccm1q_action_view *previous;
    ccm1q_u32 unknown_08;
    struct SdsSourceStatement *source_statement;
    ccm1q_u32 emission_label;
    ccm1q_u8 flags;
    ccm1q_u8 kind;
    ccm1q_u8 unknown_16[2];
    ccm1q_u32 payload;
    ccm1q_u32 unknown_1c;
    ccm1q_u32 sequence_or_payload;
    ccm1q_u32 unknown_24;
    ccm1q_u32 unknown_28;
} ccm1q_action_view;

typedef struct ccm1q_scope_owner_view {
    struct ccm1q_scope_owner_view *next;
    ccm1q_u32 unknown_04;
    struct ccm1q_scope_owner_view *identity_next;
    ccm1q_expression_view *promotion_expression;
    ccm1q_u32 expression_identity;
    ccm1q_u8 binding_flags;
    ccm1q_u8 unknown_15[3];
    ccm1q_u32 event_index;
    ccm1q_u32 ordinal;
    ccm1q_u32 membership;
    void *source_analysis_or_payload;
    ccm1q_u32 guarded_alias_class;
    ccm1q_i32 selected_register;
    ccm1q_i8 source_cost_kind;
    ccm1q_u8 unknown_31[3];
    struct ccm1q_scope_owner_view *cost_parent;
    ccm1q_i32 first_cost_scale;
    ccm1q_i32 second_cost_scale;
    ccm1q_u32 reserved_owner_state;
    ccm1q_u32 guarded_source_value;
    ccm1q_u32 register_set_or_grouping_key;
    ccm1q_u32 reserved_owner_index;
    void *related_records;
    void *related_record_mask;
    void *first_binding;
    void *second_binding;
    ccm1q_u32 reserved_binding_state;
} ccm1q_scope_owner_view;

/* Scanner token view and semantic symbol view have separate identities.
 * A captured 56-byte scanner window does not prove an allocation size. */
typedef struct ccm1q_scanner_token_view {
    ccm1q_u16 token_code;
    ccm1q_u16 spelling_length;
    ccm1q_i32 source_line;
    ccm1q_u8 source_metadata[8];
    char spelling[1];
} ccm1q_scanner_token_view;

typedef struct ccm1q_symbol_view {
    void *next;
    ccm1q_u32 payload;
    ccm1q_u32 flags;
    ccm1q_u8 unknown_0c[4];
    ccm1q_u16 scope_id;
    ccm1q_u16 auxiliary;
    ccm1q_i8 record_class;
    ccm1q_u8 context_tag;
    ccm1q_u8 unknown_16[2];
    ccm1q_type_header_view type_header;
    struct ccm1q_symbol_view *hash_next;
    ccm1q_u8 unknown_24[8];
    ccm1q_u32 declaration_context;
    char name[1];
} ccm1q_symbol_view;

typedef struct ccm1q_instruction_rule_view {
    ccm1q_u32 type_class_mask;
    ccm1q_u8 type_selector;
    ccm1q_u8 node_opcode;
    ccm1q_u8 opcode_aux;
    ccm1q_u8 temporary_selector;
    struct ccm1q_instruction_rule_view **left_rules;
    struct ccm1q_instruction_rule_view **right_rules;
    const char *template_text;
    ccm1q_u32 unknown_14;
} ccm1q_instruction_rule_view;

/* File header read from the first command-line argument. The file can
 * contain bytes after this 128-byte header. */
typedef struct ccm1q_options_header {
    ccm1q_u8 unknown_00[0x50];
    ccm1q_u8 policy_50;
    ccm1q_u8 unknown_51[0x11];
    ccm1q_u8 option_62;
    ccm1q_u8 unknown_63[0x19];
    ccm1q_u32 magic;
} ccm1q_options_header;
enum { CCM1Q_OPTIONS_MAGIC = 0x13371512 };

#define CCM1Q_OFFSETOF(type, field) __builtin_offsetof(type, field)
typedef char ccm1q_type_header_size_check[(sizeof(ccm1q_type_header_view) == 8) ? 1 : -1];
typedef char ccm1q_node_size_check[(sizeof(ccm1q_expression_view) == 48) ? 1 : -1];
typedef char ccm1q_action_size_check[(sizeof(ccm1q_action_view) == 44) ? 1 : -1];
typedef char ccm1q_owner_size_check[(sizeof(ccm1q_scope_owner_view) == 100) ? 1 : -1];
typedef char ccm1q_rule_size_check[(sizeof(ccm1q_instruction_rule_view) == 24) ? 1 : -1];
typedef char ccm1q_options_size_check[(sizeof(ccm1q_options_header) == 128) ? 1 : -1];
typedef char ccm1q_node_opcode_offset_check[(CCM1Q_OFFSETOF(ccm1q_expression_view, opcode) == 0x0a) ? 1 : -1];
typedef char ccm1q_owner_register_offset_check[(CCM1Q_OFFSETOF(ccm1q_scope_owner_view, selected_register) == 0x2c) ? 1 : -1];
typedef char ccm1q_rule_arg1_offset_check[(CCM1Q_OFFSETOF(ccm1q_instruction_rule_view, left_rules) == 8) ? 1 : -1];
typedef char ccm1q_scanner_spelling_offset_check[(CCM1Q_OFFSETOF(ccm1q_scanner_token_view, spelling) == 0x10) ? 1 : -1];
typedef char ccm1q_symbol_name_offset_check[(CCM1Q_OFFSETOF(ccm1q_symbol_view, name) == 0x30) ? 1 : -1];
typedef char ccm1q_options_magic_offset_check[(CCM1Q_OFFSETOF(ccm1q_options_header, magic) == 0x7c) ? 1 : -1];
#endif
