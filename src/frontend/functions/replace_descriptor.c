#include "cxx_parse_state.h"
#include "type_queries.h"
#include "record_copy.h"
#include "symbol_kinds.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);

void replace_descriptor(SdsSymbol *symbols, SdsSymbol *replacement, const SdsSymbol *previous)
{
  SdsSymbol *symbol;

  for (symbol = symbols; symbol; symbol = symbol->next)
  {
    SdsTypeHeader type;
    int derivation;
    int base_kind;

    if (!(symbol->flags & SDS_SYMBOL_HAS_TYPE_RECORD))
      continue;

    copy_type_header(&type, &symbol->type_header);
    while ((derivation = ccm_derivation_kind(&type)) != 0)
    {
      if ((derivation == SDS_DERIVATION_FUNCTION ||
           (derivation >= SDS_DERIVATION_MEMBER_POINTER && derivation <= SDS_DERIVATION_MEMBER_POINTER + 3)) &&
          ccm_function_descriptor(&type) == (unsigned int)previous)
        set_derivation_at(&type, 0, derivation, (int)replacement);

      ccm_header_base_step(&type, &type);
    }

    base_kind = type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    if ((base_kind == CCM1Q_TYPE_KIND_ENUM || base_kind == CCM1Q_TYPE_KIND_STRUCT ||
         base_kind == CCM1Q_TYPE_KIND_UNION) &&
        ccm_function_descriptor(&type) == (unsigned int)previous)
      set_derivation_at(&type, 0, 0, (int)replacement);
  }
}
