/* Looks for the compiler-created virtual base pointer by the pointed-to record type. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "symbol_kinds.h"

SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int lib_strcmp(const char *Str1, const char *Str2);
extern char str_ivbp[];
SdsSymbol *cxx_find_virtual_base_pointer(SdsSymbol *class_record, SdsSymbol *base_type)
{
  unsigned int base_type_referent;
  SdsSymbol *cursor;

  base_type_referent = type_derivation_word(&base_type->type_header);
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strcmp(cursor->name, str_ivbp) && type_derivation_word(&cursor->type_header) == base_type_referent )
      return cursor;
  }
  return 0;
}
