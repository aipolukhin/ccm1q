/* 0041d0d9 cxx_complete_virtual_class_layout (READ: IDA. Assigns virtual base and member offsets, synthesizes the needed copy declaration, and updates the class flags for the selected member-pointer representation.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int cxx_base_classes __asm__("DAT_004bcc78");
extern int cxx_base_flags __asm__("DAT_004bcc80");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate *__cdecl cxx_insert_virtual_pointer_member(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int *) __asm__("FUN_0041eaa1");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_deferred_definitions __asm__("DAT_004bc46c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *class_record) __asm__("FUN_0048c8b7");
extern void __cdecl cxx_collect_virtual_base_types(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0041ec45");
extern void __cdecl cxx_insert_virtual_base_pointer_members(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0041ecda");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern char opt_36 __asm__("DAT_004be676");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeaderCandidate *type_header, int thunk_kind, __int16 derivation_size) __asm__("FUN_0047fa02");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_operator_004a4078[] __asm__("s_operator=_004a4078");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl cxx_subobjects_can_copy_const(SdsNominalRecordCandidate *class_record, int assignment_operation) __asm__("FUN_0041dff3");
extern SdsNameListBlock *cxx_pending_names_count[17] __asm__("DAT_004bcc8c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int home_frames_off __asm__("DAT_004be754");
extern _DWORD __cdecl cxx_class_requires_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041e38d");
extern int allocation_size __asm__("DAT_004bdc20");
extern void __cdecl cxx_place_virtual_base_members(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0041ed9b");
extern char opt_76 __asm__("DAT_004be6b6");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_specified_tmptr_single_but_tmp[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a4358");
extern char str_specified_tmptr_single_but_tmp_004a4394[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a4394");
extern char str_specified_tmptr_multiple_but_t_004a43d0[] __asm__("s_specified_-Tmptr=multiple_but_-T_004a43d0");
void __cdecl cxx_complete_virtual_class_layout(SdsNominalRecordCandidate *defining_class) __asm__("FUN_0041d0d9");

void __cdecl cxx_complete_virtual_class_layout(SdsNominalRecordCandidate *defining_class)
{
  int scratch_count;
  SdsNominalRecordCandidate *record;
  int aligned_member_offset;
  SdsNominalRecordCandidate *visited_bases[64];
  SdsTypeHeaderCandidate type_header;
  SdsNominalRecordCandidate *member_record;
  SdsNominalRecordCandidate *first_member;
  int virtual_pointer_bytes;
  SdsNominalRecordCandidate *cursor;

  virtual_pointer_bytes = 0;
  defining_class->type_header_18.derivation_index = cxx_base_classes;
  if ( cxx_base_flags )
    defining_class->flags_08 |= 0x8000u;
  first_member = defining_class->next;
  for ( record = defining_class; ; record = cursor )
  {
    cursor = next_base_class_record(record);
    if ( !cursor )
      break;
  }
  if ( cxx_base_classes )
  {
    defining_class->flags_08 |= 0x10u;
    member_record = first_member;
    if ( first_member->record_class_14 == 104
      && (member_record->flags_08 & 0x2000000) == 0
      && (cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&member_record->type_header_18), (cursor->flags_08 & 0x10) != 0) )
    {
      if ( first_member->record_class_14 == 104 )
        first_member->flags_08 |= 0x4000u;
    }
    else
    {
      cursor = nullptr;
      record = cxx_insert_virtual_pointer_member(record, nullptr, &virtual_pointer_bytes);
    }
    if ( (defining_class->flags_08 & 0x8000) == 0 && !cxx_find_unmarked_nonpure_virtual(defining_class) )
      append_symbol_to_block_list(defining_class, &cxx_deferred_definitions);
  }
  if ( first_member && first_member->record_class_14 == 104 || virtual_pointer_bytes )
  {
    scratch_count = 0;
    cxx_collect_virtual_base_types(defining_class, visited_bases, &scratch_count);
    cxx_insert_virtual_base_pointer_members(defining_class, visited_bases, &scratch_count, &record, &virtual_pointer_bytes);
    cursor = record;
    while ( 1 )
    {
      next_member_record(&cursor, &cursor);
      if ( !cursor || cursor->record_class_14 != 98 )
        break;
      member_record = cursor;
      if ( (cursor->flags_08 & 0x2000000) == 0 && !header_is_function(&member_record->type_header_18) )
      {
        aligned_member_offset = virtual_pointer_bytes + *(_DWORD *)&member_record->flags_04;
        scratch_count = type_alignment(&member_record->type_header_18);
        if ( opt_36 && scratch_count == 4 )
          scratch_count = 2;
        --scratch_count;
        while ( (aligned_member_offset & scratch_count) != 0 )
          ++aligned_member_offset;
        *(_DWORD *)&cursor->flags_04 = aligned_member_offset;
      }
    }
    if ( cxx_class_requires_copy_assignment(defining_class) )
    {
      cursor = cxx_find_copy_assignment(defining_class);
      if ( !cursor )
      {
        make_tagged_type((int)&type_header, (int)defining_class);
        type_header.derivation_table = cxx_make_thunk_parameter_table(&type_header, 4, 3);
        type_header.derivation_count = 2;
        set_derivation((int)&type_header, 1, 8, 0);
        set_derivation_at((int)&type_header, 2, 0, (int)defining_class);
        mark_parameters(&type_header);
        member_record = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol((int *)&cursor, str_operator_004a4078, 98, 0);
        *(_DWORD *)&member_record->flags_04 = 0x200000;
        member_record->flags_08 |= 0x4004008u;
        copy_words8(&member_record->type_header_18.kind_qualifiers, &type_header);
        if ( cxx_subobjects_can_copy_const(defining_class, 1) )
        {
          cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&type_header);
          next_parameter_record(&cursor, &cursor);
          next_parameter_record(&cursor, &cursor);
          cursor->type_header_18.kind_qualifiers |= 0x40u;
        }
        if ( !home_frames_off )
          append_symbol_to_block_list(nullptr, &cxx_pending_names_count[cxx_class_depth.depth]);
      }
    }
    allocation_size += virtual_pointer_bytes;
    scratch_count = 0;
    cxx_place_virtual_base_members(defining_class, visited_bases, &scratch_count);
    if ( first_member->record_class_14 == 104 && (defining_class->flags_08 & 0x4000000) == 0 )
    {
      cursor = next_base_class_record(first_member);
      if ( cursor )
        defining_class->flags_08 |= 0x2000000u;
    }
  }
  switch ( opt_76 )
  {
    case 2:
      if ( (defining_class->flags_08 & 0x4000000) != 0 )
        report_error_with_text(str_specified_tmptr_single_but_tmp, (int)defining_class->name_prefix_30);
      else if ( (defining_class->flags_08 & 0x2000000) != 0 )
        report_error_with_text(str_specified_tmptr_single_but_tmp_004a4394, (int)defining_class->name_prefix_30);
      break;
    case 3:
      if ( (defining_class->flags_08 & 0x4000000) != 0 )
        report_error_with_text(str_specified_tmptr_multiple_but_t_004a43d0, (int)defining_class->name_prefix_30);
      else
        defining_class->flags_08 |= 0x2000000u;
      break;
    case 4:
      defining_class->flags_08 &= ~0x2000000u;
      defining_class->flags_08 |= 0x4000000u;
      break;
  }
}
