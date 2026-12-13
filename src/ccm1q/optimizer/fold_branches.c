#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int __cdecl number_blocks(unsigned int *);
extern int unreachable_last_line;
extern int unreachable_first_line;
extern unsigned int __cdecl opt_fold(unsigned int *, int, int);
extern int __cdecl bb_aire(int, int);
extern unsigned int __cdecl no_code_after(int *);
extern int __cdecl block_ends_in_jump(int);
extern int warn_unreachable_code(void);
extern unsigned int __cdecl opt_tail(unsigned int *);
extern unsigned int *__cdecl rebuild_items(unsigned int *);
int __cdecl fold_branches(unsigned int *first_block, int fold_mode, int tail_pass);

int __cdecl fold_branches(unsigned int *first_block, int fold_mode, int tail_pass)
{
  int *next_action;
  unsigned int *previous_action;
  int *label_action;
  unsigned int *jump_block;
  int tail_changed;
  int jump_target;
  int any_changes;
  int tail_fold_changes;
  int jump_fold_changes;

  any_changes = 0;
  do
  {
    tail_changed = 0;
    number_blocks(first_block);
    unreachable_last_line = 0;
    unreachable_first_line = 0;
    if ( !fold_mode )
      any_changes |= opt_fold(first_block, compiler_options.extended_branch_folding == 0 ? 0 : 0x2001, 0);
    tail_fold_changes = opt_fold(first_block, 4096, fold_mode) | any_changes;
    jump_fold_changes = opt_fold(first_block, 1586, fold_mode) | tail_fold_changes;
    if ( !fold_mode )
    {
      for ( jump_block = first_block; jump_block; jump_block = (unsigned int *)*jump_block )
      {
        if ( block_ends_in_jump((int)jump_block) )
        {
          jump_target = jump_block[10];
          bb_aire(jump_target, (int)jump_block);
          if ( jump_block != (unsigned int *)jump_target )
          {
merge_jump_block_actions:
            previous_action = 0;
            for ( label_action = (int *)jump_block[4]; label_action; label_action = (int *)*label_action )
            {
              if ( *((unsigned char *)label_action + 21) == 5 && *(unsigned char *)(label_action[6] + 20) == 20 && no_code_after(label_action) )
              {
                next_action = (int *)*label_action;
                if ( previous_action )
                  *previous_action = next_action;
                else
                  jump_block[4] = next_action;
                if ( next_action )
                  next_action[1] = (int)previous_action;
                else
                  jump_block[5] = previous_action;
                *label_action = *(unsigned int *)(jump_target + 16);
                label_action[1] = 0;
                if ( *(unsigned int *)(jump_target + 16) )
                  *(unsigned int *)(*(unsigned int *)(jump_target + 16) + 4) = label_action;
                else
                  *(unsigned int *)(jump_target + 20) = label_action;
                *(unsigned int *)(jump_target + 16) = label_action;
                goto merge_jump_block_actions;
              }
              previous_action = label_action;
            }
          }
        }
      }
    }
    any_changes = opt_fold(first_block, (compiler_options.extended_branch_folding == 0 ? 0 : 0x4000) | 0x1B9CE, fold_mode) | jump_fold_changes;
    if ( unreachable_last_line )
      warn_unreachable_code();
    if ( tail_pass && opt_tail(first_block) )
    {
      any_changes |= 1u;
      tail_changed = 1;
      fold_mode |= 1u;
    }
  }
  while ( tail_changed );
  rebuild_items(first_block);
  return any_changes;
}
