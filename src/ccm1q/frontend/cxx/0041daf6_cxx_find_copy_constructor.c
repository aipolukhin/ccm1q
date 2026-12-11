/* 0041daf6 cxx_find_copy_constructor (READ: IDA. Searches constructor overloads for the class copy construction signature.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern int __cdecl cxx_matches_copy_signature(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int requested_formal_count) __asm__("FUN_0041e4db");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");

SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor)
{
  SdsNominalRecordCandidate *member;
  int requested_formal_count;

  member = first_constructor_record(descriptor);
  if ( !member )
    return nullptr;
  requested_formal_count = 1;
  if ( cxx_find_virtual_base_list(descriptor) )
    requested_formal_count = 2;
  do
  {
    if ( cxx_matches_copy_signature(member, descriptor, requested_formal_count) )
      return member;
    member = cxx_next_same_name_in_scope(member, 0);
  }
  while ( member );
  return nullptr;
}
