#include "compiler_abi.h"
extern int *__cdecl first_live_use(unsigned int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_live_at_exit[];
extern int ccm1q_ref_membership;
extern int __cdecl successor_has_bit(int, unsigned int);
int __cdecl live_at_exit(unsigned int *live_record);

int __cdecl live_at_exit(unsigned int *live_record)
{
  int exit_index;
  unsigned int *exit_chunk;
  int loop_record;
  int *live_use;
  int live;
  unsigned int membership_bit;

  live_use = first_live_use(live_record);
  if ( !live_use )
    ccm_template_error(str_live_at_exit);
  membership_bit = *(unsigned int *)(live_use[4] + 32);
  if ( membership_bit == -1 )
    return 1;
  live = 0;
  loop_record = ccm1q_ref_membership;
  if ( (*(unsigned char *)(ccm1q_ref_membership + 24) & 2) != 0 )
    live = successor_has_bit(*(unsigned int *)(ccm1q_ref_membership + 12), membership_bit);
  for ( exit_chunk = *(unsigned int **)(loop_record + 16); !live && exit_chunk; exit_chunk = (unsigned int *)*exit_chunk )
  {
    for ( exit_index = 0; (signed int)exit_chunk[1] > (signed int)exit_index; ++exit_index )
    {
      if ( (*((unsigned char *)exit_chunk + exit_index + 104) & 2) != 0 )
        live |= successor_has_bit(exit_chunk[exit_index + 2], membership_bit);
    }
  }
  return live;
}
