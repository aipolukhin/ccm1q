#include "compiler_abi.h"
#include "symbol_kinds.h"

unsigned int *allocate_derivation_table(unsigned int *, int);
int make_tagged_type(int type_address, int tag_address)
{
  SdsTypeHeader *type = (SdsTypeHeader *)type_address;
  const SdsSymbol *tag = (const SdsSymbol *)tag_address;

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
  allocate_derivation_table((unsigned int *)&type->derivation_table, 1);
  type->derivation_index = 0;
  return set_derivation_at(type, 0, 0, tag_address);
}
