#include "compiler_abi.h"
#include "type_queries.h"
#include "symbol_kinds.h"

void make_tagged_type(SdsTypeHeader *type, const SdsSymbol *tag)
{
  switch ( tag->record_class )
  {
    case SDS_SYMBOL_STRUCT_TAG:
      type->kind_qualifiers = CCM1Q_TYPE_KIND_STRUCT;
      break;
    case SDS_SYMBOL_UNION_TAG:
      type->kind_qualifiers = CCM1Q_TYPE_KIND_UNION;
      break;
    case SDS_SYMBOL_ENUM_TAG:
      type->kind_qualifiers = CCM1Q_TYPE_KIND_ENUM;
      break;
  }
  type->derivation_count = 0;
  type->derivation_table = allocate_derivation_table(1);
  type->derivation_index = 0;
  set_derivation_at(type, 0, 0, (int)tag);
}
