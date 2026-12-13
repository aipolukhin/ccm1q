#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_remove_life[];
int __cdecl remove_life(unsigned int *list, unsigned int *life);

int __cdecl remove_life(unsigned int *list, unsigned int *life)
{
  unsigned int *cell;
  unsigned int *link_cell;

  for ( link_cell = list; list; link_cell = (unsigned int *)*link_cell )
  {
    cell = (unsigned int *)*link_cell;
    if ( *(unsigned char *)(*link_cell + 20) != 81 || cell == life )
      break;
  }
  if ( cell != life )
    return ccm_template_error(str_remove_life);
  *link_cell = *cell;
  --list[1];
  return (int)list;
}
