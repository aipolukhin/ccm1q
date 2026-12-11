/* 00449dc1 layout_initializer_type (READ: the initialized type laid out in the data (allocate_member_offset; an array's length completed from the initializer)) */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int cxx_constructor_initializer __asm__("DAT_004bdc10");
extern int initializer_offset __asm__("DAT_004bd62c");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern _DWORD __cdecl initialize_array(SdsTypeHeaderCandidate *source) __asm__("FUN_0044a659");
extern void __cdecl cxx_construct_object(SdsTypeHeaderCandidate *object_type, int parenthesized) __asm__("FUN_00426001");
extern void __cdecl initialize_struct(SdsTypeHeaderCandidate *) __asm__("FUN_0044a9cb");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *) __asm__("FUN_0042f697");
extern void __cdecl initialize_scalar(SdsTypeHeaderCandidate *) __asm__("FUN_00449ec9");
int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00449dc1");

int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header)
{
  int byte_count; // [esp+Ch] [ebp-10h] BYREF
  int base_code; // [esp+10h] [ebp-Ch]
  int open_bound; // [esp+14h] [ebp-8h]
  int constructor_initializer; // [esp+18h] [ebp-4h]

  base_code = type_base_code(type_header);
  constructor_initializer = cxx_constructor_initializer;
  cxx_constructor_initializer = 0;
  open_bound = 0;
  byte_count = initializer_offset;
  if ( base_code != 768 || ccm_header_mode_word(type_header) )
    initializer_offset = allocate_member_offset(&byte_count, type_header, 5, nullptr);
  if ( base_code == 768 )
  {
    open_bound = initialize_array(type_header);
  }
  else if ( base_code == 10 )
  {
    if ( opt_50_dialect && cxx_is_constructed_aggregate(type_header) )
      cxx_construct_object(type_header, constructor_initializer);
    else
      initialize_struct(type_header);
  }
  else
  {
    initialize_scalar(type_header);
  }
  initializer_offset = byte_count;
  return open_bound;
}
