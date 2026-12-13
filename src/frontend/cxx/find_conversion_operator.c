#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern int __cdecl cxx_visit_base_once(SdsSymbol *, SdsSymbol **, int *);
SdsSymbol *__cdecl find_conversion_operator(SdsSymbol *class_record, int (__cdecl *rank_callback)(SdsSymbol *), unsigned int *ambiguous_out, int access_class, int access_flags);

SdsSymbol *__cdecl find_conversion_operator(
        SdsSymbol *class_record,
        int (__cdecl *rank_callback)(SdsSymbol *),
        unsigned int *ambiguous_out,
        int access_class,
        int access_flags)
{
  int candidate_count;
  int rank;
  SdsSymbol *base_operator;
  SdsSymbol *best_operator;
  SdsSymbol *member;
  unsigned int base_descriptor;
  SdsSymbol *cursor;

  candidate_count = 0;
  best_operator = 0;
  *ambiguous_out = 0;
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&cursor->type_header) && (member->member_function_flags & 0x10) != 0 )
    {
      rank = rank_callback(cursor);
      if ( rank <= 0 )
      {
        if ( !rank )
        {
          ++candidate_count;
          if ( !best_operator )
            best_operator = cursor;
        }
      }
      else
      {
        candidate_count = 1;
        best_operator = cursor;
      }
    }
  }
  if ( candidate_count < 2 )
  {
    cursor = class_record;
    while ( 1 )
    {
      cursor = next_base_class_record(cursor);
      if ( !cursor )
        break;
      base_descriptor = ccm_function_descriptor(&cursor->type_header);
      if ( !cxx_visit_base_once((SdsSymbol *)base_descriptor, (SdsSymbol **)access_class, (int *)access_flags) )
      {
        base_operator = (SdsSymbol *)find_conversion_operator(base_descriptor, rank_callback, ambiguous_out, access_class, access_flags);
        if ( base_operator )
        {
          if ( !best_operator )
            best_operator = base_operator;
          if ( *ambiguous_out )
            return best_operator;
          if ( candidate_count && lib_strcmp(best_operator->name, base_operator->name) )
          {
            *ambiguous_out = 1;
            return best_operator;
          }
          candidate_count = 1;
        }
      }
    }
    return best_operator;
  }
  else
  {
    *ambiguous_out = 1;
    return best_operator;
  }
}
