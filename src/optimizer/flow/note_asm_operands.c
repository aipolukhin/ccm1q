#include "compiler_abi.h"
#include "object_uses.h"
#include "symbol_kinds.h"

extern void *current_use_context;
int clear_use_list(int);
SdsSourceScopeOwner *variable_owner(signed char flags, unsigned int *source_record);
char alias_access_kind(int, SdsTypeHeader *type_header);
void note_use_routing(SdsExpression *expression_or_null, void *owner_identity, int);
void note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);
void note_use_multiplicity(SdsExpression *expression_or_null, void *owner_identity, int);
int ccm_template_error(char *Source);
extern char str_bad_asmt_type[];
void note_asm_operands(SdsSourceStatement *statement, const SdsAsmTextRecord *pieces)
{
  current_use_context = statement;
  clear_use_list((int)statement);
  for ( const SdsAsmTextRecord *piece = pieces; piece; piece = piece->next )
  {
    if ( piece->kind == SDS_ASM_LITERAL_TEXT )
      continue;
    if ( piece->kind != SDS_ASM_SYMBOL_REFERENCE )
    {
      ccm_template_error(str_bad_asmt_type);
      continue;
    }

    SdsSymbol *symbol = piece->symbol;
    symbol->flags |= SDS_SYMBOL_ANALYZED_OPERAND;
    if ( symbol->flags & (SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_FORMAL_PARAMETER) )
    {
      SdsSourceScopeOwner *owner = variable_owner(4, (unsigned int *)symbol);
      signed char access_kind = alias_access_kind((int)symbol, &symbol->type_header);
      set_owner_access(owner, access_kind, &operand_cost_by_class[access_kind], 0, 0);
      note_use_routing(0, owner, 0);
      note_use_related(0, owner, 0);
      note_use_multiplicity(0, owner, 0);
    }
  }
}
