#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern short function_pointer_width;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl member_function_pointer_bytes(const SdsTypeDescriptor *function_member_owner);
extern short data_pointer_width;
extern int __cdecl member_pointer_bytes(SdsTypeDescriptor *function_member_owner);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
int __cdecl sizeof_units(SdsTypeHeader *type_header);

int __cdecl sizeof_units(SdsTypeHeader *type_header)
{
  int derivation_kind;
  int pointer_units;
  SdsTypeDescriptor *function_member_owner;
  SdsTypeDescriptor *data_member_owner;
  int base_kind;

  derivation_kind = ccm_derivation_kind(type_header);
  if ( derivation_kind )
  {
    if ( derivation_kind == 2 )
    {
      return 0;
    }
    else if ( derivation_kind == 3 )
    {
      return ccm_header_mode_word(type_header);
    }
    else
    {
      if ( derivation_kind_at(type_header, 1) == 2 )
      {
        pointer_units = function_pointer_width;
        if ( (derivation_kind & 0x10) != 0 )
        {
          function_member_owner = struct_descriptor(type_header);
          return member_function_pointer_bytes(function_member_owner);
        }
      }
      else
      {
        pointer_units = data_pointer_width;
        if ( (derivation_kind & 0x10) != 0 )
        {
          data_member_owner = struct_descriptor(type_header);
          return member_pointer_bytes(data_member_owner);
        }
      }
      return pointer_units;
    }
  }
  else
  {
    base_kind = type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    if ( ccm_type_widths[base_kind] < 0 )
    {
      if ( base_kind == 11 )
        return (unsigned short)ccm_header_mode_word(type_header) >> 8;
      else
        return complete_struct_descriptor(type_header)->size;
    }
    else
    {
      return ccm_type_widths[base_kind];
    }
  }
}
