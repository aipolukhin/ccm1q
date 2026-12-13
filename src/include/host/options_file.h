#ifndef CCM1Q_OPTIONS_FILE_H
#define CCM1Q_OPTIONS_FILE_H

enum { OPTIONS_FILE_SIGNATURE = 0x13371512 };

enum MemberPointerModel {
    MEMBER_POINTER_INFER_FROM_CLASS = 1,
    MEMBER_POINTER_SINGLE_INHERITANCE = 2,
    MEMBER_POINTER_MULTIPLE_INHERITANCE = 3,
    MEMBER_POINTER_VIRTUAL_INHERITANCE = 4
};

/* The driver reads this fixed-width header before the option strings.
 * A few passes update flags as they select compilation modes. */
typedef struct {
    unsigned int suppressed_info_classes;
    unsigned int info_as_error_classes;
    unsigned short symbol_length;
    short lifetime_weight_scale;
    short primary_cost_scale;
    unsigned short scope_owner_limit;
    short multiply_32bit_term_limit;
    short multiply_narrow_term_limit;
    char suppress_warnings;
    char suppress_info;
    char use_long_branches;
    char list_symbol_definitions_only;
    char strict_c_syntax;
    char additional_warning_level;
    char pc_relative_functions;
    char pc_relative_constants;
    char skip_expression_codegen;
    char skip_code_and_symbol_output;
    char disable_virtual_pool_disk;
    char initial_instruction_rule_mode;
    char force_listing_source_updates;
    char emit_underscore_option;
    char plain_char_unsigned;
    char use_stdin_source_name;
    char allocate_registers_by_cost;
    char code_size_preference;
    char omit_frame_pointer;
    char fold_branches;
    char defer_small_stack_pops;
    char allocate_registers_by_frequency;
    char restrict_invalidation_to_aliasing_types;
    char promote_expressions_to_registers;
    char disable_switch_frequency_order;
    char extended_branch_folding;
    char merge_common_block_tails;
    char honor_volatile_qualifiers;
    char track_scope_lifetimes;
    unsigned char reserved_after_scope_lifetimes;
    char emit_debug_info;
    char emit_debug_labels;
    char limit_debug_info;
    char keep_output_on_error;
    char word_align_aggregates;
    char trace_instruction_selection;
    char dump_flow_optimization;
    char disable_direct_switch_tables;
    char report_switch_strategy_scores;
    char encode_formal_argument_sizes;
    unsigned char reserved_after_formal_sizes;
    char shift_registers_in_leaf_functions;
    char force_d0_result_rule;
    char continue_after_error_limit;
    char omit_formal_parameter_byte_count;

    /* Widths and call settings for the generated code. */
    unsigned char char_width;
    unsigned char enum_width;
    unsigned char short_width;
    unsigned char int_width;
    unsigned char long_width;
    unsigned char float_width;
    unsigned char double_width;
    unsigned char long_double_width;
    unsigned char function_pointer_width;
    unsigned char data_pointer_width;
    unsigned char size_result_width;
    unsigned char object_size_type_width;
    unsigned char far_call_mode;
    unsigned char reserved_target_options[2];

    char dialect;
    char skip_scope_lifetimes_with_inline_asm;
    char dump_branch_folding;
    char force_additive_constant_products;
    char force_subtractive_constant_products;
    char disable_effective_address_push;
    char refresh_block_tail_context;
    char suppress_duplicate_expression_diagnostic;
    char warn_on_eqmark;
    char remove_dead_code_during_flow_analysis;
    char omit_debug_lifetimes;
    char dump_function_passes;
    char trace_lifetime_extension;
    char flush_each_assembly_line;
    char dump_expression_rewrites;
    char report_pool_sizes;
    unsigned char reserved_before_literal_operands;
    char allow_wide_literal_operands;
    char save_postfix_results_in_temporaries;
    unsigned char reserved_after_postfix_options;
    char trace_register_value_reuse;
    char report_phase_timing;
    char pc_relative_writable_data;
    char optimize_expressions;
    char discarded_code_warning_level;
    unsigned char reserved_after_warning_levels[2];
    char emit_function_trailer;
    char function_trailer_lines;
    char record_d0_at_entry_and_exit;
    char emit_return_and_end_labels;
    char use_fixed_frame_layout;
    char analyze_loop_invariants;
    signed char allocation_padding_percent;
    char eliminate_local_common_subexpressions;
    char allow_inline_parameter_layout;
    char eliminate_tail_recursion;
    char warn_on_deferred_inline;
    char member_pointer_model;
    char encode_member_pointer_representation;
    char select_volatile_instruction_rules;
    unsigned char reserved_before_signature[3];
    unsigned int signature;
} OptionsFileHeader;

_Static_assert(sizeof(unsigned int) == 4 && sizeof(unsigned short) == 2,
               "options file scalar sizes");
_Static_assert(sizeof(OptionsFileHeader) == 128, "options file header size");

