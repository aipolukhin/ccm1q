/* Matches a member by record identity within the initial member group of a class. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int __cdecl cxx_class_declares_member(SdsSymbol *candidate_member, SdsSymbol *declaring_class);

int __cdecl cxx_class_declares_member(SdsSymbol *candidate_member, SdsSymbol *declaring_class)
{
  SdsSymbol *member_scan;

  member_scan = declaring_class;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( member_scan == candidate_member )
      return 1;
  }
  return 0;
}
