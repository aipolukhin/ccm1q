/* 0042c414 cxx_build_reference_member_copy (READ: IDA. Creates a temporary internal record view to copy the stored address in a reference member.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int *__cdecl new_scoped_symbol(int *, char *Source, char) __asm__("FUN_00429400");
extern char ccm1q_ref_004a57a4[4] __asm__("DAT_004a57a4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern __int16 push_new_scope() __asm__("FUN_0047b2d8");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_004348a4");
extern void advance_scope_stack() __asm__("FUN_0047b303");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a57a8[4] __asm__("DAT_004a57a8");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
SdsNodeCandidate *__cdecl cxx_build_reference_member_copy(_DWORD *member_type, SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object) __asm__("FUN_0042c414");

SdsNodeCandidate *__cdecl cxx_build_reference_member_copy(_DWORD *member_type, SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object)
{
  int record_bytes;
  SdsNodeCandidate *destination_record_address;
  SdsNodeCandidate *source_record_address;
  SdsTypeHeaderCandidate source;
  int temporary_symbol;
  SdsTypeHeaderCandidate type_header;
  int current_record;
  int wrapper_record;
  SdsNodeCandidate *destination_record;
  SdsNodeCandidate *source_record;

  copy_words8(&type_header, member_type);
  current_record = *new_scoped_symbol(&wrapper_record, ccm1q_ref_004a57a4, 116);
  record_bytes = backend_type_size_bytes(&type_header);
  *(_DWORD *)(current_record + 4) = record_bytes;
  *(_DWORD *)(current_record + 8) |= 0x88u;
  make_tagged_type((int)&source, wrapper_record);
  push_new_scope();
  temporary_symbol = add_member_symbol((SdsNominalRecordCandidate *)wrapper_record, &type_header, 0);
  current_record = temporary_symbol;
  *(_DWORD *)(temporary_symbol + 4) = 0;
  *(_DWORD *)(current_record + 8) |= 8u;
  advance_scope_stack();
  current_record = *ccm_create_internal_symbol(&temporary_symbol, ccm1q_ref_004a57a8, 117, 0);
  *(_DWORD *)(current_record + 4) = 0;
  *(_DWORD *)(current_record + 8) |= 8u;
  make_pointer_type(&source, &type_header);
  destination_record_address = backend_convert_expression_type(destination_object, &type_header);
  destination_record = make_indirection(destination_record_address);
  source_record_address = backend_convert_expression_type(source_object, &type_header);
  source_record = make_indirection(source_record_address);
  return make_assignment(51, destination_record, source_record);
}
