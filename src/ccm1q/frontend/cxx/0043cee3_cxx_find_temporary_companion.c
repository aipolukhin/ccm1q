/* 0043cee3 cxx_find_temporary_companion (READ: IDA. Checks the next record for the same name and the companion type code 0x22.) */
#include "ccm1q_raw.h"
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
SdsNominalRecordCandidate *__cdecl cxx_find_temporary_companion(const SdsNominalRecordCandidate *temporary) __asm__("FUN_0043cee3");

SdsNominalRecordCandidate *__cdecl cxx_find_temporary_companion(const SdsNominalRecordCandidate *temporary)
{
  SdsNominalRecordCandidate *companion = temporary->next;
  if ( companion && !lib_strcmp(temporary->name_prefix_30, companion->name_prefix_30)
    && (unsigned char)companion->type_header_18.kind_qualifiers == 0x22 )
    return companion;
  return nullptr;
}
