/* 00445424 dofunc (BINARY_TAG: string dofunc) */
/* IDA 00445424. The function descriptor at +0x08 receives bit 20 when the current function symbol receives the
 * same bit. */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "address_increments.h"
#include "cxx_parse_state.h"
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int allocation_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern int return_label __asm__("DAT_004bd6ac");
extern int reserved_registers __asm__("DAT_004bc47c");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern int tail_merged_flag __asm__("DAT_004bc818");
extern int stack_directive_emitted __asm__("DAT_004bd6b8");
extern int ccm_adjusted_negative_constant __asm__("DAT_004bd69c");
extern char temporaries_closed __asm__("DAT_004bd6c0");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern _DWORD *function_block_scope __asm__("DAT_004be880");
extern int return_location __asm__("DAT_004bd698");
extern void __cdecl reuse_entries_clear(int) __asm__("FUN_004837e2");
extern int __cdecl genblk(SdsCompilerBlockCandidate *first_block) __asm__("FUN_004479d4");
extern SdsCompilerBlockCandidate *unit_block __asm__("DAT_004bd670");
extern void __cdecl init_generation(struct SdsCompilerBlockCandidate *) __asm__("FUN_0040acd1");
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");
extern char has_inline_asm __asm__("DAT_004be87c");
extern int function_call_count __asm__("DAT_004bd674");
extern char shift_registers __asm__("DAT_004bd6a0");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int __cdecl exchange_unit_flag(char) __asm__("FUN_00454799");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_dofunc_no_barg[] __asm__("s_dofunc_-_no_barg_004a6c18");
extern unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00435880");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_interrupt_function_has_argu[] __asm__("s_interrupt_function_'%s'_has_argu_004a6c2c");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_interrupt_function_has_non[] __asm__("s_interrupt_function_'%s'_has_non-_004a6c54");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl put_export_line(char *Buffer) __asm__("FUN_00454c5e");
extern char opt_50_dialect __asm__("DAT_004be690");
extern char current_storage_class __asm__("DAT_004bdc14");
extern int cxx_function_record __asm__("DAT_004bdc18");
extern int __cdecl put_function_label(char *Buffer, int) __asm__("FUN_0041f1e9");
extern FILE *ccm1q_output_begin() __asm__("FUN_00418191");
extern int reset_spill_records() __asm__("FUN_00481450");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern char returns_plain_int __asm__("DAT_004bd691");
extern char returns_void __asm__("DAT_004bd690");
extern int return_in_memory __asm__("DAT_004bd68c");
extern SDSRuleCandidate *return_rule __asm__("DAT_004bd688");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern SdsNodeCandidate *__cdecl make_register_pointer_node(unsigned int register_id, SdsTypeHeaderCandidate *source) __asm__("FUN_00455588");
extern int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern void ccm_spill_all_temporaries() __asm__("FUN_004211db");
extern int bb_beg() __asm__("FUN_00407a5a");
extern int __cdecl add_entry_action(_DWORD *) __asm__("FUN_00407986");
extern int label_list __asm__("DAT_004be7e8");
extern int begin_function_scope() __asm__("FUN_0040ab24");
extern __int16 __cdecl push_scope_same(__int16) __asm__("FUN_0047b240");
extern _DWORD *__cdecl enter_block_scope(int) __asm__("FUN_0040ab60");
extern int parse_parameter_declarations() __asm__("FUN_00468b8e");
extern int frame_link_bytes __asm__("DAT_004bc480");
extern int formal_area_bias __asm__("DAT_004bc784");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int current_block_scope __asm__("DAT_004be878");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern SdsCompilerActionCandidate *add_nop() __asm__("FUN_00409b70");
extern SdsCompilerActionCandidate *add_param_convert() __asm__("FUN_0040835e");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_inconsistent_linkage_for[] __asm__("s_inconsistent_linkage_for_'%s'_004a5b48");
extern BOOL __cdecl cxx_linkage_differs(SdsNominalRecordCandidate *) __asm__("FUN_0042a033");
extern int __cdecl put_internal_label(unsigned int) __asm__("FUN_00454c89");
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_equ[] __asm__("s_EQU_004a6c88");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
extern char str_dofunc_no_barg2[] __asm__("s_dofunc_-_no_barg2_004a6c90");
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");
extern int __cdecl report_format2_0x1b(char *Format, int, int) __asm__("FUN_0048f7c0");
extern char str_without_prototype __asm__("DAT_004a1c00");
extern char str_definition_004a6cac[] __asm__("s_definition_004a6cac");
extern BOOL warning_enabled(int, char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern int cxx_class_depth[] __asm__("DAT_004bcc30");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char prototype_exempt_name[] __asm__("DAT_004a6ca4");
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042bce0");
extern char str_type_mismatch_on[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern char str_definition_004a6cc0[] __asm__("s_definition_004a6cc0");
extern char prototype_exempt_name_2[] __asm__("DAT_004a6cb8");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_function_definition_not_same_as_d[] __asm__("s_function_definition_not_same_as_d_004a6ccc");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int, int) __asm__("FUN_004304c4");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int token_position __asm__("DAT_004be4d4");
extern char labels_used __asm__("DAT_004bd6f8");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern _DWORD __cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern char str_argument_names_required_in_fu[] __asm__("s_%s_argument_names_required_in_fu_004a6cf8");
extern char str_dofunc_lsdtlist[] __asm__("s_dofunc_-_lsdtlist_004a6d2c");
extern int cxx_local_static_dtors __asm__("DAT_004bd6dc");
extern SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head) __asm__("FUN_0047ee0e");
extern int cxx_static_objects __asm__("DAT_004bd6a4");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern int cxx_static_initializers __asm__("DAT_004bc474");
extern int frame_temporary_bytes __asm__("DAT_004bd694");
extern int frame_object_bytes __asm__("DAT_004bd6bc");
extern long __cdecl phase_begin(const char *format, const char *name) __asm__("FUN_0041bb78");
extern char str_parsing_function[] __asm__("s_Parsing_Function_%s()_004a6d40");
extern char opt_65_phase_timing __asm__("DAT_004be6a5");
extern void cxx_member_initializers(void) __asm__("FUN_00425210");
extern int peek_token() __asm__("FUN_0041a8b7");
extern void cxx_finish_destructor_body(void) __asm__("FUN_0043afe9");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl bb_eret(SdsNodeCandidate *) __asm__("FUN_00409125");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_no_return_value_at_closing_brace[] __asm__("s_no_return_value_at_closing_brace_004a6d58");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char implicit_int_return_warning __asm__("DAT_004a2130");
extern char missing_return_warning __asm__("DAT_004a6b78");
extern _DWORD __cdecl return_memory_without_value(int) __asm__("FUN_00409352");
extern int current_block __asm__("DAT_004bd66c");
extern void __cdecl leave_block_scope(int) __asm__("FUN_0040ac04");
extern unsigned int __cdecl place_new_label(int) __asm__("FUN_00454de0");
extern char str_goto_label_was_not_defined[] __asm__("s_goto_label_'%s'_was_not_defined_004a6bf8");
extern int __cdecl define_label_here(int, int) __asm__("FUN_004148eb");
extern char opt_3d __asm__("DAT_004be67d");
extern char shift_registers_allowed __asm__("DAT_004ac108");
extern int phase_end(void) __asm__("FUN_0041bbae");
extern int clear_table_4b81d0() __asm__("FUN_0043d0ae");
extern char str_branch_folding[] __asm__("s_%s()_branch_folding_004a6d7c");
extern _DWORD __cdecl dump_blocks(SdsCompilerBlockCandidate *) __asm__("FUN_004720d0");
extern char opt_52_fold_dump __asm__("DAT_004be692");
extern int *__cdecl remove_tail_recursion(int *, int) __asm__("FUN_004415c0");
extern int __cdecl fold_branches(_DWORD *, int, int) __asm__("FUN_00441788");
extern int __cdecl split_calls(int *j) __asm__("FUN_00459663");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_function_004a6d94[] __asm__("s_==============_Function_%s()_===_004a6d94");
extern char str_finding_objects[] __asm__("s_%s()_finding_objects_004a6dc8");
extern int __cdecl find_objects(_DWORD *) __asm__("FUN_004635f9");
extern char str_local_subexpressions[] __asm__("s_%s()_local_subexpressions_004a6de0");
extern int __cdecl local_subexpressions(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00475cc0");
extern char str_lifetime_analysis[] __asm__("s_%s()_lifetime_analysis_004a6dfc");
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
extern char opt_51 __asm__("DAT_004be691");
extern int __cdecl analyze_flow(void *first_block) __asm__("FUN_004502b0");
extern int __cdecl assign_indexed_action_indexes(void *first_block) __asm__("FUN_00449a51");
extern int dump_definition_records(void) __asm__("FUN_00473476");
extern _DWORD __cdecl dump_scope_lives(SdsCompilerBlockCandidate *) __asm__("FUN_0047357d");
extern _DWORD __cdecl dump_scope_blocks(SdsCompilerBlockCandidate *) __asm__("FUN_00473ada");
extern _DWORD *__cdecl find_scopes(_DWORD *) __asm__("FUN_0046fb40");
extern int __cdecl refresh_loop_analysis(void *source_context) __asm__("FUN_0046157c");
extern char str_scrubbing_expressions[] __asm__("s_%s()_scrubbing_expressions_004a6e18");
extern int __cdecl scrub_expressions(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00468dff");
extern int __cdecl fold_expressions_all(int *, int, _DWORD *) __asm__("FUN_004431d0");
extern _DWORD __cdecl copy_definition_ranges(SdsCompilerBlockCandidate *) __asm__("FUN_004614d0");
extern char str_early_code_forced_a_frame_p[] __asm__("s_%s()_early_code_forced_a_frame_p_004a6e98");
extern char str_trying_frame_pointer_elimin[] __asm__("s_%s()_trying_frame_pointer_elimin_004a6e34");
extern char str_frame_pointer_elimination_n[] __asm__("s_%s()_frame_pointer_elimination_n_004a6e68");
extern char opt_26_frame_pointer_elimination __asm__("DAT_004be666");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern int stack_alignment __asm__("DAT_004bc810");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int frame_register __asm__("DAT_004bc7bc");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern char str_allocating_resources[] __asm__("s_%s()_allocating_resources_004a6ec4");
extern int __cdecl init_index_chunks(unsigned int, int, int) __asm__("FUN_00406440");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern void __cdecl opt_freq(void *phase_graph) __asm__("FUN_00401cb0");
extern char str_scrubbing_expressions_ii[] __asm__("s_%s()_scrubbing_expressions_II_004a6ee0");
extern int __cdecl postflag_collapse(int *) __asm__("FUN_00469bed");
extern char str_scrubbing_expressions_iii[] __asm__("s_%s()_scrubbing_expressions_III_004a6f00");
extern int check_post_pre() __asm__("FUN_00469946");
extern char str_generating_code[] __asm__("s_%s()_generating_code_004a6f20");
extern void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");
extern char str_dofunc_dirty_stack[] __asm__("s_dofunc:_dirty_stack_004a6f38");
extern int emitted_stack_pop_bytes __asm__("DAT_004bccd4");
extern int requested_stack_pop_bytes __asm__("DAT_004bccec");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern void __cdecl codexp(SdsRuleCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00421c63");
extern char str_extending_lives[] __asm__("s_%s()_Extending_lives_004a6f4c");
extern int extend_lives() __asm__("FUN_00451c6a");
extern char str_removing_lives[] __asm__("s_%s()_Removing_lives_004a6f64");
extern SdsSourceScopeOwnerCandidate *remove_lives() __asm__("FUN_0045312d");
extern int error_count __asm__("DAT_004b58c4");
extern char opt_32 __asm__("DAT_004be672");
extern char opt_5a __asm__("DAT_004be69a");
extern char str_shifting_registers[] __asm__("s_%s()_Shifting_registers_004a6f7c");
extern int register_shift_map[24] __asm__("DAT_004bd400");
extern char register_count __asm__("DAT_004ac10c");
extern int __cdecl shift_record_registers(SdsNominalRecordCandidate *record) __asm__("FUN_004477a3");
extern char str_unused_symbol_in_function[] __asm__("s_unused_symbol_'%s'_in_function_'_004a6ba0");
extern char str_unreachable_symbol_in_funct[] __asm__("s_unreachable_symbol_'%s'_in_funct_004a6bc8");
extern char opt_29 __asm__("DAT_004be669");
extern int *__cdecl frame_low_offset(int **, signed int) __asm__("FUN_0044762b");
extern int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *) __asm__("FUN_0042ffa2");
extern int __cdecl shift_register(int) __asm__("FUN_00447709");
extern int __cdecl absorb_open_spills(int, int stack_offset_10) __asm__("FUN_00481783");
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern int interrupt_saved_registers __asm__("DAT_004bc788");
extern int __cdecl endfrm(int, int, int, int) __asm__("FUN_0041f9d5");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern int __cdecl put_stmt_label_line(unsigned int) __asm__("FUN_00454ce9");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern char opt_6c __asm__("DAT_004be6ac");
extern int default_trailer_lines __asm__("DAT_004ae7d0");
extern char *trailer_line_text __asm__("PTR_DAT_004ae7cc");
extern char opt_6b __asm__("DAT_004be6ab");
extern int current_section __asm__("DAT_004bd604");
extern int final_output __asm__("DAT_004a26bc");
extern int __cdecl begin_frame(int) __asm__("FUN_0041f55c");
extern char str_code_peepholer[] __asm__("s_%s()_Code_peepholer_004a6f98");
extern int run_code_peepholer() __asm__("FUN_004181d6");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
extern void cxx_emit_local_static_dtors(void) __asm__("FUN_0043bb81");
char __cdecl dofunc(SdsTypeHeaderCandidate *declarator_type, int storage_class, int (__cdecl *parse_body)(int)) __asm__("FUN_00445424");

char __cdecl dofunc(SdsTypeHeaderCandidate *declarator_type, int storage_class, int (__cdecl *parse_body)(int))
{
  const char *static_label_text; // eax
  const char *linkage_label_text; // eax
  int return_type_class; // eax
  unsigned int previous_argument_count; // eax
  int argument_context_text; // eax
  int constructed_object; // eax
  SdsNodeCandidate *constructed_object_node; // eax
  SdsNodeCandidate *constructed_object_value; // eax
  int constructed_type_class; // eax
  SdsNodeCandidate *return_destination; // eax
  SdsNodeCandidate *return_copy; // eax
  int frame_entry_index; // eax
  int registers_entry_index; // eax
  SdsNodeCandidate *return_source; // [esp-4h] [ebp-104h]
  int negative_frame_size; // [esp-4h] [ebp-104h]
  int registers_word; // [esp-4h] [ebp-104h]
  const char *warning_argument_1; // [esp+0h] [ebp-100h]
  const char *warning_argument_2; // [esp+4h] [ebp-FCh]
  unsigned int unsaved_registers; // [esp+10h] [ebp-F0h]
  int trailer_lines; // [esp+34h] [ebp-CCh]
  int trailer_line; // [esp+38h] [ebp-C8h]
  SdsSourceScopeOwnerCandidate *scope_owner; // [esp+3Ch] [ebp-C4h]
  int frame_mode_bytes; // [esp+40h] [ebp-C0h]
  int fold_changes; // [esp+44h] [ebp-BCh] BYREF
  char saved_scope_lifetimes; // [esp+48h] [ebp-B8h]
  int warned_function_symbol; // [esp+4Ch] [ebp-B4h]
  int cxx_static_record; // [esp+50h] [ebp-B0h]
  int cxx_static_object; // [esp+54h] [ebp-ACh]
  int cxx_entry_index; // [esp+58h] [ebp-A8h]
  int cxx_static_chunk; // [esp+5Ch] [ebp-A4h]
  unsigned int previous_flags; // [esp+60h] [ebp-A0h]
  _BYTE *formal_records_or_unknown_00; // [esp+64h] [ebp-9Ch]
  char *saved_name; // [esp+68h] [ebp-98h]
  int argument_bytes; // [esp+6Ch] [ebp-94h]
  int *frame_locals; // [esp+70h] [ebp-90h]
  unsigned int linkage_symbol; // [esp+74h] [ebp-8Ch]
  char saved_frame_pointer_mode; // [esp+78h] [ebp-88h]
  int saved_bd604; // [esp+7Ch] [ebp-84h]
  char is_interrupt; // [esp+80h] [ebp-80h]
  int saved_frame_size; // [esp+84h] [ebp-7Ch]
  int saved_registers_taken; // [esp+88h] [ebp-78h]
  int saved_reserved_registers; // [esp+8Ch] [ebp-74h]
  int saved_function_dump; // [esp+90h] [ebp-70h]
  SdsFunctionDescriptorCandidate *previous_descriptor; // [esp+94h] [ebp-6Ch]
  SdsNodeCandidate *memory_mark; // [esp+98h] [ebp-68h] BYREF
  int saved_return_location; // [esp+9Ch] [ebp-64h]
  unsigned __int8 register_index; // [esp+A0h] [ebp-60h]
  int saved_return_label; // [esp+A4h] [ebp-5Ch]
  SdsTypeHeaderCandidate type_header; // [esp+A8h] [ebp-58h] BYREF
  SdsFunctionDescriptorCandidate *function_descriptor; // [esp+B0h] [ebp-50h]
  SdsCompilerBlockCandidate *first_block; // [esp+B4h] [ebp-4Ch]
  int argument_index; // [esp+B8h] [ebp-48h]
  _BYTE saved_return_type[20]; // [esp+BCh] [ebp-44h] BYREF
  int saved_function_symbol; // [esp+D0h] [ebp-30h]
  SdsNominalRecordCandidate *current_record; // [esp+D4h] [ebp-2Ch]
  int exit_block; // [esp+D8h] [ebp-28h]
  int saved_be874; // [esp+DCh] [ebp-24h]
  int formal_area_end; // [esp+E0h] [ebp-20h] BYREF
  SdsNodeCandidate *return_pointer_node; // [esp+E4h] [ebp-1Ch]
  BOOL needs_frame_link; // [esp+E8h] [ebp-18h]
  SdsNominalRecordCandidate *cursor; // [esp+ECh] [ebp-14h] BYREF
  int formal_offset; // [esp+F0h] [ebp-10h]
  int label; // [esp+F4h] [ebp-Ch]
  _DWORD *saved_be880; // [esp+F8h] [ebp-8h]
  int scopes_found_early; // [esp+FCh] [ebp-4h]

  linkage_symbol = 0;
  saved_function_dump = opt_5b_function_dump;
  saved_frame_size = allocation_size;
  saved_registers_taken = registers_taken;
  saved_function_symbol = current_function_symbol;
  saved_return_label = return_label;
  saved_reserved_registers = reserved_registers;
  saved_frame_pointer_mode = frame_pointer_mode;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  ccm_adjusted_negative_constant = 0;
  temporaries_closed = 0;
  return_label = 0;
  registers_taken = reserved_registers;
  allocation_size = 0;
  frame_pointer_mode = 0;
  qmemcpy(saved_return_type, &return_type, sizeof(saved_return_type));
  saved_be880 = function_block_scope;
  saved_return_location = return_location;
  reuse_entries_clear(1);
  genblk(unit_block);
  init_generation(unit_block);
  reset_counter_once(1);
  has_inline_asm = 0;
  function_call_count = 0;
  shift_registers = 0;
  node_allocate(&memory_mark);
  is_interrupt = exchange_unit_flag(0);
  scratch_registers_used = 0;
  if ( storage_class == 77 )
    storage_class = 0;
  copy_type_derivations(declarator_type, (int)&function_type, 2);
  function_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_dofunc_no_barg);
  unmark_parameters(&function_type);
  ccm_header_base_step(&function_type, &return_type);
  if ( is_interrupt )
  {
    formal_records_or_unknown_00 = function_descriptor->formal_records_or_unknown_00;
    if ( !formal_records_or_unknown_00 || formal_records_or_unknown_00[20] != 115 )
    {
      report_format_0x12(str_interrupt_function_has_argu, (int)&identifier_text);
      is_interrupt = 0;
    }
    if ( !header_is_void(&return_type) )
    {
      report_format_0x12(str_interrupt_function_has_non, (int)&identifier_text);
      is_interrupt = 0;
    }
  }
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  select_section(0);
  saved_name = backend_save_operand_text(&identifier_text);
  if ( storage_class == 66 )
  {
    static_label_text = gensym(*(_DWORD *)(current_function_symbol + 12));
    lib_strcpy(&identifier_text, static_label_text);
  }
  else if ( opt_50_dialect && (current_storage_class || cxx_function_record) )
  {
    cursor = find_symbol_of_type(4u, declarator_type);
    if ( cursor && types_assignable(declarator_type, &cursor->type_header_18.kind_qualifiers, 1) )
      linkage_symbol = *nominal_record_label_slot(cursor);
    if ( !linkage_symbol )
      linkage_symbol = ccm_new_internal_name_id();
    linkage_label_text = gensym(linkage_symbol);
    lib_strcpy(&identifier_text, linkage_label_text);
  }
  else if ( storage_class != 89 )
  {
    put_export_line(&identifier_text);
  }
  put_function_label(&identifier_text, is_interrupt);
  select_section(0);
  ccm1q_output_begin();
  reset_spill_records();
  ccm_header_base_step(&function_type, &return_type);
  if ( backend_type_class(&return_type) == 19 && !sizeof_units(&return_type) )
  {
    return_type.derivation_count = 0;
    return_type.kind_qualifiers = 4;
  }
  returns_plain_int = 0;
  returns_void = header_is_void(&return_type);
  if ( !return_type.derivation_count && (return_type.kind_qualifiers & 0xEF) == 4 )
    returns_plain_int = 1;
  return_in_memory = 0;
  if ( !returns_void )
  {
    return_type_class = backend_type_class(&return_type);
    return_rule = (SDSRuleCandidate *)backend_select_result_rule(return_type_class, &return_in_memory);
    if ( return_in_memory )
    {
      return_location = (int)make_register_pointer_node(return_rule->opcode_dependent_aux, &return_type);
      tmpreg((SdsRuleCandidate *)return_rule, 0);
      frame_pointer_mode = 3;
      codegen_expression_root = (SdsTypeHeaderCandidate *)return_location;
      ccm_spill_all_temporaries();
    }
  }
  first_block = (SdsCompilerBlockCandidate *)bb_beg();
  add_entry_action(first_block);
  label_list = 0;
  begin_function_scope();
  push_scope_same(function_descriptor->unknown_parameter_state_10);
  enter_block_scope(0);
  if ( storage_class != 66 )
    parse_parameter_declarations();
  formal_area_end = frame_link_bytes + formal_area_bias;
  for ( cursor = (SdsNominalRecordCandidate *)function_descriptor; ; *(_DWORD *)&cursor->flags_04 = formal_offset )
  {
    current_record = *next_parameter_record(&cursor, &cursor);
    if ( current_record->record_class_14 == 115 )
      break;
    current_record = cursor;
    cursor->declaration_block_scope_2c = current_block_scope;
    if ( !current_record->type_header_18.kind_qualifiers )
      current_record->type_header_18.kind_qualifiers = 4;
    copy_words8(&type_header, &current_record->type_header_18.kind_qualifiers);
    formal_offset = allocate_member_offset(&formal_area_end, &type_header, 3, (void **)&cursor);
    current_record = cursor;
    if ( formal_offset >= 0 )
    {
      add_nop();
    }
    else
    {
      formal_offset = -formal_offset;
      add_param_convert();
    }
    current_record = cursor;
  }
  argument_bytes = formal_area_end - (frame_link_bytes + formal_area_bias);
  advance_counter();
  ccm_restore_diagnostic_text(&identifier_text, saved_name);
  cursor = find_symbol_of_type(4u, declarator_type);
  if ( cursor )
  {
    current_record = cursor;
    if ( cursor->record_class_14 == 1 )
    {
      if ( opt_50_dialect && (storage_class == 89 && (current_record->flags_08 & 1) == 0 || cxx_linkage_differs((SdsNominalRecordCandidate *)cursor)) )
        report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
      copy_words8(&type_header, &current_record->type_header_18.kind_qualifiers);
      if ( types_assignable(&type_header, &function_type, (opt_50_dialect != 0) | 0x40) )
      {
        if ( opt_50_dialect && linkage_symbol && *nominal_record_label_slot(cursor) != linkage_symbol )
        {
          if ( *nominal_record_label_slot(cursor) )
            put_internal_label(*nominal_record_label_slot(cursor));
          else
            put_label(cursor->name_prefix_30);
          lib_fputs(str_equ, asm_output);
          put_internal_label_line(linkage_symbol);
        }
        previous_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&type_header);
        if ( !previous_descriptor )
          ccm_template_error(str_dofunc_no_barg2);
        if ( ((function_descriptor->flags_and_argument_count_04 & 2 ^ (unsigned __int8)previous_descriptor->flags_and_argument_count_04) & 2) != 0 )
        {
          function_descriptor->flags_and_argument_count_04 &= 0x80000001;
          previous_flags = previous_descriptor->flags_and_argument_count_04 & 0x7FFFFFFE;
          function_descriptor->flags_and_argument_count_04 |= previous_flags;
        }
        else if ( descriptor_count_applies(previous_descriptor->flags_and_argument_count_04) )
        {
          previous_argument_count = descriptor_argument_count(previous_descriptor);
          ccm_set_descriptor_count(function_descriptor, previous_argument_count, &identifier_text, 1);
        }
        if ( warning_enabled(opt_19, &str_without_prototype)
          && (!opt_50_dialect || !LOWORD(cxx_class_depth[0]))
          && (previous_descriptor->flags_and_argument_count_04 & 1) == 0
          && lib_strcmp(&identifier_text, prototype_exempt_name) )
        {
          report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_004a6cac);
        }
        if ( (previous_descriptor->flags_and_argument_count_04 & 1) != 0 )
          function_descriptor->flags_and_argument_count_04 |= 1u;
        current_record = cursor;
        cursor->record_class_14 = 8;
        current_record->flags_08 &= ~0x20u;
        current_record->flags_08 |= 9u;
        if ( opt_50_dialect )
          current_record->name_prefix_30[0] = 0;
      }
      else
      {
        if ( opt_50_dialect )
        {
LABEL_54:
          cxx_report_overload_mismatch(&function_type, &type_header);
          goto LABEL_97;
        }
        report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
      }
    }
    else
    {
      if ( !opt_50_dialect )
        goto LABEL_87;
      if ( current_record->record_class_14 == 16 || current_record->record_class_14 == 8 )
      {
        if ( header_is_function(&current_record->type_header_18) )
        {
          copy_words8(&type_header, &current_record->type_header_18.kind_qualifiers);
          if ( !types_assignable(&function_type, &type_header, 1) )
            goto LABEL_54;
        }
      }
      if ( cursor->record_class_14 == 8 && header_is_function(&cursor->type_header_18) )
        cursor->name_prefix_30[0] = 0;
      else
LABEL_87:
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }
  else if ( storage_class != 66
         && storage_class != 89
         && (!opt_50_dialect || !LOWORD(cxx_class_depth[0]))
         && warning_enabled(opt_19, &str_without_prototype)
         && lib_strcmp(&identifier_text, prototype_exempt_name_2) )
  {
    report_format2_0x1b(&str_without_prototype, (int)&identifier_text, (int)str_definition_004a6cc0);
  }
LABEL_97:
  if ( cxx_function_record )
  {
    if ( cxx_compare_function_types(declarator_type, (SdsTypeHeaderCandidate *)(cxx_function_record + 24), 0, 0) )
      ccm_raw_template_message(str_function_definition_not_same_as_d);
    else
      copy_words8((_DWORD *)(cxx_function_record + 24), declarator_type);
  }
  if ( (function_descriptor->flags_and_argument_count_04 & 2) == 0 )
    argument_bytes = 0;
  ccm_set_descriptor_count(function_descriptor, argument_bytes, &identifier_text, 1);
  if ( (function_descriptor->flags_and_argument_count_04 & 2) == 0 )
    argument_bytes = 0;
  if ( storage_class != 66 )
  {
    current_record = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(&current_function_symbol, &identifier_text, 16, 1);
    if ( storage_class == 89 )
      current_record->flags_08 |= 1u;
    copy_words8(&current_record->type_header_18.kind_qualifiers, &function_type);
    if ( opt_50_dialect
      && cursor
      && cursor->record_class_14 == 8
      && header_is_function(&cursor->type_header_18)
      && cursor->saved_token_position_12 )
    {
      current_record->saved_token_position_12 = cursor->saved_token_position_12;
    }
    else
    {
      current_record->saved_token_position_12 = token_position;
      labels_used = 1;
    }
    if ( opt_50_dialect && cursor && cursor->declared_linkage_15 != 1 )
      current_record->declared_linkage_15 = cursor->declared_linkage_15;
    ccm_install_internal_symbol(current_function_symbol, function_descriptor->unknown_parameter_state_10);
    if ( linkage_symbol )
      *(_DWORD *)(current_function_symbol + 12) = linkage_symbol;
  }
  saved_be874 = diagnostic_function_symbol;
  diagnostic_function_symbol = current_function_symbol;
  if ( !opt_50_dialect )
  {
    cursor = (SdsNominalRecordCandidate *)function_descriptor;
    for ( argument_index = 1; ; ++argument_index )
    {
      current_record = *next_parameter_record(&cursor, &cursor);
      if ( current_record->record_class_14 == 115 )
        break;
      if ( !current_record->name_prefix_30[0] )
      {
        argument_context_text = diagnostic_context_text(argument_index);
        report_error_with_text(str_argument_names_required_in_fu, argument_context_text);
      }
    }
  }
  diagnostic_function_symbol = saved_be874;
  if ( opt_50_dialect && !saved_function_symbol )
  {
    if ( cxx_local_static_dtors )
      ccm_template_error(str_dofunc_lsdtlist);
    if ( cxx_static_objects )
    {
      cxx_emit_pending_static_objects((SdsNameListBlock **)&cxx_static_objects);
      for ( cxx_static_chunk = cxx_static_objects; cxx_static_chunk; cxx_static_chunk = *(_DWORD *)cxx_static_chunk )
      {
        for ( cxx_entry_index = 0; *(__int16 *)(cxx_static_chunk + 4) > cxx_entry_index; ++cxx_entry_index )
        {
          cxx_static_object = *(_DWORD *)(cxx_static_chunk + 4 * cxx_entry_index + 8);
          cxx_static_record = cxx_static_object;
          if ( *(_BYTE *)(cxx_static_object + 20) == 116 || *(_BYTE *)(cxx_static_record + 20) == 118 )
            append_symbol_to_block_list((SdsNominalRecordCandidate *)cxx_static_object, (SdsNameListBlock **)&cxx_static_initializers);
        }
      }
      cxx_static_objects = 0;
    }
  }
  frame_temporary_bytes = 0;
  frame_object_bytes = 0;
  if ( opt_65_phase_timing )
    phase_begin(str_parsing_function, (const char *)current_function_symbol + 48);
  push_scope_same(function_descriptor->unknown_parameter_state_10);
  if ( opt_50_dialect && (peek_token() == 43 || cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 4) != 0) )
    cxx_member_initializers();
  if ( (parse_body(16) & 0x40) == 0 )
  {
    if ( returns_void )
    {
      if ( opt_50_dialect && cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 8) != 0 )
        cxx_finish_destructor_body();
    }
    else
    {
      warned_function_symbol = current_function_symbol;
      if ( opt_50_dialect )
      {
        if ( cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 4) != 0 )
        {
          constructed_object = cxx_this_symbol();
          constructed_object_node = make_variable_node(constructed_object);
          constructed_object_value = make_indirection(constructed_object_node);
          bb_eret(constructed_object_value);
        }
        else
        {
          report_message_0x12(str_no_return_value_at_closing_brace);
        }
      }
      else if ( returns_plain_int && warning_enabled(opt_19, &implicit_int_return_warning) )
      {
        report_warning_with_text(&implicit_int_return_warning, warned_function_symbol + 48);
      }
      else if ( warning_enabled(opt_19, &missing_return_warning) )
      {
        report_warning_with_text(&missing_return_warning, warned_function_symbol + 48);
      }
    }
    if ( return_in_memory )
      return_memory_without_value(current_block);
  }
  if ( opt_50_dialect && cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 4) != 0 )
  {
    returns_void = 0;
    cursor = (SdsNominalRecordCandidate *)cxx_this_symbol();
    constructed_type_class = backend_type_class(&cursor->type_header_18);
    return_rule = (SDSRuleCandidate *)backend_select_result_rule(constructed_type_class, &return_in_memory);
  }
  advance_counter();
  leave_block_scope(0);
  exit_block = bb_beg();
  if ( storage_class != 66 )
    return_label = place_new_label(17);
  for ( label = label_list; label; label = *(_DWORD *)label )
  {
    if ( *(_BYTE *)(label + 8) == 2 )
    {
      report_error_with_text(str_goto_label_was_not_defined, *(_DWORD *)(label + 4));
      define_label_here(label, 0);
    }
  }
  shift_registers = opt_3d && shift_registers_allowed && !function_call_count && !has_inline_asm && !is_interrupt;
  if ( opt_65_phase_timing )
    phase_end();
  clear_table_4b81d0();
  if ( opt_65_phase_timing )
    phase_begin(str_branch_folding, (const char *)current_function_symbol + 48);
  if ( opt_52_fold_dump )
    dump_blocks(first_block);
  remove_tail_recursion((int *)first_block, exit_block);
  if ( opt_52_fold_dump )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches(first_block, 0, 1);
  split_calls((int *)first_block);
  if ( opt_52_fold_dump )
    dump_blocks(first_block);
  tail_merged_flag = 0;
  fold_branches(first_block, 0, 1);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
  {
    lib_printf(str_function_004a6d94, (const char *)(current_function_symbol + 48));
    dump_blocks(first_block);
  }
  if ( opt_65_phase_timing )
    phase_begin(str_finding_objects, (const char *)current_function_symbol + 48);
  frame_object_bytes += find_objects(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_65_phase_timing )
    phase_begin(str_local_subexpressions, (const char *)current_function_symbol + 48);
  local_subexpressions(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  temporaries_closed = 1;
  if ( opt_65_phase_timing )
    lib_printf(str_lifetime_analysis, (const char *)(current_function_symbol + 48));
  saved_scope_lifetimes = opt_30_scope_lifetimes;
  if ( opt_51 && has_inline_asm )
    opt_30_scope_lifetimes = 0;
  if ( opt_30_scope_lifetimes )
  {
    scopes_found_early = 0;
    analyze_flow(first_block);
  }
  else
  {
    scopes_found_early = 1;
    assign_indexed_action_indexes(first_block);
    if ( opt_5b_function_dump )
    {
      dump_definition_records();
      dump_scope_lives(first_block);
      dump_scope_blocks(first_block);
    }
    find_scopes(first_block);
    refresh_loop_analysis(first_block);
    if ( opt_5b_function_dump )
      dump_blocks(first_block);
    if ( opt_65_phase_timing )
      phase_begin(str_scrubbing_expressions, (const char *)current_function_symbol + 48);
    scrub_expressions(first_block);
    fold_expressions_all((int *)first_block, 0, &fold_changes);
    copy_definition_ranges(first_block);
    if ( opt_65_phase_timing )
      phase_end();
    if ( opt_5b_function_dump )
      dump_blocks(first_block);
  }
  opt_30_scope_lifetimes = saved_scope_lifetimes;
  if ( frame_pointer_mode )
  {
    if ( opt_5b_function_dump )
      lib_printf(str_early_code_forced_a_frame_p, (const char *)(current_function_symbol + 48));
  }
  else if ( (opt_26_frame_pointer_elimination || storage_class == 66 && (*(_BYTE *)(current_function_symbol + 9) & 0x40) != 0)
         && ccm_internal_stack_adjustment
         && (frame_mode_bytes = formal_area_end + frame_temporary_bytes + stack_alignment + frame_object_bytes, frame_mode_bytes < 0x8000) )
  {
    if ( frame_mode_bytes < 128 )
      frame_pointer_mode = 1;
    else
      frame_pointer_mode = 2;
    if ( opt_5b_function_dump )
      lib_printf(str_trying_frame_pointer_elimin, (const char *)(current_function_symbol + 48), frame_pointer_mode == 1 ? 8 : 16);
  }
  else
  {
    frame_pointer_mode = 3;
    if ( opt_5b_function_dump )
      lib_printf(str_frame_pointer_elimination_n, (const char *)(current_function_symbol + 48));
  }
  if ( frame_pointer_mode != 3 )
  {
    registers_taken &= ~register_masks[frame_register];
    reserved_registers &= ~register_masks[frame_register];
    if ( is_interrupt )
      *(_DWORD *)(current_function_symbol + 8) |= 0x20000000u;
    *(_DWORD *)(current_function_symbol + 8) |= 0x100000u;
    *(_DWORD *)function_descriptor->unknown_08 |= 0x100000u;
    cursor = (SdsNominalRecordCandidate *)function_descriptor;
    while ( 1 )
    {
      current_record = *next_parameter_record(&cursor, &cursor);
      if ( current_record->record_class_14 == 115 )
        break;
      *(_DWORD *)&current_record->flags_04 -= frame_link_bytes;
    }
    for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list_00 )
    {
      if ( scope_owner->membership_index_20 != -1 )
      {
        cursor = (SdsNominalRecordCandidate *)scope_owner->source_analysis_or_payload_24;
        if ( cursor )
        {
          if ( (cursor->flags_08 & 0x200) != 0 )
            scope_owner->guarded_source_value_44 -= frame_link_bytes;
        }
      }
    }
  }
  if ( opt_65_phase_timing )
    phase_begin(str_allocating_resources, (const char *)current_function_symbol + 48);
  if ( !scopes_found_early )
    find_scopes(first_block);
  init_index_chunks(statement_count, registers_taken, allocation_size);
  opt_freq(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
    dump_blocks(first_block);
  if ( opt_65_phase_timing )
    phase_begin(str_scrubbing_expressions_ii, (const char *)current_function_symbol + 48);
  postflag_collapse((int *)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_65_phase_timing )
    phase_begin(str_scrubbing_expressions_iii, (const char *)current_function_symbol + 48);
  check_post_pre();
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
    dump_blocks(first_block);
  if ( opt_65_phase_timing )
    phase_begin(str_generating_code, (const char *)current_function_symbol + 48);
  backend_begin_saved_codegen_context();
  genblk(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( emitted_stack_pop_bytes != requested_stack_pop_bytes )
    ccm_template_error(str_dofunc_dirty_stack);
  if ( return_in_memory && !opt_50_dialect )
  {
    return_pointer_node = make_register_pointer_node(return_rule->opcode_dependent_aux, &return_type);
    tmpreg((SdsRuleCandidate *)return_rule, 0);
    return_source = make_indirection(return_pointer_node);
    return_destination = make_indirection((SdsNodeCandidate *)return_location);
    return_copy = make_assignment(51, return_destination, return_source);
    codexp(nullptr, &return_copy->type_header);
  }
  if ( !error_count && opt_30_scope_lifetimes && opt_32 && !opt_5a )
  {
    if ( opt_65_phase_timing )
      phase_begin(str_extending_lives, (const char *)current_function_symbol + 48);
    extend_lives();
    if ( opt_65_phase_timing )
      phase_end();
    if ( opt_65_phase_timing )
      phase_begin(str_removing_lives, (const char *)current_function_symbol + 48);
    remove_lives();
    if ( opt_65_phase_timing )
      phase_end();
  }
  if ( opt_65_phase_timing )
    phase_begin(str_shifting_registers, (const char *)current_function_symbol + 48);
  for ( register_index = 0; register_index < (int)(unsigned __int8)register_count; ++register_index )
    register_shift_map[register_index] = register_index;
  cursor = (SdsNominalRecordCandidate *)function_descriptor;
  while ( 1 )
  {
    current_record = *next_parameter_record(&cursor, &cursor);
    if ( current_record->record_class_14 == 115 )
      break;
    if ( shift_registers && (current_record->record_class_14 == 97 || current_record->record_class_14 == 102) )
      shift_record_registers(cursor);
  }
  frame_locals = nullptr;
  for ( cursor = (SdsNominalRecordCandidate *)current_function_symbol; cursor; cursor = cursor->next )
  {
    current_record = cursor;
    if ( cursor->record_class_14 == 114 )
    {
      do
        current_record = *next_parameter_record(&cursor, &cursor);
      while ( current_record->record_class_14 != 115 );
    }
    else if ( current_record->record_class_14 == 96 || current_record->record_class_14 == 97 || current_record->record_class_14 == 102 )
    {
      if ( warning_enabled(opt_19, str_unused_symbol_in_function, warning_argument_1, warning_argument_2) && (current_record->flags_08 & 0x40000A) == 0 )
        report_format2_0x1b(str_unused_symbol_in_function, (int)current_record->name_prefix_30, current_function_symbol + 48);
      if ( opt_29
        && warning_enabled(opt_19, str_unreachable_symbol_in_funct, warning_argument_1, warning_argument_2)
        && (current_record->flags_08 & 2) != 0
        && (current_record->flags_08 & 0xC00000) == 0 )
      {
        report_format2_0x1b(str_unreachable_symbol_in_funct, (int)current_record->name_prefix_30, current_function_symbol + 48);
      }
      frame_locals = frame_low_offset((int **)cursor, (signed int)frame_locals);
      current_record = cursor;
      if ( shift_registers && (current_record->record_class_14 == 97 || current_record->record_class_14 == 102) )
        shift_record_registers(cursor);
      if ( opt_50_dialect && cxx_static_objects )
        unlink_internal_symbol_from_hash(cursor);
    }
  }
  if ( shift_registers )
  {
    for ( register_index = 0; register_index < (int)(unsigned __int8)register_count; ++register_index )
    {
      if ( (~reserved_registers & registers_taken & register_masks[register_index]) == register_masks[register_index]
        && register_shift_map[register_index] == register_index )
      {
        shift_register(register_index);
      }
    }
  }
  if ( opt_65_phase_timing )
    phase_end();
  for ( allocation_size = absorb_open_spills(allocation_size, (int)frame_locals); (-allocation_size & (stack_alignment - 1)) != 0; --allocation_size )
    ;
  needs_frame_link = !opt_26_frame_pointer_elimination && (storage_class != 66 || (*(_BYTE *)(current_function_symbol + 9) & 0x40) == 0)
     || frame_pointer_mode == 3 && (frame_link_bytes + formal_area_bias != formal_area_end || allocation_size);
  negative_frame_size = -allocation_size;
  frame_entry_index = derivation_entry_count(&function_type);
  set_derivation((int)&function_type, frame_entry_index, 0, negative_frame_size);
  if ( is_interrupt )
    unsaved_registers = scratch_registers & ~interrupt_saved_registers;
  else
    unsaved_registers = scratch_registers;
  registers_taken = ~(unsaved_registers | reserved_registers)
                                       & (scratch_registers_used | registers_taken);
  registers_word = registers_taken | (!needs_frame_link ? 0x40000000 : 0);
  registers_entry_index = derivation_entry_count(&function_type);
  set_derivation((int)&function_type, registers_entry_index + 1, 0, registers_word);
  select_section(0);
  if ( returns_void || return_in_memory )
    endfrm(needs_frame_link, is_interrupt, argument_bytes, -1);
  else
    endfrm(needs_frame_link, is_interrupt, argument_bytes, return_rule->opcode_dependent_aux);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  if ( storage_class != 66 && *(_DWORD *)(return_label + 12) )
  {
    select_section(0);
    put_stmt_label_line(*(_DWORD *)(return_label + 12) + 1);
  }
  check_output_stream((int)asm_output);
  temporaries_closed = 0;
  if ( opt_6b )
  {
    if ( opt_6c )
      trailer_lines = opt_6c;
    else
      trailer_lines = default_trailer_lines;
    select_section(0);
    for ( trailer_line = 0; trailer_lines > trailer_line; ++trailer_line )
    {
      lib_fputs(trailer_line_text, asm_output);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(10, asm_output);
      else
        *asm_output->_ptr++ = 10;
    }
    check_output_stream((int)asm_output);
  }
  saved_bd604 = current_section;
  current_section = 0;
  asm_output = (FILE *)final_output;
  begin_frame(needs_frame_link);
  select_section(0);
  if ( opt_65_phase_timing )
    phase_begin(str_code_peepholer, (const char *)current_function_symbol + 48);
  run_code_peepholer();
  if ( opt_65_phase_timing )
    phase_end();
  current_section = saved_bd604;
  frame_pointer_mode = saved_frame_pointer_mode;
  reserved_registers = saved_reserved_registers;
  tail_merged_flag = 0;
  stack_directive_emitted = 0;
  init_generation(first_block);
  if ( opt_50_dialect && !saved_function_symbol && cxx_static_objects )
  {
    cxx_emit_pending_static_objects((SdsNameListBlock **)&cxx_static_objects);
    cxx_static_objects = 0;
  }
  vfree((char *)node_pool, (unsigned int)memory_mark);
  if ( opt_50_dialect && !saved_function_symbol && cxx_local_static_dtors )
  {
    cxx_emit_local_static_dtors();
    cxx_local_static_dtors = 0;
  }
  return_label = saved_return_label;
  current_function_symbol = saved_function_symbol;
  return_location = saved_return_location;
  qmemcpy(&return_type, saved_return_type, 0x14u);
  function_block_scope = saved_be880;
  allocation_size = saved_frame_size;
  registers_taken = saved_registers_taken;
  opt_5b_function_dump = saved_function_dump;
  return saved_function_dump;
}
