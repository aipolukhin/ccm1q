/* Assigns virtual base and member offsets, synthesizes the needed copy declaration, and updates the class flags for the selected member-pointer representation. */
#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int cxx_base_classes;
extern int cxx_base_flags;
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol *__cdecl cxx_insert_virtual_pointer_member(SdsSymbol *, SdsSymbol *, int *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_deferred_definitions;
extern SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *class_record);
extern void __cdecl cxx_collect_virtual_base_types(SdsSymbol *, SdsSymbol **, int *);
extern void __cdecl cxx_insert_virtual_base_pointer_members(SdsSymbol *, SdsSymbol **, int *, SdsSymbol **, int *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor);
extern int __cdecl make_tagged_type(int, int);
extern SdsDerivationEntry *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeader *type_header, int thunk_kind, short derivation_size);
extern int __cdecl set_derivation(int, int, int, int);
extern int __cdecl set_derivation_at(int, int, int, int);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_operator_2[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl cxx_subobjects_can_copy_const(SdsSymbol *class_record, int assignment_operation);
extern SdsNameListBlock *cxx_pending_names_count[17];
extern SdsClassLookupState cxx_class_depth;
extern int home_frames_off;
extern unsigned int __cdecl cxx_class_requires_copy_assignment(SdsSymbol *descriptor);
extern int allocation_size;
extern void __cdecl cxx_place_virtual_base_members(SdsSymbol *, SdsSymbol **, int *);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_specified_tmptr_single_but_tmp[];
extern char str_specified_tmptr_single_but_tmp_2[];
extern char str_specified_tmptr_multiple_but_t_2[];
void __cdecl cxx_complete_virtual_class_layout(SdsSymbol *defining_class);

void __cdecl cxx_complete_virtual_class_layout(SdsSymbol *defining_class)
{
  int scratch_count;
  SdsSymbol *record;
  int aligned_member_offset;
  SdsSymbol *visited_bases[64];
  SdsTypeHeader type_header;
  SdsSymbol *member_record;
  SdsSymbol *first_member;
  int virtual_pointer_bytes;
  SdsSymbol *cursor;

  virtual_pointer_bytes = 0;
  defining_class->type_header.derivation_index = cxx_base_classes;
  if ( cxx_base_flags )
    defining_class->flags |= 0x8000u;
  first_member = defining_class->next;
  for ( record = defining_class; ; record = cursor )
  {
    cursor = next_base_class_record(record);
    if ( !cursor )
      break;
  }
  if ( cxx_base_classes )
  {
    defining_class->flags |= 0x10u;
    member_record = first_member;
    if ( first_member->record_class == SDS_SYMBOL_BASE_CLASS
      && (member_record->flags & 0x2000000) == 0
      && (cursor = (SdsSymbol *)ccm_function_descriptor(&member_record->type_header), (cursor->flags & 0x10) != 0) )
    {
      if ( first_member->record_class == SDS_SYMBOL_BASE_CLASS )
        first_member->flags |= 0x4000u;
    }
    else
    {
      cursor = 0;
      record = cxx_insert_virtual_pointer_member(record, 0, &virtual_pointer_bytes);
    }
    if ( (defining_class->flags & 0x8000) == 0 && !cxx_find_unmarked_nonpure_virtual(defining_class) )
      append_symbol_to_block_list(defining_class, &cxx_deferred_definitions);
  }
  if ( first_member && first_member->record_class == SDS_SYMBOL_BASE_CLASS || virtual_pointer_bytes )
  {
    scratch_count = 0;
    cxx_collect_virtual_base_types(defining_class, visited_bases, &scratch_count);
    cxx_insert_virtual_base_pointer_members(defining_class, visited_bases, &scratch_count, &record, &virtual_pointer_bytes);
    cursor = record;
    while ( 1 )
    {
      next_member_record(&cursor, &cursor);
      if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
        break;
      member_record = cursor;
      if ( (cursor->flags & 0x2000000) == 0 && !header_is_function(&member_record->type_header) )
      {
        aligned_member_offset = virtual_pointer_bytes + member_record->payload;
        scratch_count = type_alignment(&member_record->type_header);
        if ( compiler_options.word_align_aggregates && scratch_count == 4 )
          scratch_count = 2;
        --scratch_count;
        while ( (aligned_member_offset & scratch_count) != 0 )
          ++aligned_member_offset;
        cursor->payload = aligned_member_offset;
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
        member_record = (SdsSymbol *)*ccm_create_internal_symbol((int *)&cursor, str_operator_2, SDS_SYMBOL_MEMBER, 0);
        member_record->payload = 0x200000;
        member_record->flags |= 0x4004008u;
        copy_words8(&member_record->type_header.kind_qualifiers, &type_header);
        if ( cxx_subobjects_can_copy_const(defining_class, 1) )
        {
          cursor = (SdsSymbol *)ccm_function_descriptor(&type_header);
          next_parameter_record(&cursor, &cursor);
          next_parameter_record(&cursor, &cursor);
          cursor->type_header.kind_qualifiers |= CCM1Q_TYPE_CONST;
        }
        if ( !home_frames_off )
          append_symbol_to_block_list(0, &cxx_pending_names_count[cxx_class_depth.depth]);
      }
    }
    allocation_size += virtual_pointer_bytes;
    scratch_count = 0;
    cxx_place_virtual_base_members(defining_class, visited_bases, &scratch_count);
    if ( first_member->record_class == SDS_SYMBOL_BASE_CLASS && (defining_class->flags & 0x4000000) == 0 )
    {
      cursor = next_base_class_record(first_member);
      if ( cursor )
        defining_class->flags |= 0x2000000u;
    }
  }
  switch ( compiler_options.member_pointer_model )
  {
    case MEMBER_POINTER_SINGLE_INHERITANCE:
      if ( (defining_class->flags & 0x4000000) != 0 )
        report_error_with_text(str_specified_tmptr_single_but_tmp, (int)defining_class->name);
      else if ( (defining_class->flags & 0x2000000) != 0 )
        report_error_with_text(str_specified_tmptr_single_but_tmp_2, (int)defining_class->name);
      break;
    case MEMBER_POINTER_MULTIPLE_INHERITANCE:
      if ( (defining_class->flags & 0x4000000) != 0 )
        report_error_with_text(str_specified_tmptr_multiple_but_t_2, (int)defining_class->name);
      else
        defining_class->flags |= 0x2000000u;
      break;
    case MEMBER_POINTER_VIRTUAL_INHERITANCE:
      defining_class->flags &= ~0x2000000u;
      defining_class->flags |= 0x4000000u;
      break;
  }
}
