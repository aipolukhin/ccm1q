#include "compiler_abi.h"
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl copy_type_derivations(SdsTypeHeader *type_header, SdsTypeHeader *, unsigned int);
extern int __cdecl set_derivation(int, int, int, int);
extern unsigned int __cdecl derivation_payload_at(SdsTypeHeader *type_header, int index);
extern unsigned int __cdecl set_derivation_at(SdsTypeHeader *, int, unsigned int, int);
SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *type_header, char base_qualifier, int pointer_qualifier);

SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *type_header, char base_qualifier, int pointer_qualifier)
{
  SdsTypeHeader *result;
  int derivation_payload;
  int index;
  SdsTypeHeader saved_type;
  SdsTypeHeader *derivation_kind_value;

  index = 0;
  for ( result = (SdsTypeHeader *)derivation_kind_at(type_header, 0);
        ;
        result = (SdsTypeHeader *)derivation_kind_at(type_header, index) )
  {
    derivation_kind_value = result;
    if ( !result )
    {
      type_header->kind_qualifiers |= base_qualifier;
      return type_header;
    }
    if ( derivation_kind_value == (SdsTypeHeader *)2 )
      return result;
    if ( derivation_kind_value != (SdsTypeHeader *)3 )
      break;
    ++index;
  }
  copy_words8(&saved_type, type_header);
  copy_type_derivations(&saved_type, type_header, 0);
  if ( ((unsigned char)derivation_kind_value & 0x10) == 0 )
    return (SdsTypeHeader *)set_derivation((int)type_header, index, (unsigned int)derivation_kind_value | pointer_qualifier, 0);
  derivation_payload = derivation_payload_at(&saved_type, index);
  return (SdsTypeHeader *)set_derivation_at(type_header, index, (unsigned int)derivation_kind_value | pointer_qualifier, derivation_payload);
}
