/* Adds the virtual-base start marker, records each virtual base once and allocates its object offset. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_vbst[];
extern int allocation_size;
extern SdsSymbol *cxx_current_class;
extern char str_vboa[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeader *type_header);
extern int __cdecl cxx_needs_virtual_base_offset_slot(const SdsSymbol *);
extern char str_vbas[];
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
void __cdecl cxx_place_virtual_base_members(SdsSymbol *root_class, SdsSymbol **visited, int *count);

void __cdecl cxx_place_virtual_base_members(
        SdsSymbol *root_class,
        SdsSymbol **visited,
        int *count)
{
  SdsSymbol *result;
  int extra_slot_offset;
  int virtual_base_offset;
  int inserted_record;
  SdsTypeHeader member_type;
  unsigned int *record_words;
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
        record_words = (unsigned int *)*ccm_create_internal_symbol(&inserted_record, str_vbst, SDS_SYMBOL_MEMBER, 0);
        record_words[1] = allocation_size;
        record_words[2] |= 8u;
        cxx_current_class->flags &= ~0x2000000u;
        cxx_current_class->flags |= 0x4000000u;
      }
      if ( (base->flags & 0x10) != 0 )
      {
        if ( cxx_needs_virtual_base_offset_slot(base) )
        {
          record_words = (unsigned int *)*ccm_create_internal_symbol(&inserted_record, str_vboa, SDS_SYMBOL_MEMBER, 0);
          member_type.kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
          member_type.derivation_count = 0;
          copy_words8(record_words + 6, &member_type);
          extra_slot_offset = cxx_allocate_virtual_member_offset(&allocation_size, &member_type);
          *(unsigned int *)(inserted_record + 4) = extra_slot_offset;
        }
      }
      record_words = (unsigned int *)*ccm_create_internal_symbol(&inserted_record, str_vbas, SDS_SYMBOL_MEMBER, 0);
      copy_words8(record_words + 6, &record->type_header.kind_qualifiers);
      copy_words8(&member_type, record_words + 6);
      virtual_base_offset = cxx_allocate_virtual_member_offset(&allocation_size, &member_type);
      *(unsigned int *)(inserted_record + 4) = virtual_base_offset;
    }
  }
}
