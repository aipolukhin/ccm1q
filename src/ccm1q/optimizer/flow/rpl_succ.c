#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_rpl_succ[];
extern char str_rpl_succ2[];
extern char str_rpl_succ3[];
extern char str_rpl_succ4[];
int __cdecl rpl_succ(int block, int old_successor, int new_successor);

int __cdecl rpl_succ(int block, int old_successor, int new_successor)
{
  int entry_count;
  int entry_index;
  bool replaced;
  unsigned int *chunk;
  int old_target;
  int switch_target;
  int entry;

  switch ( *(unsigned char *)(block + 36) )
  {
    case 0:
      return 0;
    case 1:
      if ( *(unsigned int *)block != new_successor )
        ccm_template_error(str_rpl_succ);
      return 0;
    case 2:
    case 4:
    case 6:
    case 7:
      old_target = *(unsigned int *)(block + 40);
      if ( old_target != old_successor && old_target != new_successor )
        ccm_template_error(str_rpl_succ2);
      *(unsigned int *)(block + 40) = new_successor;
      return 1;
    case 3:
      if ( *(unsigned int *)(block + 40) == old_successor )
      {
        *(unsigned int *)(block + 40) = new_successor;
        return 1;
      }
      else
      {
        if ( *(unsigned int *)block == old_successor )
        {
          *(unsigned int *)block = new_successor;
        }
        else if ( *(unsigned int *)block != new_successor )
        {
          ccm_template_error(str_rpl_succ3);
        }
        return 0;
      }
    case 5:
      switch_target = *(unsigned int *)(block + 40);
      if ( switch_target == old_successor )
      {
        *(unsigned int *)(block + 40) = new_successor;
        replaced = 1;
      }
      else
      {
        replaced = switch_target == new_successor;
      }
      for ( chunk = *(unsigned int **)(*(unsigned int *)(block + 52) + 4); chunk; chunk = (unsigned int *)*chunk )
      {
        entry_count = chunk[1];
        for ( entry_index = 0; entry_count > entry_index; ++entry_index )
        {
          entry = chunk[2 * entry_index + 3];
          if ( entry == old_successor )
          {
            chunk[2 * entry_index + 3] = new_successor;
            replaced = 1;
          }
          else if ( entry == new_successor )
          {
            replaced = 1;
          }
        }
      }
      if ( !replaced )
        ccm_template_error(str_rpl_succ4);
      return 1;
    default:
      return 1;
  }
}
