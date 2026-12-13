/* When bit 7 of the +0x07 parameter byte is set on either side, the assignability check returns
 * true without walking the parameters. */
#include "compiler_abi.h"
#include "symbol_kinds.h"

SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
int lib_strcmp(const char *Str1, const char *Str2);
extern char destination_parameter_object_name[];
extern char source_parameter_object_name[];
int copy_words8(unsigned int *, unsigned int *);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int ccm_derivation_kind(SdsTypeHeader *type_header);
int types_assignable(unsigned int *, unsigned int *, int);
extern char remaining_parameter_object_name[];
int parameters_assignable(SdsSymbol *target_cursor, SdsSymbol *source_cursor, int mode)
{
  SdsTypeHeader source;
  SdsTypeHeader type_header;
  int target_variadic;
  SdsSymbol *leading_record;
  SdsSymbol *record;
  int leading_names;

  if ( !target_cursor || !source_cursor )
    return 1;
  if ( (target_cursor->parameter_flags & SDS_NOMINAL_UNCHECKED_PARAMETERS) != 0
    || (source_cursor->parameter_flags & SDS_NOMINAL_UNCHECKED_PARAMETERS) != 0 )
    return 1;
  if ( (target_cursor->formal_parameter_flags & 1) == 0 && (source_cursor->formal_parameter_flags & 1) == 0 )
    return 1;
  leading_names = (mode & 8) != 0;
  leading_record = 0;
  while ( 1 )
  {
    record = *next_parameter_record(&target_cursor, &target_cursor);
    if ( record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    if ( leading_names )
    {
      if ( !lib_strcmp(record->name, destination_parameter_object_name) )
      {
        leading_record = target_cursor;
        record = *next_parameter_record(&target_cursor, &target_cursor);
        if ( record->record_class == SDS_SYMBOL_FORMAL_END )
          break;
      }
    }
    if ( (*next_parameter_record(&source_cursor, &source_cursor))->record_class == SDS_SYMBOL_FORMAL_END )
      return 0;
    if ( leading_names && !lib_strcmp(source_cursor->name, source_parameter_object_name) )
    {
      if ( (mode & 1) != 0
        && leading_record
        && ((source_cursor->type_header.kind_qualifiers & 0xC0 ^ leading_record->type_header.kind_qualifiers) & 0xC0) != 0 )
      {
        return 0;
      }
      if ( (*next_parameter_record(&source_cursor, &source_cursor))->record_class == SDS_SYMBOL_FORMAL_END )
        return 0;
    }
    leading_names = 0;
    copy_words8(&type_header, &target_cursor->type_header.kind_qualifiers);
    copy_words8(&source, &source_cursor->type_header.kind_qualifiers);
    if ( !types_assignable(&type_header, &source, mode & 0xFFFFFFF5) )
    {
      if ( (mode & 2) == 0 )
        return 0;
      if ( type_header.derivation_count
        || source.derivation_count
        || !types_assignable(&type_header, &source, mode & 0xFFFFFFFE) )
      {
        if ( type_header.derivation_count == 1
          && (ccm_derivation_kind(&type_header) & 8) != 0
          && !source.derivation_count )
        {
          ccm_header_base_step(&type_header, &type_header);
        }
        else
        {
          if ( source.derivation_count != 1
            || (ccm_derivation_kind(&source) & 8) == 0
            || type_header.derivation_count )
          {
            return 0;
          }
          ccm_header_base_step(&source, &source);
        }
        if ( !types_assignable(&type_header, &source, mode) )
          return 0;
      }
    }
  }
  target_variadic = record->payload & 1;
  record = *next_parameter_record(&source_cursor, &source_cursor);
  if ( leading_names && record->record_class != SDS_SYMBOL_FORMAL_END && !lib_strcmp(record->name, remaining_parameter_object_name) )
  {
    if ( (mode & 1) != 0
      && leading_record
      && ((source_cursor->type_header.kind_qualifiers & 0xC0 ^ leading_record->type_header.kind_qualifiers) & 0xC0) != 0 )
    {
      return 0;
    }
    record = *next_parameter_record(&source_cursor, &source_cursor);
  }
  return record->record_class == SDS_SYMBOL_FORMAL_END && (record->payload & 1) == target_variadic;
}
