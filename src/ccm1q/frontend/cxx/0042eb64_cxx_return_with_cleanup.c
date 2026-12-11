/* 0042eb64 cxx_return_with_cleanup (READ: IDA. Prepares a reference or object return value, preserves it across temporary destruction, and emits the cleanups for scopes being left.) */
#include "ccm1q_raw.h"
extern char __cdecl ccm_raw_template_message(char *) __asm__("FUN_0048e2a0");
extern char str_returning_reference_to_temporary[] __asm__("s_returning_reference_to_temporary_004a5994");
extern char __cdecl report_message_0x12(char *) __asm__("FUN_0048f580");
extern char str_returning_reference_to_auto[] __asm__("s_returning_reference_to_auto_004a59b8");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *) __asm__("FUN_0042f58d");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeaderCandidate *) __asm__("FUN_0041dbe8");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_00455624");
extern int home_frames_off __asm__("DAT_004be754");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00426e99");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *return_location __asm__("DAT_004bd698");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern int return_in_memory __asm__("DAT_004bd68c");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **, int) __asm__("FUN_0043c070");
extern void __cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern void __cdecl cxx_emit_scope_destructors(int) __asm__("FUN_0043b78e");
void __cdecl cxx_return_with_cleanup(SdsNodeCandidate **return_value, int scope_cleanups) __asm__("FUN_0042eb64");

void __cdecl cxx_return_with_cleanup(SdsNodeCandidate **return_value, int scope_cleanups)
{
  if ( derivation_has_kind8(&return_type) )
  {
    SdsNodeCandidate *value = *return_value;
    while ( value->opcode == 49 )
      value = (SdsNodeCandidate *)value->value_hi_or_right_20;
    SdsNodeCandidate *symbol_expression = value;
    if ( value->opcode == 72 )
    {
      symbol_expression = (SdsNodeCandidate *)value->value_or_left_1c;
      if ( symbol_expression->opcode != 9 )
        symbol_expression = (SdsNodeCandidate *)value->value_hi_or_right_20;
    }
    if ( symbol_expression->opcode == 9 )
    {
      const SdsNominalRecordCandidate *symbol = (const SdsNominalRecordCandidate *)symbol_expression->value_or_left_1c;
      if ( (symbol->flags_08 & 0x400008) == 0x400008 )
        ccm_raw_template_message(str_returning_reference_to_temporary);
      else
        report_message_0x12(str_returning_reference_to_auto);
    }
  }
  if ( cxx_passes_class_copy(&return_type) )
  {
    SdsTypeHeaderCandidate destination_type;
    make_pointer_type(&return_type, &destination_type);
    SdsNodeCandidate *destination = (SdsNodeCandidate *)make_temporary(&destination_type);
    if ( home_frames_off )
      destination = nullptr;
    SdsNodeCandidate *construction = cxx_copy_construct(destination, *return_value);
    if ( destination )
    {
      SdsNodeCandidate *return_location_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)return_location);
      _BYTE *destination_copy = (_BYTE *)copy_expression_tree((_DWORD *)destination);
      SdsNodeCandidate *address_assignment = make_assignment(51, destination_copy, return_location_copy);
      construction = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)address_assignment, (_BYTE *)construction);
    }
    if ( !home_frames_off )
      add_statement_expression((int)construction);
    *return_value = nullptr;
  }
  else if ( return_in_memory )
  {
    if ( !home_frames_off )
    {
      SdsNodeCandidate *value = *return_value;
      _BYTE *return_location_copy = (_BYTE *)copy_expression_tree((_DWORD *)return_location);
      _BYTE *destination = (_BYTE *)make_indirection(return_location_copy);
      SdsNodeCandidate *assignment = make_assignment(51, destination, value);
      add_statement_expression((int)assignment);
    }
    *return_value = nullptr;
  }

  if ( (!home_frames_off && scope_cleanups) || cxx_temporaries_pending )
  {
    if ( cxx_temporaries_pending )
    {
      SdsNodeCandidate *preserved_value = *return_value;
      cxx_destroy_temporaries(return_value, 1);
      if ( preserved_value )
      {
        preserved_value = (SdsNodeCandidate *)(*return_value)->value_hi_or_right_20;
        *return_value = (SdsNodeCandidate *)(*return_value)->value_or_left_1c;
      }
      add_or_note_expression((int)*return_value);
      *return_value = preserved_value;
    }
    if ( scope_cleanups )
    {
      if ( !cxx_temporaries_pending && *return_value && (*return_value)->opcode != 8 && (*return_value)->opcode != 12 )
      {
        SdsNodeCandidate *temporary = (SdsNodeCandidate *)make_temporary(&(*return_value)->type_header);
        SdsNodeCandidate *value = *return_value;
        _BYTE *destination = (_BYTE *)copy_expression_tree((_DWORD *)temporary);
        SdsNodeCandidate *assignment = make_assignment(51, destination, value);
        add_or_note_expression((int)assignment);
        *return_value = temporary;
      }
      cxx_emit_scope_destructors(scope_cleanups);
    }
  }
}
