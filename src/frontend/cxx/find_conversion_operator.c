#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int header_is_function(SdsTypeHeader *type_header);
SdsSymbol *next_base_class_record(SdsSymbol *record);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int lib_strcmp(const char *Str1, const char *Str2);

SdsSymbol *find_conversion_operator(
        SdsSymbol *class_record,
        SdsConversionRanker rank_callback,
        int *ambiguous_out,
        SdsSymbol **visited,
        int *visited_count)
{
  int candidate_count;
  int rank;
  SdsSymbol *base_operator;
  SdsSymbol *best_operator;
  SdsSymbol *member;
  SdsSymbol *base_descriptor;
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
    if ( header_is_function(&cursor->type_header) && (member->member_function_flags & SDS_MEMBER_CONVERSION_OPERATOR) != 0 )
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
      base_descriptor = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
      if ( !cxx_visit_base_once(base_descriptor, visited, visited_count) )
      {
        base_operator = find_conversion_operator(base_descriptor, rank_callback, ambiguous_out, visited, visited_count);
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
