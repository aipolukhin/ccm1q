#include "compiler_abi.h"
extern SdsExpression *__cdecl make_variable_node(int);
extern int __cdecl ccm_expression_identity(int);
extern int __cdecl ccm_identity_bucket(unsigned int);
extern int __cdecl ccm_same_expression(int, int);
extern SdsSourceScopeOwner *scope_owner_list;
extern int __cdecl ccm_template_error(char *Source);
extern char str_sym_to_objn[];
SdsSourceScopeOwner *__cdecl sym_to_objn(int symbol);

SdsSourceScopeOwner *__cdecl sym_to_objn(int symbol)
{
  int owner;
  SdsSourceScopeOwner *scope_owner;
  SdsExpression *variable_node;
  unsigned int identity;

  variable_node = make_variable_node(symbol);
  identity = ccm_expression_identity((int)variable_node);
  for ( owner = ccm_identity_bucket(identity);
        owner && ((*(unsigned char *)(owner + 20) & 6) != 6 || *(unsigned int *)(owner + 16) != identity || !ccm_same_expression((int)variable_node, *(unsigned int *)(owner + 12)));
        owner = *(unsigned int *)(owner + 8) )
  {
    ;
  }
  if ( owner )
    return (SdsSourceScopeOwner *)owner;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    if ( (void *)symbol == scope_owner->source_analysis_or_payload )
      return scope_owner;
  }
  if ( *(unsigned char *)(symbol + 20) == 102 )
    ccm_template_error(str_sym_to_objn);
  return 0;
}
