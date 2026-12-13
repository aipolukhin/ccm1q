#include "compiler_abi.h"
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl copy_type_derivations(SdsTypeHeader *type_header, SdsTypeHeader *, unsigned int);
extern int __cdecl set_derivation(int, int, int, int);
extern unsigned int __cdecl derivation_payload_at(SdsTypeHeader *type_header, int index);
extern unsigned int __cdecl set_derivation_at(SdsTypeHeader *, int, unsigned int, int);
SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char base_qualifier_mask, int derived_qualifier_mask);

SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char base_qualifier_mask, int derived_qualifier_mask)
{
  SdsTypeHeader *result;
  int derivation_payload;
  int index;
  SdsTypeHeader previous_type;
  SdsTypeHeader *derivation_result;

  index = 0;
  for ( result = (SdsTypeHeader *)derivation_kind_at(type_header, 0);
        ;
        result = (SdsTypeHeader *)derivation_kind_at(type_header, index) )
  {
    derivation_result = result;
    if ( !result )
    {
      type_header->kind_qualifiers &= ~base_qualifier_mask;
      return type_header;
    }
    if ( derivation_result == (SdsTypeHeader *)2 )
      return result;
    if ( derivation_result != (SdsTypeHeader *)3 )
      break;
    ++index;
  }
  copy_words8(&previous_type, type_header);
  copy_type_derivations(&previous_type, type_header, 0);
  if ( ((unsigned char)derivation_result & 0x10) == 0 )
    return (SdsTypeHeader *)set_derivation((int)type_header, index, (unsigned int)derivation_result & ~derived_qualifier_mask, 0);
  derivation_payload = derivation_payload_at(&previous_type, index);
  return (SdsTypeHeader *)set_derivation_at(type_header, index, (unsigned int)derivation_result & ~derived_qualifier_mask, derivation_payload);
}
