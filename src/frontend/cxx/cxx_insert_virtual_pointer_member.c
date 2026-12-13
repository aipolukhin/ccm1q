/* Inserts the hidden virtual table or virtual base pointer member and allocates its offset. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int internal_symbol_tail;
extern int allocation_size;
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_vptr[];
extern char str_ivbp[];
extern int __cdecl make_tagged_type(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeader *type_header);
SdsSymbol *__cdecl cxx_insert_virtual_pointer_member(SdsSymbol *insertion_point, SdsSymbol *base_type, int *pointer_bytes);

SdsSymbol *__cdecl cxx_insert_virtual_pointer_member(SdsSymbol *insertion_point, SdsSymbol *base_type, int *pointer_bytes)
{
  int member_area_start;
  SdsSymbol *cursor;
  SdsTypeHeader pointer_type;
  struct SdsSymbol *saved_next;
  unsigned int *saved_symbol_tail;
  SdsSymbol *inserted_member;
  int next_offset;
  int member_offset;

  saved_symbol_tail = (unsigned int *)internal_symbol_tail;
  saved_next = insertion_point->next;
  member_area_start = allocation_size;
  cursor = insertion_point;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    inserted_member = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
  }
  while ( (inserted_member->flags & 0x2000000) != 0 || header_is_function(&inserted_member->type_header) );
  if ( cursor && inserted_member->record_class == SDS_SYMBOL_MEMBER )
    member_area_start = cursor->payload;
  inserted_member = (SdsSymbol *)*ccm_create_internal_symbol((int *)&cursor, base_type ? str_ivbp : str_vptr, SDS_SYMBOL_MEMBER, 0);
  inserted_member->next = saved_next;
  pointer_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  pointer_type.derivation_count = 1;
  pointer_type.derivation_index = -4;
  pointer_type.derivation_table = 0;
  if ( base_type )
    make_tagged_type((int)&inserted_member->type_header, (int)base_type);
  else
    copy_words8(&inserted_member->type_header.kind_qualifiers, &pointer_type);
  next_offset = member_area_start + *pointer_bytes;
  member_offset = cxx_allocate_virtual_member_offset(&next_offset, &pointer_type);
  *pointer_bytes = next_offset - member_area_start;
  cursor->payload = member_offset;
  if ( saved_next )
  {
    *saved_symbol_tail = 0;
    internal_symbol_tail = (int)saved_symbol_tail;
  }
  insertion_point->next = cursor;
  return cursor;
}
