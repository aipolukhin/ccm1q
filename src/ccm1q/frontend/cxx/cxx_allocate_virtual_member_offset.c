/* Aligns the next offset, advances it by the occupied size, and returns the original offset for this member. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbst[];
int __cdecl cxx_allocate_virtual_member_offset(int *next_offset, SdsTypeHeader *type_header);

int __cdecl cxx_allocate_virtual_member_offset(int *next_offset, SdsTypeHeader *type_header)
{
  SdsSymbol *class_record;
  int occupied_bytes;
  int aligned_offset;
  SdsSymbol *record;
  int alignment_mask;

  alignment_mask = type_alignment(type_header);
  if ( compiler_options.word_align_aggregates && alignment_mask == 4 )
    alignment_mask = 2;
  --alignment_mask;
  while ( (*next_offset & alignment_mask) != 0 )
    ++*next_offset;
  aligned_offset = *next_offset;
  occupied_bytes = backend_type_size_bytes(type_header);
  if ( !type_header->derivation_count && type_header->kind_qualifiers == 10 )
  {
    class_record = (SdsSymbol *)ccm_function_descriptor(type_header);
    record = next_base_class_record(class_record);
    if ( record )
    {
      while ( 1 )
      {
        next_member_record(&record, &record);
        if ( !record || record->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(str_vbst, record->name) )
        {
          occupied_bytes = record->payload;
          break;
        }
      }
    }
  }
  *next_offset += occupied_bytes;
  return aligned_offset;
}
