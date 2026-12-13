#include "compiler_abi.h"
extern char name_list_kept;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int name_list_head;
int __cdecl add_name_to_list(char *name);

int __cdecl add_name_to_list(char *name)
{
  int result;
  int record;
  int created;

  result = name_list_kept;
  if ( name_list_kept )
  {
    ccm_create_internal_symbol(&created, name, 0, 0);
    record = created;
    *(unsigned int *)(created + 8) |= 8u;
    *(unsigned int *)(record + 32) = name_list_head;
    name_list_head = created;
    return created;
  }
  return result;
}
