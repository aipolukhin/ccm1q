#include "compiler_abi.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern unsigned int __cdecl set_derivation_at(SdsTypeHeader *, unsigned int, unsigned int, int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int *__cdecl replace_descriptor(int *symbols, int new_descriptor, int old_descriptor);

int *__cdecl replace_descriptor(int *symbols, int new_descriptor, int old_descriptor)
{
  int *result;
  SdsTypeHeader type_header;
  unsigned int descriptor;
  int step_kind;
  int *symbol;

  result = symbols;
  for ( symbol = symbols; symbol; symbol = (int *)*symbol )
  {
    if ( (symbol[2] & 0x40) != 0 )
    {
      copy_words8(&type_header, symbol + 6);
      while ( 1 )
      {
        step_kind = ccm_derivation_kind(&type_header);
        if ( !step_kind )
          break;
        if ( step_kind == 2 || step_kind >= 16 && step_kind <= 19 )
        {
          descriptor = ccm_function_descriptor(&type_header);
          if ( old_descriptor == descriptor )
            set_derivation_at(&type_header, 0, step_kind, new_descriptor);
        }
        ccm_header_base_step(&type_header, &type_header);
      }
      if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9
        && ((type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xA || (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNION) )
      {
        descriptor = ccm_function_descriptor(&type_header);
        if ( old_descriptor == descriptor )
          set_derivation_at(&type_header, 0, 0, new_descriptor);
      }
    }
    result = (int *)*symbol;
  }
  return result;
}
