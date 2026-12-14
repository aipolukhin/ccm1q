#include "compiler_abi.h"
#include "symbol_kinds.h"

extern char name_list_kept;
int *ccm_create_internal_symbol(int *, char *Source, char, int);
extern SdsSymbol *name_list_head;
int add_name_to_list(char *name)
{
  int result;
  SdsSymbol *created;

  result = name_list_kept;
  if ( name_list_kept )
  {
    ccm_create_internal_symbol((int *)&created, name, 0, 0);
    created->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    created->name_list_next = name_list_head;
    name_list_head = created;
    return (int)created;
  }
  return result;
}
