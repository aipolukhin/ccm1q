/* 004479d4 genblk (BINARY_TAG: string genblk) */
#include "ccm1q_raw.h"
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern _UNKNOWN *a6_offset_forms __asm__("PTR_DAT_004ae7d8");
extern _UNKNOWN *a7_offset_forms __asm__("PTR_DAT_004ae7f8");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_using_fp_and_notreg_inconsistent_004a6fb0[] __asm__("s_using_fp_and_notreg_inconsistent_004a6fb0");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int frame_register __asm__("DAT_004bc7bc");
extern int reserved_registers __asm__("DAT_004bc47c");
extern int last_statement_symbol __asm__("DAT_004bd608");
extern char genblk_cleared_flag __asm__("DAT_004b85e0");
extern _DWORD __cdecl dump_blocks(SdsCompilerBlockCandidate *) __asm__("FUN_004720d0");
extern char opt_38 __asm__("DAT_004be678");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
extern char opt_32 __asm__("DAT_004be672");
extern void __cdecl mark_label_awaiting_code(int) __asm__("FUN_0044926d");
extern BOOL __cdecl debug_line_wanted(int) __asm__("FUN_0047b536");
extern char str_gen_cnvt_local[] __asm__("s_gen_-_cnvt/local_004a6fd8");
extern char str_unknown_action_4[] __asm__("s_unknown_action_-_4_004a6fec");
extern char str_gen_svstk_head[] __asm__("s_gen:_svstk_head_004a7000");
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern int registers_taken __asm__("DAT_004bdc24");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl restore_reuse_list(SdsCacheSnapshotWrapperCandidate *snapshot) __asm__("FUN_00483673");
extern void __cdecl reuse_entries_clear(int) __asm__("FUN_004837e2");
extern int __cdecl block_count_expected(SdsCompilerBlockCandidate *block) __asm__("FUN_0040a2b2");
extern unsigned int __cdecl emit_pending_label(unsigned int, unsigned int, int) __asm__("FUN_004478f9");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int put_stk_directive() __asm__("FUN_0041f785");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern char str_using_fp_and_notreg_inconsistent_004a7010[] __asm__("s_using_fp_and_notreg_inconsistent_004a7010");
extern __int64 __cdecl get_ian_asn(void *source_context) __asm__("FUN_00406540");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
extern void __cdecl codexp(SdsRuleCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00421c63");
extern __int64 __cdecl record_statement_allocation(__int64 context_pair, void *source_context, unsigned int previous_committed_mask) __asm__("FUN_0044928c");
extern SdsNodeCandidate *__cdecl backend_clone_expression_form(SdsNodeCandidate *a1, int a2) __asm__("FUN_004215d8");
extern char str_gen_unknown_action[] __asm__("s_gen:_unknown_action_004a7038");
extern char str_gen_bad_exp2[] __asm__("s_gen:_bad_exp2_004a704c");
extern char *__cdecl ccm_register_text(unsigned __int8) __asm__("FUN_00466793");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_temp[] __asm__("s_%c_;_%s_<-_(temp_%d)_=_004a705c");
extern char shift_registers __asm__("DAT_004bd6a0");
extern void __cdecl print_expression_tree(FILE *Stream, int) __asm__("FUN_00471413");
extern char str_loading[] __asm__("s_(Loading)_004a7078");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern unsigned int __cdecl ccm_bind_special_temporary(int, SdsTypeHeaderCandidate *) __asm__("FUN_004842ba");
extern int __cdecl genasm(int *, unsigned int event_index) __asm__("FUN_00405f4c");
extern int current_section __asm__("DAT_004bd604");
extern int tail_merged_flag __asm__("DAT_004bc818");
extern int __cdecl set_statement_position(int) __asm__("FUN_00447959");
extern int __cdecl open_source_listing(char *FileName) __asm__("FUN_00419702");
extern _DWORD *push_source_listing() __asm__("FUN_0041963c");
extern void pop_source_listing() __asm__("FUN_004196b3");
extern void __cdecl copy_source_lines(unsigned int) __asm__("FUN_00419464");
extern char str_empty_004a70ac[] __asm__("s_%c_;_%s_<-_%s_004a70ac");
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern char str_empty_004a70c0[] __asm__("s_;_%s-%s%s_<-_%s_004a70c0");
extern char str_empty_004a70d8[] __asm__("s_;_%s%s%s_<-_%s_004a70d8");
extern char str_unused[] __asm__("s_;_unused_<-_%s_004a7098");
extern char str_dead[] __asm__("s_;_dead_<-_%s_004a7084");
extern char str_gen_bad_baat[] __asm__("s_gen_-_bad_BAAT_004a70ec");
extern int __cdecl put_internal_label(unsigned int) __asm__("FUN_00454c89");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *align_directive_text __asm__("PTR_s_ALIGN_004ae7ac");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char str_012345678_004a7144[] __asm__("s_012345678_004a7144");
extern char str_012345678_004a7138[] __asm__("s_012345678_004a7138");
extern int __cdecl put_data_directive(int) __asm__("FUN_0043e2d0");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern FILE *__cdecl emit_data_word(int, unsigned int, int) __asm__("FUN_00449bc0");
extern void __cdecl emit_float_constant(int section, unsigned int *words, int width) __asm__("FUN_00449c4e");
extern _DWORD __cdecl emit_bit_field_fill(unsigned int) __asm__("FUN_004550e5");
extern int __cdecl put_data_line(char *Buffer, int) __asm__("FUN_0041f1b0");
extern int __cdecl emit_labelled_block(char *Buffer, int, signed int) __asm__("FUN_00454fa5");
extern int __cdecl put_export_line(char *Buffer) __asm__("FUN_00454c5e");
extern char str_empty_004a70fc[] __asm__("s_;_%s%s%s_<-_%s_004a70fc");
extern char str_empty_004a7110[] __asm__("s_%c_;_%s_<-_%s_004a7110");
extern char str_empty_004a7124[] __asm__("s_;_%s%s%s_<-_%s_004a7124");
extern int *__cdecl allocate_block16_pool(int *) __asm__("FUN_00429f07");
extern int pending_stack_pop_bytes __asm__("DAT_004bcce0");
extern int stack_pop_region_begin __asm__("DAT_004bcce4");
extern int stack_pop_region_end __asm__("DAT_004bcce8");
extern void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");
extern void backend_end_saved_codegen_context() __asm__("FUN_00474a6b");
extern char str_gen_svstk_head_empty[] __asm__("s_gen:_svstk_head_empty_004a7150");
extern char str_gen_bad_action[] __asm__("s_gen_-_bad_action_004a7168");
extern char str_using_fp_and_notreg_inconsistent_004a717c[] __asm__("s_using_fp_and_notreg_inconsistent_004a717c");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char jump_comment_none[4] __asm__("DAT_004a71a4");
extern void __cdecl emit_folded_exit(int, SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_004500de");
extern char folded_exit_comment_none[4] __asm__("DAT_004a71a8");
extern void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern char branch_comment_none[4] __asm__("DAT_004a71ac");
extern SdsCacheSnapshotWrapperCandidate *__cdecl save_reuse_list() __asm__("FUN_004834a0");
extern SDSRuleCandidate *return_rule __asm__("DAT_004bd688");
extern char str_gen_bad_fold_closesym[] __asm__("s_gen_-_bad_fold_closesym_004a71c8");
extern char str_return[] __asm__("s_;_return_004a71e0");
extern void __cdecl emit_switch(int, int) __asm__("FUN_004784a2");

/* A kind-5 block has a case-set pointer at +0x34 beyond its common prefix.
 * 00409379 stores it. The first entry provides the internal label symbol. */
typedef struct SdsSwitchBlock {
  SdsCompilerBlockCandidate common;
  unsigned char branch_extension_2c[8];
  unsigned int case_set_34;
} SdsSwitchBlock;
_Static_assert(__builtin_offsetof(SdsSwitchBlock, case_set_34) == 0x34, "switch block case set");
extern char str_genblk_bad_br_type[] __asm__("s_genblk_-_bad_br_type_004a71b0");
extern char str_genblk_unused_fold_sn[] __asm__("s_genblk:_unused_fold_sn_004a71ec");
extern char str_gen_stack_not_cleaned[] __asm__("s_gen:_stack_not_cleaned_004a7204");
extern int emitted_stack_pop_bytes __asm__("DAT_004bccd4");
extern int requested_stack_pop_bytes __asm__("DAT_004bccec");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern int error_count __asm__("DAT_004b58c4");
int __cdecl genblk(SdsCompilerBlockCandidate *first_block) __asm__("FUN_004479d4");

int __cdecl genblk(SdsCompilerBlockCandidate *first_block)
{
  int return_value; // eax
  char *temp_register_text; // eax
  char *home_register_text; // eax
  char *param_register_text; // eax
  _DWORD *saved_context_words; // ecx
  unsigned int temp_number; // [esp-4h] [ebp-E8h]
  const char *home_name; // [esp-4h] [ebp-E8h]
  const char *param_name; // [esp-4h] [ebp-E8h]
  struct SdsCompilerBlockCandidate *jump_target; // [esp+2Ch] [ebp-B8h]
  char param_offset_text[20]; // [esp+30h] [ebp-B4h] BYREF
  unsigned int param_symbol; // [esp+44h] [ebp-A0h]
  char positive_offset_text[20]; // [esp+48h] [ebp-9Ch] BYREF
  char negative_offset_text[20]; // [esp+5Ch] [ebp-88h] BYREF
  int context_found; // [esp+70h] [ebp-74h]
  SdsCompilerActionCandidate *context_action; // [esp+74h] [ebp-70h]
  char needs_fresh_cache; // [esp+78h] [ebp-6Ch]
  int fold_close_symbol; // [esp+7Ch] [ebp-68h]
  char cache_fresh; // [esp+80h] [ebp-64h]
  SdsCompilerBlockCandidate *relabeled_block; // [esp+84h] [ebp-60h]
  char label_is_new; // [esp+88h] [ebp-5Ch]
  unsigned int label_symbol; // [esp+8Ch] [ebp-58h]
  SdsCompilerActionCandidate *current_action; // [esp+90h] [ebp-54h]
  SdsCompilerBlockCandidate *label_start_block; // [esp+94h] [ebp-50h]
  SdsCompilerActionCandidate *label_start_action; // [esp+98h] [ebp-4Ch]
  const char **offset_forms; // [esp+9Ch] [ebp-48h]
  SdsCompilerBlockCandidate *block; // [esp+A0h] [ebp-44h]
  void *source_context; // [esp+A4h] [ebp-40h]
  int temp_register; // [esp+A8h] [ebp-3Ch]
  int label_awaiting_code; // [esp+ACh] [ebp-38h]
  char follows_jump; // [esp+B0h] [ebp-34h]
  unsigned int pending_label; // [esp+B4h] [ebp-30h]
  SdsCompilerActionCandidate *action; // [esp+B8h] [ebp-2Ch]
  int loaded_tree; // [esp+BCh] [ebp-28h]
  int fold_label_symbol; // [esp+C0h] [ebp-24h]
  _DWORD *svstk_entry; // [esp+C4h] [ebp-20h]
  _DWORD *new_svstk_entry; // [esp+C8h] [ebp-1Ch] BYREF
  _DWORD *svstk_head; // [esp+CCh] [ebp-18h]
  __int64 context_pair; // [esp+D0h] [ebp-14h]
  struct SdsCompilerBlockCandidate *next_block; // [esp+D8h] [ebp-Ch]
  struct SdsCompilerBlockCandidate *return_target; // [esp+DCh] [ebp-8h]
  unsigned int previous_committed_mask; // [esp+E0h] [ebp-4h]

  return_value = (unsigned __int8)frame_pointer_mode;
  if ( frame_pointer_mode == 3 )
  {
    offset_forms = (const char **)&a6_offset_forms;
  }
  else
  {
    return_value = (int)&a7_offset_forms;
    offset_forms = (const char **)&a7_offset_forms;
  }
  if ( !error_count )
  {
    if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
      ccm_template_error(str_using_fp_and_notreg_inconsistent_004a6fb0);
    svstk_head = nullptr;
    last_statement_symbol = 0;
    genblk_cleared_flag = 0;
    if ( opt_38 )
      dump_blocks(first_block);
    label_awaiting_code = 0;
    label_start_action = nullptr;
    fold_label_symbol = 0;
    for ( block = first_block; block; block = block->next )
    {
      if ( !label_start_action )
      {
        pending_label = block->emission_label_0c;
        label_is_new = 0;
      }
      if ( !pending_label && block->incoming_branches_08 )
      {
        pending_label = ccm_new_internal_name_id();
        block->emission_label_0c = pending_label;
        label_is_new = 0;
      }
      for ( action = block->action_list_10; action; action = action->next )
      {
        switch ( action->kind_15 )
        {
          case 1u:
          case 4u:
            if ( opt_30_scope_lifetimes && opt_32 )
            {
              if ( !pending_label )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
              }
              current_action = action;
              action->polymorphic_10 = pending_label;
              current_action->flags_14 &= ~1u;
              if ( label_is_new )
                current_action->flags_14 |= 1u;
            }
            goto LABEL_28;
          case 2u:
          case 3u:
LABEL_28:
            mark_label_awaiting_code(label_awaiting_code);
            label_awaiting_code = 0;
            pending_label = 0;
            label_start_action = nullptr;
            break;
          case 5u:
            if ( debug_line_wanted(action->polymorphic_payload_18) )
            {
              if ( !pending_label || (action->flags_14 & 2) != 0 )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
                label_start_action = action;
                label_start_block = block;
                if ( (action->flags_14 & 2) != 0 )
                {
                  mark_label_awaiting_code(label_awaiting_code);
                  label_awaiting_code = 0;
                }
              }
              current_action = action;
              action->polymorphic_10 = pending_label;
              current_action->flags_14 &= ~1u;
              if ( label_is_new )
                current_action->flags_14 |= 1u;
              label_symbol = action->polymorphic_payload_18;
              *(_DWORD *)(label_symbol + 12) = pending_label;
              if ( *(_BYTE *)(label_symbol + 20) == 17 )
                ccm_new_internal_name_id();
              if ( *(_BYTE *)(label_symbol + 20) != 80
                && *(_WORD *)(label_symbol + 18)
                && (*(_BYTE *)(label_symbol + 10) & 8) == 0 )
              {
                label_awaiting_code = action->polymorphic_payload_18;
              }
            }
            break;
          case 6u:
          case 7u:
          case 8u:
          case 9u:
          case 0xAu:
          case 0xBu:
          case 0xCu:
          case 0xDu:
          case 0xEu:
          case 0xFu:
          case 0x10u:
          case 0x11u:
          case 0x13u:
          case 0x14u:
          case 0x18u:
          case 0x19u:
          case 0x1Au:
          case 0x1Bu:
            continue;
          case 0x12u:
          case 0x15u:
            ccm_template_error(str_gen_cnvt_local);
            break;
          case 0x17u:
          case 0x1Cu:
          case 0x1Du:
          case 0x1Eu:
            source_context = (void *)action->polymorphic_0c;
            if ( opt_30_scope_lifetimes && opt_32 && source_context && *((_DWORD *)source_context + 6) != -1 )
            {
              if ( !pending_label )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
                label_start_action = action;
                label_start_block = block;
              }
              current_action = action;
              action->polymorphic_10 = pending_label;
              current_action->flags_14 &= ~1u;
              if ( label_is_new )
                current_action->flags_14 |= 1u;
            }
            break;
          default:
            ccm_template_error(str_unknown_action_4);
            break;
        }
      }
      if ( pending_label && label_start_action )
      {
        if ( block->branch_kind_24 == 1 || !block->branch_kind_24 )
        {
          next_block = block->next;
          if ( next_block && next_block->incoming_branches_08 )
          {
            for ( relabeled_block = label_start_block; next_block != relabeled_block; relabeled_block = relabeled_block->next )
            {
              if ( label_start_block == relabeled_block )
                action = label_start_action;
              else
                action = relabeled_block->action_list_10;
              while ( action )
              {
                action->flags_14 &= ~1u;
                action = action->next;
              }
            }
            next_block->emission_label_0c = pending_label;
            next_block->flags_04 |= 0x80u;
            label_start_action = nullptr;
          }
        }
        else
        {
          label_start_action = nullptr;
        }
      }
      if ( svstk_head )
        ccm_template_error(str_gen_svstk_head);
      switch ( block->branch_kind_24 )
      {
        case 2u:
        case 3u:
        case 4u:
        case 6u:
        case 7u:
          mark_label_awaiting_code(label_awaiting_code);
          label_awaiting_code = 0;
          break;
        case 5u:
          mark_label_awaiting_code(label_awaiting_code);
          label_awaiting_code = 0;
          label_symbol = *(_DWORD *)((const SdsSwitchBlock *)block)->case_set_34;
          *(_DWORD *)(label_symbol + 12) = ccm_new_internal_name_id();
          *(_DWORD *)(label_symbol + 8) |= 0x2004u;
          break;
        default:
          continue;
      }
    }
    mark_label_awaiting_code(label_awaiting_code);
    push_diagnostic_position(0);
    context_pair = __PAIR64__(registers_taken, allocation_size);
    pending_label = 0;
    follows_jump = 0;
    for ( block = first_block; block; block = block->next )
    {
      if ( block->cache_snapshot_20 )
      {
        restore_reuse_list(block->cache_snapshot_20);
      }
      else if ( (block->flags_04 & 2) == 0 || !block_count_expected(block) )
      {
        reuse_entries_clear(0);
      }
      cache_fresh = 1;
      if ( block->emission_label_0c && SLOBYTE(block->flags_04) >= 0 )
        pending_label = emit_pending_label(0, block->emission_label_0c, 0);
      if ( follows_jump && ccm_internal_stack_adjustment && (block->flags_04 & 0x20000) != 0 )
      {
        follows_jump = 0;
        select_section(0);
        put_stk_directive();
      }
      for ( action = block->action_list_10; action; action = action->next )
      {
        if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
          ccm_template_error(str_using_fp_and_notreg_inconsistent_004a7010);
        needs_fresh_cache = 0;
        current_action = action;
        switch ( action->kind_15 )
        {
          case 1u:
            source_context = (void *)current_action->polymorphic_0c;
            if ( opt_30_scope_lifetimes && opt_32 )
              pending_label = emit_pending_label(pending_label, current_action->polymorphic_10, current_action->flags_14 & 1);
            __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(source_context));
            previous_committed_mask = scratch_registers_used;
            codexp(nullptr, (SdsTypeHeaderCandidate *)current_action->polymorphic_payload_18);
            context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
            follows_jump = 0;
            break;
          case 2u:
          case 3u:
            loaded_tree = current_action->polymorphic_payload_18;
            temp_register = *(_DWORD *)(*(_DWORD *)(loaded_tree + 28) + 28);
            loaded_tree = (int)backend_clone_expression_form(*(SdsNodeCandidate **)(loaded_tree + 32), 1);
            context_found = 0;
            for ( context_action = action; !context_found && context_action; context_action = context_action->next )
            {
              switch ( context_action->kind_15 )
              {
                case 1u:
                case 4u:
                case 0x17u:
                  source_context = (void *)context_action->polymorphic_0c;
                  context_found = 1;
                  break;
                case 2u:
                case 3u:
                case 5u:
                case 6u:
                case 7u:
                case 8u:
                case 9u:
                case 0xAu:
                case 0xBu:
                case 0xCu:
                case 0xDu:
                case 0xEu:
                case 0xFu:
                case 0x10u:
                case 0x11u:
                case 0x12u:
                case 0x13u:
                case 0x14u:
                case 0x15u:
                case 0x18u:
                case 0x19u:
                case 0x1Au:
                case 0x1Bu:
                case 0x1Cu:
                case 0x1Du:
                case 0x1Eu:
                  continue;
                default:
                  ccm_template_error(str_gen_unknown_action);
                  break;
              }
            }
            if ( !context_found )
              ccm_template_error(str_gen_bad_exp2);
            __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(source_context));
            current_action = action;
            if ( action->kind_15 == 2 )
            {
              temp_number = current_action->sequence_or_payload_20;
              temp_register_text = ccm_register_text(temp_register);
              lib_fprintf(asm_output, str_temp, shift_registers == 0 ? 9 : 63, temp_register_text, temp_number);
              print_expression_tree(asm_output, loaded_tree);
              lib_fprintf(asm_output, str_loading);
              check_output_stream((int)asm_output);
            }
            previous_committed_mask = scratch_registers_used;
            codexp(nullptr, (SdsTypeHeaderCandidate *)current_action->polymorphic_payload_18);
            context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
            follows_jump = 0;
            if ( action->kind_15 == 2 )
              ccm_bind_special_temporary(temp_register, (SdsTypeHeaderCandidate *)loaded_tree);
            break;
          case 4u:
            source_context = (void *)current_action->polymorphic_0c;
            if ( *((_DWORD *)source_context + 6) != -1 )
            {
              if ( opt_30_scope_lifetimes && opt_32 )
                pending_label = emit_pending_label(pending_label, current_action->polymorphic_10, current_action->flags_14 & 1);
              __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(source_context));
              context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
              select_section(0);
            }
            genasm((int *)current_action->polymorphic_payload_18, *((_DWORD *)source_context + 6));
            follows_jump = 0;
            current_section = 8;
            break;
          case 5u:
            if ( follows_jump
              && *(char *)(current_action->polymorphic_payload_18 + 20) >= 32
              && *(char *)(current_action->polymorphic_payload_18 + 20) <= 79
              && (*(_BYTE *)(current_action->polymorphic_payload_18 + 10) & 8) == 0
              && ccm_internal_stack_adjustment
              && tail_merged_flag )
            {
              follows_jump = 0;
              select_section(0);
              put_stk_directive();
            }
            if ( debug_line_wanted(current_action->polymorphic_payload_18) )
            {
              if ( fold_label_symbol )
              {
                *(_DWORD *)(current_action->polymorphic_payload_18 + 8) |= 4u;
                if ( current_action->polymorphic_10 == *(_DWORD *)(fold_label_symbol + 12) )
                  fold_close_symbol = current_action->polymorphic_payload_18;
              }
              else if ( (current_action->flags_14 & 2) != 0 )
              {
                fold_label_symbol = current_action->polymorphic_payload_18;
                fold_close_symbol = fold_label_symbol;
              }
              else
              {
                pending_label = emit_pending_label(pending_label, current_action->polymorphic_10, current_action->flags_14 & 1);
                if ( (current_action->flags_14 & 1) != 0 )
                  *(_DWORD *)(current_action->polymorphic_payload_18 + 8) |= 4u;
              }
            }
            if ( !fold_label_symbol )
              set_statement_position(current_action->polymorphic_payload_18);
            break;
          case 6u:
            open_source_listing((char *)current_action->polymorphic_payload_18);
            break;
          case 7u:
            push_source_listing();
            break;
          case 8u:
            pop_source_listing();
            break;
          case 9u:
            copy_source_lines(current_action->polymorphic_payload_18);
            break;
          case 0xAu:
            switch ( LOBYTE(current_action->polymorphic_payload_18) )
            {
              case 1:
                home_name = (const char *)current_action->sequence_or_payload_20;
                home_register_text = ccm_register_text(current_action->home_register_1c);
                lib_fprintf(asm_output, str_empty_004a70ac, shift_registers == 0 ? 9 : 63, home_register_text, home_name);
                backend_invalidate_register_mask(register_masks[current_action->home_register_1c]);
                break;
              case 2:
                format_number(negative_offset_text, current_action->home_stack_offset_1c, 0);
                lib_fprintf(asm_output, str_empty_004a70c0, *offset_forms, negative_offset_text, offset_forms[1], (const char *)current_action->sequence_or_payload_20);
                break;
              case 3:
                format_number(positive_offset_text, current_action->home_stack_offset_1c, 0);
                lib_fprintf(asm_output, str_empty_004a70d8, offset_forms[2], positive_offset_text, offset_forms[3], (const char *)current_action->sequence_or_payload_20);
                break;
              case 4:
                lib_fprintf(asm_output, str_unused, (const char *)current_action->sequence_or_payload_20);
                break;
              case 5:
                lib_fprintf(asm_output, str_dead, (const char *)current_action->sequence_or_payload_20);
                break;
              default:
                ccm_template_error(str_gen_bad_baat);
                break;
            }
            goto LABEL_168;
          case 0xBu:
            select_section(current_action->polymorphic_payload_18);
            if ( current_action->sequence_or_payload_20 )
            {
              put_internal_label(current_action->sequence_or_payload_20);
              if ( current_action->string_alignment_1c != 1 )
              {
                lib_fputs(align_directive_text, asm_output);
                if ( --asm_output->_cnt < 0 )
                  lib_flsbuf(str_012345678_004a7144[current_action->string_alignment_1c], asm_output);
                else
                  *asm_output->_ptr++ = str_012345678_004a7138[current_action->string_alignment_1c];
              }
              if ( --asm_output->_cnt < 0 )
                lib_flsbuf(10, asm_output);
              else
                *asm_output->_ptr++ = 10;
            }
            put_data_directive(char_type_width);
            lib_fputs((const char *)current_action->data_text_address_24, asm_output);
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf(10, asm_output);
            else
              *asm_output->_ptr++ = 10;
            goto LABEL_168;
          case 0xCu:
            emit_data_word(current_action->polymorphic_payload_18, current_action->integer_value_1c, current_action->sequence_or_payload_20);
            break;
          case 0xDu:
            emit_float_constant(current_action->polymorphic_payload_18, &current_action->first_float_word_1c, current_action->float_size_24);
            break;
          case 0xEu:
            select_section(current_action->polymorphic_payload_18);
            emit_bit_field_fill(current_action->padding_bytes_1c);
            break;
          case 0xFu:
            select_section(current_action->polymorphic_payload_18);
            put_data_line((char *)current_action->data_text_address_24, current_action->address_size_1c);
            break;
          case 0x10u:
            select_section(current_action->polymorphic_payload_18);
            emit_labelled_block((char *)current_action->sequence_or_payload_20, current_action->label_alignment_1c, 0);
            break;
          case 0x11u:
            select_section(current_action->polymorphic_payload_18);
            if ( LOBYTE(current_action->space_export_word_1c) )
              put_export_line((char *)current_action->space_name_address_28);
            emit_labelled_block((char *)current_action->space_name_address_28, current_action->sequence_or_payload_20, current_action->space_size_24);
            break;
          case 0x13u:
            param_symbol = current_action->polymorphic_payload_18;
            format_number(param_offset_text, *(_DWORD *)(param_symbol + 40), 0);
            if ( *(_BYTE *)(param_symbol + 20) == 97 )
            {
              lib_fprintf(asm_output, str_empty_004a70fc, offset_forms[2], param_offset_text, offset_forms[3], (const char *)(param_symbol + 48));
              param_name = (const char *)(param_symbol + 48);
              param_register_text = ccm_register_text(*(_DWORD *)(param_symbol + 4));
              lib_fprintf(asm_output, str_empty_004a7110, shift_registers == 0 ? 9 : 63, param_register_text, param_name);
            }
            else
            {
              lib_fprintf(asm_output, str_empty_004a7124, offset_forms[2], param_offset_text, offset_forms[3], (const char *)(param_symbol + 48));
            }
LABEL_168:
            check_output_stream((int)asm_output);
            break;
          case 0x14u:
          case 0x18u:
          case 0x19u:
            break;
          case 0x17u:
          case 0x1Cu:
          case 0x1Du:
          case 0x1Eu:
            source_context = (void *)current_action->polymorphic_0c;
            if ( opt_30_scope_lifetimes && opt_32 && !fold_label_symbol && source_context && *((_DWORD *)source_context + 6) != -1 )
            {
              pending_label = emit_pending_label(pending_label, current_action->polymorphic_10, current_action->flags_14 & 1);
              follows_jump = 0;
            }
            break;
          case 0x1Au:
            allocate_block16_pool((int *)&new_svstk_entry);
            svstk_entry = new_svstk_entry;
            *new_svstk_entry = svstk_head;
            saved_context_words = svstk_entry + 1;
            svstk_entry[1] = pending_stack_pop_bytes;
            saved_context_words[1] = stack_pop_region_begin;
            saved_context_words[2] = stack_pop_region_end;
            svstk_head = new_svstk_entry;
            backend_begin_saved_codegen_context();
            break;
          case 0x1Bu:
            backend_end_saved_codegen_context();
            if ( !svstk_head )
              ccm_template_error(str_gen_svstk_head_empty);
            svstk_entry = svstk_head;
            svstk_head = (_DWORD *)*svstk_head;
            pending_stack_pop_bytes = svstk_entry[1];
            stack_pop_region_begin = svstk_entry[2];
            stack_pop_region_end = svstk_entry[3];
            break;
          default:
            ccm_template_error(str_gen_bad_action);
            break;
        }
        if ( needs_fresh_cache )
        {
          if ( !cache_fresh )
            reuse_entries_clear(0);
          cache_fresh = 1;
        }
        else
        {
          cache_fresh = 0;
        }
      }
      if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
        ccm_template_error(str_using_fp_and_notreg_inconsistent_004a717c);
      switch ( block->branch_kind_24 )
      {
        case 1u:
          if ( block->source_context_1c )
          {
            source_context = block->source_context_1c;
            __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(source_context));
            context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
          }
          follows_jump = 0;
          break;
        case 2u:
        case 7u:
          source_context = block->source_context_1c;
          __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(source_context));
          previous_committed_mask = scratch_registers_used;
          emit_jump_to_label(branch_always_code, block->target_block_28->emission_label_0c, jump_comment_none);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 1;
          goto LABEL_208;
        case 3u:
          source_context = block->source_context_1c;
          __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(block->source_context_1c));
          previous_committed_mask = scratch_registers_used;
          if ( (block->flags_04 & 0x10000) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_folded_exit(
              fold_label_symbol,
              (SdsTypeHeaderCandidate *)block[1].flags_04,
              block->target_block_28->emission_label_0c,
              folded_exit_comment_none);
            *(_DWORD *)(fold_label_symbol + 8) |= 4u;
            fold_label_symbol = 0;
          }
          else
          {
            emit_conditional_branch(
              (SdsTypeHeaderCandidate *)block[1].flags_04,
              block->target_block_28->emission_label_0c,
              branch_comment_none);
          }
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
LABEL_208:
          block->flags_04 |= 0x800u;
          jump_target = block->target_block_28;
          if ( (jump_target->flags_04 & 0x800) == 0 && block_count_expected(jump_target) )
            jump_target->cache_snapshot_20 = save_reuse_list();
          break;
        case 4u:
          source_context = block->source_context_1c;
          __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(block->source_context_1c));
          previous_committed_mask = scratch_registers_used;
          codexp((SdsRuleCandidate *)return_rule, (SdsTypeHeaderCandidate *)block[1].flags_04);
          return_target = block->target_block_28;
          next_block = block->next;
          if ( (block->flags_04 & 0x10000) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_pending_label(0, *(_DWORD *)(fold_label_symbol + 12), 1);
            *(_DWORD *)(fold_label_symbol + 8) |= 4u;
            if ( next_block == return_target )
            {
              if ( !fold_close_symbol || *(_DWORD *)(fold_close_symbol + 12) != *(_DWORD *)(fold_label_symbol + 12) || (*(_BYTE *)(fold_close_symbol + 9) & 0x20) == 0 )
                ccm_template_error(str_gen_bad_fold_closesym);
              *(_DWORD *)(fold_close_symbol + 8) &= ~0x2000u;
            }
            fold_label_symbol = 0;
          }
          if ( next_block != return_target )
            emit_jump_to_label(branch_always_code, block->target_block_28->emission_label_0c, str_return);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
          break;
        case 5u:
          source_context = block->source_context_1c;
          __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(block->source_context_1c));
          previous_committed_mask = scratch_registers_used;
          emit_switch(((const SdsSwitchBlock *)block)->case_set_34, (int)block);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
          break;
        case 6u:
          ccm_template_error(str_genblk_bad_br_type);
          break;
        default:
          break;
      }
      backend_end_saved_codegen_context();
      block->flags_04 |= 0x800u;
      if ( fold_label_symbol )
        ccm_template_error(str_genblk_unused_fold_sn);
    }
    if ( emitted_stack_pop_bytes != requested_stack_pop_bytes )
      ccm_template_error(str_gen_stack_not_cleaned);
    __SET_PAIR__(registers_taken, allocation_size, context_pair);
    return pop_diagnostic_position();
  }
  return return_value;
}
