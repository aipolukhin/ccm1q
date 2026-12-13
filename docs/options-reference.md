# Options file header reference

Use each name as `--set FIELD=VALUE` with `ccm1q-options`. Offsets are byte offsets from the start of the file. The default column describes the bundled CPU32 profile. See [Options files](options.md) for the file layout and the records that follow the header.

| Field | Offset | Default | Values | Effect |
| --- | --- | --- | --- | --- |
| `suppressed_info_classes` | `0x00` | 0 | Unsigned 32-bit integer | Mask of optional diagnostic classes to hide. Bit n selects class n. Global diagnostic suppression still applies. |
| `info_as_error_classes` | `0x04` | 0 | Unsigned 32-bit integer | Mask of optional diagnostic classes promoted to errors. Bit n selects class n and also enables checks that consult the class mask. |
| `symbol_length` | `0x08` | 0 | Unsigned 16-bit integer | Maximum external symbol name length. Zero keeps the compiler default. Values above 254 are clamped to 254. |
| `lifetime_weight_scale` | `0x0a` | 2 | Unsigned 16-bit integer | Multiplier on the lifetime weight used by register and data-flow analysis. The compiler uses the field as an unsigned 16-bit value. |
| `primary_cost_scale` | `0x0c` | 2 | Unsigned 16-bit integer | Multiplier for the first cost term in weighted backend cost calculations. The compiler uses the field as an unsigned 16-bit value. |
| `scope_owner_limit` | `0x0e` | 0 | Unsigned 16-bit integer | Upper bound for scope-owner storage used by flow analysis. Zero leaves the compiler's normal sizing in effect. |
| `multiply_32bit_term_limit` | `0x10` | 0 | Unsigned 16-bit integer | Term limit when replacing 32-bit multiplication by a constant with adds, subtracts and shifts. Zero uses the target rule. 65535 sets the effective limit to zero. |
| `multiply_narrow_term_limit` | `0x12` | 0 | Unsigned 16-bit integer | Term limit for the same multiplication rewrite at narrower widths. Zero uses the target rule. 65535 sets the effective limit to zero. |
| `suppress_warnings` | `0x14` | 0 | 0 / off, 1 / on, or a flag byte | Suppresses regular warning messages and sets the w flag in the assembly header. |
| `suppress_info` | `0x15` | 0 | 0 / off, 1 / on, or a flag byte | Suppresses optional informational diagnostics and sets the i flag in the assembly header. |
| `use_long_branches` | `0x16` | 0 | 0 / off, 1 / on, or a flag byte | Selects the long-branch policy where the target and pointer model allow it. It also affects which branch patterns the peephole pass can rewrite. |
| `list_symbol_definitions_only` | `0x17` | 0 | 0 / off, 1 / on, or a flag byte | Changes the source listing to the symbol-definition mode used by listing label handling. |
| `strict_c_syntax` | `0x18` | 0 | 0 / off, 1 / on, or a flag byte | Enables stricter C syntax handling in the source reader and parser. |
| `additional_warning_level` | `0x19` | 0 | 0 / off, 1 / on, or a flag byte | Forces extra checks such as missing prototypes, implicit int returns and unused symbols. Individual classes can also enable the checks. |
| `pc_relative_functions` | `0x1a` | 0 | 0 / off, 1 / on, or a flag byte | Uses PC-relative addressing for function references where the target backend supports it. |
| `pc_relative_constants` | `0x1b` | 0 | 0 / off, 1 / on, or a flag byte | Uses PC-relative addressing for constants. The driver also enables PC-relative function references. |
| `skip_expression_codegen` | `0x1c` | 0 | 0 / off, 1 / on, or a flag byte | Skips instruction generation for expressions and switch dispatch while leaving the corresponding parse and analysis passes available. |
| `skip_code_and_symbol_output` | `0x1d` | 0 | 0 / off, 1 / on, or a flag byte | Suppresses normal code and symbol output and turns on skip_expression_codegen. |
| `disable_virtual_pool_disk` | `0x1e` | 1 | 0 / off, 1 / on, or a flag byte | Disables backing the compiler's virtual memory pools with disk files. The driver applies this flag after processing memory records. |
| `initial_instruction_rule_mode` | `0x1f` | 0 | Unsigned 8-bit integer | Initial instruction-selection table mode. Zero selects the standard tables. A nonzero value selects the alternate rule mode. |
| `force_listing_source_updates` | `0x20` | 0 | 0 / off, 1 / on, or a flag byte | Forces source position updates in the listing, including when a source directive refers to a known file. |
| `emit_underscore_option` | `0x21` | 0 | 0 / off, 1 / on, or a flag byte | Adds the underscore flag to the assembly .OPTION record. |
| `plain_char_unsigned` | `0x22` | 0 | 0 / off, 1 / on, or a flag byte | Makes unqualified char unsigned in the target type system. |
| `use_stdin_source_name` | `0x23` | 0 | 0 / off, 1 / on, or a flag byte | Uses the stdin name in the affected compilation-unit symbol record. The compiler still takes the source filename on its command line. |
| `allocate_registers_by_cost` | `0x24` | 2 | 0 / off, 1 / on, or a flag byte | Allows cost-based promotion of locals and parameters into registers. |
| `code_size_preference` | `0x25` | -1 | Signed 8-bit integer | Uses both terms of the weighted cost model for negative values, only the second term for zero, and only the first term for positive values. A nonzero value selects the smallest switch strategy. |
| `omit_frame_pointer` | `0x26` | 2 | 0 / off, 1 / on, or a flag byte | Allows omitting the frame pointer for functions whose frame and calling convention permit it. |
| `fold_branches` | `0x27` | 2 | 0 / off, 1 / on, or a flag byte | Enables branch folding in code and switch output. |
| `defer_small_stack_pops` | `0x28` | 2 | 0 / off, 1 / on, or a flag byte | Accumulates small stack adjustments that would otherwise be emitted immediately. |
| `allocate_registers_by_frequency` | `0x29` | 2 | 0 / off, 1 / on, or a flag byte | Enables frequency-based register allocation using estimated reference counts. |
| `restrict_invalidation_to_aliasing_types` | `0x2a` | 2 | 0 / off, 1 / on, or a flag byte | Restricts invalidation of recorded memory values to types that can alias the write. |
| `promote_expressions_to_registers` | `0x2b` | 2 | 0 / off, 1 / on, or a flag byte | Allows eligible operands and expressions to be promoted into available registers. |
| `disable_switch_frequency_order` | `0x2c` | 2 | 0 / off, 1 / on, or a flag byte | Disables frequency-based case ordering when selecting a switch strategy. |
| `extended_branch_folding` | `0x2d` | 2 | 0 / off, 1 / on, or a flag byte | Adds further rewrite rules when branch folding is enabled. |
| `merge_common_block_tails` | `0x2e` | 2 | 0 / off, 1 / on, or a flag byte | Enables merging identical instruction tails of basic blocks. |
| `honor_volatile_qualifiers` | `0x2f` | 2 | 0 / off, 1 / on, or a flag byte | Prevents optimizations that assume volatile objects can be treated as ordinary loads or stores. |
| `track_scope_lifetimes` | `0x30` | 2 | 0 / off, 1 / on, or a flag byte | Tracks variable lifetimes by scope. This feeds analyses and, with debugging enabled, lifetime records in the output. |
| `emit_debug_info` | `0x32` | 1 | 0 / off, 1 / on, or a flag byte | Emits source and symbol debug records in the assembly stream. |
| `emit_debug_labels` | `0x33` | 0 | 0 / off, 1 / on, or a flag byte | Requests debug labels during the output passes. |
| `limit_debug_info` | `0x34` | 0 | 0 / off, 1 / on, or a flag byte | Restricts the debug records emitted for source lines and symbols. |
| `keep_output_on_error` | `0x35` | 0 | 0 / off, 1 / on, or a flag byte | Keeps output files after compilation errors and sets the k flag in the assembly header. |
| `word_align_aggregates` | `0x36` | 0 | 0 / off, 1 / on, or a flag byte | Uses word alignment for affected aggregate members and layouts where the backend would otherwise raise alignment. |
| `trace_instruction_selection` | `0x37` | 0 | 0 / off, 1 / on, or a flag byte | Prints instruction selection and register-rule diagnostics from the backend. |
| `dump_flow_optimization` | `0x38` | 0 | 0 / off, 1 / on, or a flag byte | Prints control-flow optimizer diagnostics and block information. |
| `disable_direct_switch_tables` | `0x39` | 0 | 0 / off, 1 / on, or a flag byte | Removes direct jump-table strategies from switch selection. |
| `report_switch_strategy_scores` | `0x3a` | 0 | 0 / off, 1 / on, or a flag byte | Prints the calculated costs and selected strategy for switches. |
| `encode_formal_argument_sizes` | `0x3b` | 0 | 0 / off, 1 / on, or a flag byte | Enables formal argument size encoding in function descriptors and establishes the default scope mode for it. |
| `shift_registers_in_leaf_functions` | `0x3d` | 2 | 0 / off, 1 / on, or a flag byte | Allows eligible register assignments to shift in leaf functions without calls, inline assembly or interrupt handling. |
| `force_d0_result_rule` | `0x3e` | 0 | 0 / off, 1 / on, or a flag byte | Selects the explicit D0 result rule when initializing target instruction rules. |
| `continue_after_error_limit` | `0x3f` | 0 | 0 / off, 1 / on, or a flag byte | Keeps compiling after the usual resynchronization limit of 128 errors. |
| `omit_formal_parameter_byte_count` | `0x40` | 0 | 0 / off, 1 / on, or a flag byte | Omits the formal parameter byte count from the affected object/debug record. |
| `char_width` | `0x41` | 1 | Unsigned 8-bit integer | Target char width in bytes. This also sets the width of the alternate char kind. |
| `enum_width` | `0x42` | 1 | Unsigned 8-bit integer | Initial target enum allocation width in bytes. Enumerator values and enum rules can require a wider representation. |
| `short_width` | `0x43` | 2 | Unsigned 8-bit integer | Target short width in bytes. |
| `int_width` | `0x44` | 4 | Unsigned 8-bit integer | Target int width in bytes. The bundled C tests exercise 2 and 4. |
| `long_width` | `0x45` | 4 | Unsigned 8-bit integer | Target long width in bytes. |
| `float_width` | `0x46` | 4 | Unsigned 8-bit integer | Target float width in bytes. |
| `double_width` | `0x47` | 8 | Unsigned 8-bit integer | Target double width in bytes. |
| `long_double_width` | `0x48` | 8 | Unsigned 8-bit integer | Target long double width in bytes. |
| `function_pointer_width` | `0x49` | 4 | Unsigned 8-bit integer | Target function pointer width in bytes. This participates in branch and call selection. |
| `data_pointer_width` | `0x4a` | 4 | Unsigned 8-bit integer | Target data pointer width in bytes. |
| `size_result_width` | `0x4b` | 4 | Unsigned 8-bit integer | When this exceeds int_width, sizeof uses unsigned long and pointer differences use long. Otherwise they use the corresponding int types. |
| `object_size_type_width` | `0x4c` | 2 | Unsigned 8-bit integer | Width in bytes used to select the integer type for object sizes. |
| `far_call_mode` | `0x4d` | 2 | Unsigned 8-bit integer | Selects the far-call addressing form. Mode 2 takes the word-form path. Other values take the long-form path, subject to target and function pointer settings. |
| `dialect` | `0x50` | 0 | 0 / c, 1 / c++ | Selects C (0 or c) or C++ (1 or c++). The filename extension does not determine the parser. |
| `skip_scope_lifetimes_with_inline_asm` | `0x51` | 0 | 0 / off, 1 / on, or a flag byte | Skips scope lifetime processing for functions containing inline assembly. |
| `dump_branch_folding` | `0x52` | 0 | 0 / off, 1 / on, or a flag byte | Prints branch-folding diagnostics during function compilation. |
| `force_additive_constant_products` | `0x53` | 0 | 0 / off, 1 / on, or a flag byte | Prefers the additive form of an eligible constant multiplication rewrite. |
| `force_subtractive_constant_products` | `0x54` | 0 | 0 / off, 1 / on, or a flag byte | Prefers the subtractive form of an eligible constant multiplication rewrite. The additive flag has precedence if both are enabled. |
| `disable_effective_address_push` | `0x55` | 0 | 0 / off, 1 / on, or a flag byte | Disables the effective-address push shortcut in instruction selection. |
| `refresh_block_tail_context` | `0x56` | 0 | 0 / off, 1 / on, or a flag byte | Refreshes the block-tail optimizer context when initializing the tail. |
| `suppress_duplicate_expression_diagnostic` | `0x57` | 0 | 0 / off, 1 / on, or a flag byte | Suppresses the duplicate-expression diagnostic checked when the compilation unit finishes. |
| `warn_on_eqmark` | `0x58` | 0 | 0 / off, 1 / on, or a flag byte | Enables the warning for a conditional operator used in an integer expression during instruction selection. |
| `remove_dead_code_during_flow_analysis` | `0x59` | 0 | 0 / off, 1 / on, or a flag byte | Removes dead code during the control-flow analysis pass. |
| `omit_debug_lifetimes` | `0x5a` | 0 | 0 / off, 1 / on, or a flag byte | Omits lifetime records from debug output even when scope lifetimes and debug information are enabled. |
| `dump_function_passes` | `0x5b` | 0 | 0 / off, 1 / on, or a flag byte | Prints the intermediate states and progress of function and basic-block passes. |
| `trace_lifetime_extension` | `0x5c` | 0 | 0 / off, 1 / on, or a flag byte | Prints diagnostics about lifetime extension and register lifetime processing. |
| `flush_each_assembly_line` | `0x5d` | 0 | 0 / off, 1 / on, or a flag byte | Flushes the assembly stream after each emitted line. |
| `dump_expression_rewrites` | `0x5e` | 0 | 0 / off, 1 / on, or a flag byte | Prints diagnostic dumps of expression and action rewrites. |
| `report_pool_sizes` | `0x5f` | 0 | 0 / off, 1 / on, or a flag byte | Reports the compiler's pool and space usage. |
| `allow_wide_literal_operands` | `0x61` | 0 | 0 / off, 1 / on, or a flag byte | Allows wide literal operands in the backend leaf classification where supported. |
| `save_postfix_results_in_temporaries` | `0x62` | 0 | 0 / off, 1 / on, or a flag byte | Uses temporaries to save value results of postfix increment and decrement where required by the expression rewrite. |
| `trace_register_value_reuse` | `0x64` | 0 | 0 / off, 1 / on, or a flag byte | Reports register reuse and value-invalidation decisions. |
| `report_phase_timing` | `0x65` | 0 | 0 / off, 1 / on, or a flag byte | Reports timings for the compiler phases. |
| `pc_relative_writable_data` | `0x66` | 0 | 0 / off, 1 / on, or a flag byte | Uses PC-relative references for writable data where the target supports it. |
| `optimize_expressions` | `0x67` | 2 | 0 / off, 1 / on, or a flag byte | Enables expression folding, simplification and eligible dead-expression elimination. |
| `discarded_code_warning_level` | `0x68` | 0 | 0 / off, 1 / on, or a flag byte | Forces warnings for unused expression values and unreachable code. Class masks can also enable individual warnings. |
| `emit_function_trailer` | `0x6b` | 0 | 0 / off, 1 / on, or a flag byte | Emits the optional assembly trailer at the end of each compiled function. |
| `function_trailer_lines` | `0x6c` | 0 | Unsigned 8-bit integer | Overrides the trailer line count. Zero uses the compiler default. Use values 1 through 127 for a positive override. |
| `record_d0_at_entry_and_exit` | `0x6d` | 0 | 0 / off, 1 / on, or a flag byte | Adds D0-related records during the function entry save and exit restore handling. |
| `emit_return_and_end_labels` | `0x6e` | 0 | 0 / off, 1 / on, or a flag byte | Emits labels for return and end positions of functions. |
| `use_fixed_frame_layout` | `0x6f` | 0 | 0 / off, 1 / on, or a flag byte | Selects fixed frame layout with the corresponding frame setup and register save and restore forms. |
| `analyze_loop_invariants` | `0x70` | 2 | 0 / off, 1 / on, or a flag byte | Enables loop-invariant analysis. |
| `allocation_padding_percent` | `0x71` | 0 | Signed 8-bit integer | Signed percentage applied by the padded allocation-size calculations. Zero uses ordinary sizing. |
| `eliminate_local_common_subexpressions` | `0x72` | 2 | 0 / off, 1 / on, or a flag byte | Enables local common subexpression elimination. |
| `allow_inline_parameter_layout` | `0x73` | 2 | 0 / off, 1 / on, or a flag byte | Allows the special inline parameter layout for eligible C++ calls. |
| `eliminate_tail_recursion` | `0x74` | 2 | 0 / off, 1 / on, or a flag byte | Enables tail recursion elimination in eligible functions without inline assembly. |
| `warn_on_deferred_inline` | `0x75` | 0 | 0 / off, 1 / on, or a flag byte | Enables diagnostics for deferred C++ inline definitions and calls. |
| `member_pointer_model` | `0x76` | 1 | 1 / infer, 2 / single, 3 / multiple, 4 / virtual | Selects C++ pointer-to-member representation. The named modes are infer (1), single (2), multiple (3) and virtual (4). |
| `encode_member_pointer_representation` | `0x77` | 0 | 0 / off, 1 / on, or a flag byte | Encodes the C++ pointer-to-member representation in the relevant emitted type record. |
| `select_volatile_instruction_rules` | `0x78` | 2 | 0 / off, 1 / on, or a flag byte | Uses the separate, more restrictive instruction-selection rules for eligible volatile operands. |