#define CHECK_OPTIONS_FIELD_OFFSET(field, offset) \
    _Static_assert(__builtin_offsetof(OptionsFileHeader, field) == (offset), \
                   #field " offset in the options file")
CHECK_OPTIONS_FIELD_OFFSET(suppressed_info_classes, 0x00);
CHECK_OPTIONS_FIELD_OFFSET(info_as_error_classes, 0x04);
CHECK_OPTIONS_FIELD_OFFSET(symbol_length, 0x08);
CHECK_OPTIONS_FIELD_OFFSET(lifetime_weight_scale, 0x0a);
CHECK_OPTIONS_FIELD_OFFSET(primary_cost_scale, 0x0c);
CHECK_OPTIONS_FIELD_OFFSET(scope_owner_limit, 0x0e);
CHECK_OPTIONS_FIELD_OFFSET(multiply_32bit_term_limit, 0x10);
CHECK_OPTIONS_FIELD_OFFSET(multiply_narrow_term_limit, 0x12);
CHECK_OPTIONS_FIELD_OFFSET(suppress_warnings, 0x14);
CHECK_OPTIONS_FIELD_OFFSET(suppress_info, 0x15);
CHECK_OPTIONS_FIELD_OFFSET(use_long_branches, 0x16);
CHECK_OPTIONS_FIELD_OFFSET(list_symbol_definitions_only, 0x17);
CHECK_OPTIONS_FIELD_OFFSET(strict_c_syntax, 0x18);
CHECK_OPTIONS_FIELD_OFFSET(additional_warning_level, 0x19);
CHECK_OPTIONS_FIELD_OFFSET(pc_relative_functions, 0x1a);
CHECK_OPTIONS_FIELD_OFFSET(pc_relative_constants, 0x1b);
CHECK_OPTIONS_FIELD_OFFSET(skip_expression_codegen, 0x1c);
CHECK_OPTIONS_FIELD_OFFSET(skip_code_and_symbol_output, 0x1d);
CHECK_OPTIONS_FIELD_OFFSET(disable_virtual_pool_disk, 0x1e);
CHECK_OPTIONS_FIELD_OFFSET(initial_instruction_rule_mode, 0x1f);
CHECK_OPTIONS_FIELD_OFFSET(force_listing_source_updates, 0x20);
CHECK_OPTIONS_FIELD_OFFSET(emit_underscore_option, 0x21);
CHECK_OPTIONS_FIELD_OFFSET(plain_char_unsigned, 0x22);
CHECK_OPTIONS_FIELD_OFFSET(use_stdin_source_name, 0x23);
CHECK_OPTIONS_FIELD_OFFSET(allocate_registers_by_cost, 0x24);
CHECK_OPTIONS_FIELD_OFFSET(code_size_preference, 0x25);
CHECK_OPTIONS_FIELD_OFFSET(omit_frame_pointer, 0x26);
CHECK_OPTIONS_FIELD_OFFSET(fold_branches, 0x27);
CHECK_OPTIONS_FIELD_OFFSET(defer_small_stack_pops, 0x28);
CHECK_OPTIONS_FIELD_OFFSET(allocate_registers_by_frequency, 0x29);
CHECK_OPTIONS_FIELD_OFFSET(restrict_invalidation_to_aliasing_types, 0x2a);
CHECK_OPTIONS_FIELD_OFFSET(promote_expressions_to_registers, 0x2b);
CHECK_OPTIONS_FIELD_OFFSET(disable_switch_frequency_order, 0x2c);
CHECK_OPTIONS_FIELD_OFFSET(extended_branch_folding, 0x2d);
CHECK_OPTIONS_FIELD_OFFSET(merge_common_block_tails, 0x2e);
CHECK_OPTIONS_FIELD_OFFSET(honor_volatile_qualifiers, 0x2f);
CHECK_OPTIONS_FIELD_OFFSET(track_scope_lifetimes, 0x30);
CHECK_OPTIONS_FIELD_OFFSET(emit_debug_info, 0x32);
CHECK_OPTIONS_FIELD_OFFSET(emit_debug_labels, 0x33);
CHECK_OPTIONS_FIELD_OFFSET(limit_debug_info, 0x34);
CHECK_OPTIONS_FIELD_OFFSET(keep_output_on_error, 0x35);
CHECK_OPTIONS_FIELD_OFFSET(word_align_aggregates, 0x36);
CHECK_OPTIONS_FIELD_OFFSET(trace_instruction_selection, 0x37);
CHECK_OPTIONS_FIELD_OFFSET(dump_flow_optimization, 0x38);
CHECK_OPTIONS_FIELD_OFFSET(disable_direct_switch_tables, 0x39);
CHECK_OPTIONS_FIELD_OFFSET(report_switch_strategy_scores, 0x3a);
CHECK_OPTIONS_FIELD_OFFSET(encode_formal_argument_sizes, 0x3b);
CHECK_OPTIONS_FIELD_OFFSET(shift_registers_in_leaf_functions, 0x3d);
CHECK_OPTIONS_FIELD_OFFSET(force_d0_result_rule, 0x3e);
CHECK_OPTIONS_FIELD_OFFSET(continue_after_error_limit, 0x3f);
CHECK_OPTIONS_FIELD_OFFSET(omit_formal_parameter_byte_count, 0x40);
CHECK_OPTIONS_FIELD_OFFSET(char_width, 0x41);
CHECK_OPTIONS_FIELD_OFFSET(enum_width, 0x42);
CHECK_OPTIONS_FIELD_OFFSET(short_width, 0x43);
CHECK_OPTIONS_FIELD_OFFSET(int_width, 0x44);
CHECK_OPTIONS_FIELD_OFFSET(long_width, 0x45);
CHECK_OPTIONS_FIELD_OFFSET(float_width, 0x46);
CHECK_OPTIONS_FIELD_OFFSET(double_width, 0x47);
CHECK_OPTIONS_FIELD_OFFSET(long_double_width, 0x48);
CHECK_OPTIONS_FIELD_OFFSET(function_pointer_width, 0x49);
CHECK_OPTIONS_FIELD_OFFSET(data_pointer_width, 0x4a);
CHECK_OPTIONS_FIELD_OFFSET(size_result_width, 0x4b);
CHECK_OPTIONS_FIELD_OFFSET(object_size_type_width, 0x4c);
CHECK_OPTIONS_FIELD_OFFSET(far_call_mode, 0x4d);
CHECK_OPTIONS_FIELD_OFFSET(dialect, 0x50);
CHECK_OPTIONS_FIELD_OFFSET(skip_scope_lifetimes_with_inline_asm, 0x51);
CHECK_OPTIONS_FIELD_OFFSET(dump_branch_folding, 0x52);
CHECK_OPTIONS_FIELD_OFFSET(force_additive_constant_products, 0x53);
CHECK_OPTIONS_FIELD_OFFSET(force_subtractive_constant_products, 0x54);
CHECK_OPTIONS_FIELD_OFFSET(disable_effective_address_push, 0x55);
CHECK_OPTIONS_FIELD_OFFSET(refresh_block_tail_context, 0x56);
CHECK_OPTIONS_FIELD_OFFSET(suppress_duplicate_expression_diagnostic, 0x57);
CHECK_OPTIONS_FIELD_OFFSET(warn_on_eqmark, 0x58);
CHECK_OPTIONS_FIELD_OFFSET(remove_dead_code_during_flow_analysis, 0x59);
CHECK_OPTIONS_FIELD_OFFSET(omit_debug_lifetimes, 0x5a);
CHECK_OPTIONS_FIELD_OFFSET(dump_function_passes, 0x5b);
CHECK_OPTIONS_FIELD_OFFSET(trace_lifetime_extension, 0x5c);
CHECK_OPTIONS_FIELD_OFFSET(flush_each_assembly_line, 0x5d);
CHECK_OPTIONS_FIELD_OFFSET(dump_expression_rewrites, 0x5e);
CHECK_OPTIONS_FIELD_OFFSET(report_pool_sizes, 0x5f);
CHECK_OPTIONS_FIELD_OFFSET(allow_wide_literal_operands, 0x61);
CHECK_OPTIONS_FIELD_OFFSET(save_postfix_results_in_temporaries, 0x62);
CHECK_OPTIONS_FIELD_OFFSET(trace_register_value_reuse, 0x64);
CHECK_OPTIONS_FIELD_OFFSET(report_phase_timing, 0x65);
CHECK_OPTIONS_FIELD_OFFSET(pc_relative_writable_data, 0x66);
CHECK_OPTIONS_FIELD_OFFSET(optimize_expressions, 0x67);
CHECK_OPTIONS_FIELD_OFFSET(discarded_code_warning_level, 0x68);
CHECK_OPTIONS_FIELD_OFFSET(emit_function_trailer, 0x6b);
CHECK_OPTIONS_FIELD_OFFSET(function_trailer_lines, 0x6c);
CHECK_OPTIONS_FIELD_OFFSET(record_d0_at_entry_and_exit, 0x6d);
CHECK_OPTIONS_FIELD_OFFSET(emit_return_and_end_labels, 0x6e);
CHECK_OPTIONS_FIELD_OFFSET(use_fixed_frame_layout, 0x6f);
CHECK_OPTIONS_FIELD_OFFSET(analyze_loop_invariants, 0x70);
CHECK_OPTIONS_FIELD_OFFSET(allocation_padding_percent, 0x71);
CHECK_OPTIONS_FIELD_OFFSET(eliminate_local_common_subexpressions, 0x72);
CHECK_OPTIONS_FIELD_OFFSET(allow_inline_parameter_layout, 0x73);
CHECK_OPTIONS_FIELD_OFFSET(eliminate_tail_recursion, 0x74);
CHECK_OPTIONS_FIELD_OFFSET(warn_on_deferred_inline, 0x75);
CHECK_OPTIONS_FIELD_OFFSET(member_pointer_model, 0x76);
CHECK_OPTIONS_FIELD_OFFSET(encode_member_pointer_representation, 0x77);
CHECK_OPTIONS_FIELD_OFFSET(select_volatile_instruction_rules, 0x78);
CHECK_OPTIONS_FIELD_OFFSET(signature, 0x7c);

#undef CHECK_OPTIONS_FIELD_OFFSET

extern OptionsFileHeader compiler_options;

#endif
