/* Adds the virtual-base start marker, records each virtual base once and allocates its object offset. */
#include "compiler_abi.h"
#include "record_copy.h"
#include "symbol_kinds.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_vbst[];
extern int allocation_size;
extern SdsSymbol *cxx_current_class;
unsigned int cxx_allocate_virtual_member_offset(int *, SdsTypeHeader *type_header);
extern char str_vbas[];
int cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
void cxx_place_virtual_base_members(SdsSymbol *root_class, SdsSymbol **visited, int *count);

void cxx_place_virtual_base_members(
        SdsSymbol *root_class,
        SdsSymbol **visited,
        int *count)
{
  SdsSymbol *result;
  int virtual_base_offset;
  int inserted_record;
  SdsTypeHeader member_type;
  SdsSymbol *inserted_member;
  SdsSymbol *base;
  SdsSymbol *record;

  record = root_class;
  while ( 1 )
  {
    result = next_base_class_record(record);
    record = result;
    if ( !result )
      break;
    base = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
    cxx_place_virtual_base_members(base, visited, count);
    if ( (record->flags & 0x2000000) != 0 && !cxx_visit_base_once(base, visited, count) )
    {
      if ( *count == 1 )
      {
        inserted_member = (SdsSymbol *)*ccm_create_internal_symbol(&inserted_record, str_vbst, SDS_SYMBOL_MEMBER, 0);
        inserted_member->payload = allocation_size;
        inserted_member->flags |= 8u;
        cxx_current_class->flags &= ~0x2000000u;
        cxx_current_class->flags |= 0x4000000u;
      }
      inserted_member = (SdsSymbol *)*ccm_create_internal_symbol(&inserted_record, str_vbas, SDS_SYMBOL_MEMBER, 0);
      copy_type_header(&inserted_member->type_header, &record->type_header);
      copy_type_header(&member_type, &inserted_member->type_header);
      virtual_base_offset = cxx_allocate_virtual_member_offset(&allocation_size, &member_type);
      inserted_member->payload = virtual_base_offset;
    }
  }
}
