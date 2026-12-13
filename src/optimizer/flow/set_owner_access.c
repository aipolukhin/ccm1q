#include "compiler_abi.h"
extern SdsSourceScopeOwner *__cdecl ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
void __cdecl set_owner_access(int access_owner, char access_kind, unsigned int *access_pair, SdsExpression *expression, int inner_pair);

void __cdecl set_owner_access(int access_owner, char access_kind, unsigned int *access_pair, SdsExpression *expression, int inner_pair)
{
  int pair_high;
  SdsSourceScopeOwner *inner_owner;

  if ( access_owner )
  {
    *(unsigned char *)(access_owner + 48) = access_kind;
    pair_high = access_pair[1];
    *(unsigned int *)(access_owner + 56) = *access_pair;
    *(unsigned int *)(access_owner + 60) = pair_high;
    if ( access_kind == 18 )
    {
      inner_owner = ccm_get_expression_owner(expression, *(unsigned char *)(access_owner + 20) & 4, *(void **)(access_owner + 36));
      expression->rewrite_owner = (unsigned int)inner_owner;
      set_owner_access(inner_owner, 16, inner_pair, 0, 0);
      *(unsigned int *)(access_owner + 52) = inner_owner;
    }
    else
    {
      *(unsigned int *)(access_owner + 52) = 0;
    }
  }
}
