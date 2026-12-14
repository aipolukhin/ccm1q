#include "declarator_types.h"
#include "record_copy.h"
#include "symbol_kinds.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);

void decay_parameter_type(SdsSymbol *symbol)
{
  SdsTypeHeader parameter_type;
  SdsTypeHeader pointer_type;

  if (symbol->record_class == SDS_SYMBOL_BASE_CLASS && (symbol->flags & SDS_BASE_VIRTUAL))
  {
    copy_type_header(&parameter_type, &symbol->type_header);
    make_pointer_type(&parameter_type, &pointer_type);
    copy_type_header(&symbol->type_header, &pointer_type);
  }
}
