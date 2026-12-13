#include "compiler_abi.h"
extern void *current_use_context;
extern int __cdecl clear_use_list(int);
extern SdsSourceScopeOwner *__cdecl variable_owner(signed char flags, unsigned int *source_record);
extern char __cdecl alias_access_kind(int, SdsTypeHeader *type_header);
extern void __cdecl set_owner_access(int, char, unsigned int *, SdsExpression *expression, unsigned int *);
extern unsigned int operand_cost_by_class[42];
extern void __cdecl note_use_routing(SdsExpression *expression_or_null, void *owner_identity, int);
extern void __cdecl note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);
extern void __cdecl note_use_multiplicity(SdsExpression *expression_or_null, void *owner_identity, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bad_asmt_type[];
int *__cdecl note_asm_operands(void *asm_context, int *operand_list);

int *__cdecl note_asm_operands(void *asm_context, int *operand_list)
{
  int *result;
  int operand_kind;
  SdsSourceScopeOwner *owner_or_null;
  char access_kind;
  int operand_symbol;
  int *operand;

  current_use_context = asm_context;
  clear_use_list((int)asm_context);
  result = operand_list;
  for ( operand = operand_list; operand; operand = (int *)*operand )
  {
    operand_kind = *((char *)operand + 6);
    if ( operand_kind != 1 )
    {
      if ( operand_kind == 2 )
      {
        operand_symbol = operand[2];
        *(unsigned int *)(operand_symbol + 8) |= 0x800000u;
        if ( (*(unsigned char *)(operand_symbol + 9) & 3) != 0 )
        {
          owner_or_null = variable_owner(4, (unsigned int *)operand_symbol);
          access_kind = alias_access_kind(operand_symbol, (SdsTypeHeader *)(operand_symbol + 24));
          set_owner_access((int)owner_or_null, access_kind, &operand_cost_by_class[2 * access_kind], 0, 0);
          note_use_routing(0, owner_or_null, 0);
          note_use_related(0, owner_or_null, 0);
          note_use_multiplicity(0, owner_or_null, 0);
        }
      }
      else
      {
        ccm_template_error(str_bad_asmt_type);
      }
    }
    result = (int *)*operand;
  }
  return result;
}
