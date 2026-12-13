#include "compiler_abi.h"
extern int *__cdecl allocate_natural_loop(int *);
extern int ccm1q_ref_member_worklist_storage;
extern int __cdecl add_member_listed(int, int, int);
extern int __cdecl dissolve_loop(int, int);
extern int __cdecl has_unmarked_member(int);
extern int __cdecl same_word_0c(int, int);
extern int __cdecl all_members_listed(int, int);
extern int last_natural_loop;
extern int ccm1q_ref_loop_roots;
extern int __cdecl is_mem_exit(int);
extern int __cdecl keep_deepest_block(int, int);
unsigned int *__cdecl add_natural_loop(int header_block, int back_block);

unsigned int *__cdecl add_natural_loop(int header_block, int back_block)
{
  unsigned int *result;
  int deep_index;
  int member_index;
  int next_sibling;
  unsigned int *outer_loop;
  int pred_index;
  int popped_block;
  int **pred_chunk_view;
  unsigned int *new_loop;
  unsigned int *member_chunk;
  unsigned int *previous_sibling;
  unsigned int *header_loop;
  unsigned int *member_chunk_view;
  unsigned int *loop_view;
  unsigned int *same_header_loop;
  int *pred_chunk;
  unsigned int *next_loop;

  allocate_natural_loop((int *)&new_loop);
  loop_view = new_loop;
  new_loop[3] = header_block;
  *((unsigned char *)loop_view + 24) = back_block == header_block;
  loop_view[4] = 0;
  ccm1q_ref_member_worklist_storage = 0;
  *(unsigned int *)(header_block + 4) |= 0x400u;
  add_member_listed((int)new_loop, back_block, 1);
  while ( ccm1q_ref_member_worklist_storage )
  {
    popped_block = ccm1q_ref_member_worklist_storage;
    ccm1q_ref_member_worklist_storage = *(unsigned int *)(ccm1q_ref_member_worklist_storage + 132);
    for ( pred_chunk = *(int **)(popped_block + 96); pred_chunk; pred_chunk = *pred_chunk_view )
    {
      pred_chunk_view = (int **)pred_chunk;
      for ( pred_index = 0; *((unsigned short *)pred_chunk_view + 2) > pred_index; ++pred_index )
        add_member_listed((int)new_loop, (int)pred_chunk_view[pred_index + 2], 0);
    }
  }
  for ( header_loop = *(unsigned int **)(header_block + 136); header_loop && same_word_0c((int)header_loop, (int)new_loop) && !all_members_listed((int)header_loop, (int)new_loop); header_loop = next_loop )
  {
    next_loop = (unsigned int *)*header_loop;
    if ( has_unmarked_member((int)header_loop) )
      dissolve_loop((int)new_loop, (int)header_loop);
    else
      ++header_loop[5];
  }
  while ( header_loop && !all_members_listed((int)header_loop, (int)new_loop) )
    header_loop = (unsigned int *)*header_loop;
  loop_view = new_loop;
  new_loop[2] = 0;
  if ( header_loop )
  {
    outer_loop = header_loop;
    loop_view[1] = header_loop[2];
    outer_loop[2] = new_loop;
    *loop_view = header_loop;
    loop_view[5] = outer_loop[5] + 1;
    same_header_loop = new_loop;
  }
  else
  {
    if ( ccm1q_ref_loop_roots )
      *(unsigned int *)(last_natural_loop + 4) = new_loop;
    else
      ccm1q_ref_loop_roots = (int)new_loop;
    loop_view[1] = 0;
    *loop_view = 0;
    loop_view[5] = 1;
    last_natural_loop = (int)new_loop;
    same_header_loop = (unsigned int *)ccm1q_ref_loop_roots;
  }
  previous_sibling = 0;
  while ( same_header_loop && (new_loop == same_header_loop || !same_word_0c((int)new_loop, (int)same_header_loop)) )
  {
    previous_sibling = same_header_loop;
    same_header_loop = (unsigned int *)same_header_loop[1];
  }
  if ( same_header_loop )
  {
    next_sibling = same_header_loop[1];
    if ( previous_sibling )
    {
      previous_sibling[1] = next_sibling;
    }
    else if ( new_loop[5] == 1 )
    {
      ccm1q_ref_loop_roots = same_header_loop[1];
    }
    else
    {
      *(unsigned int *)(*same_header_loop + 8) = next_sibling;
    }
    if ( (unsigned int *)last_natural_loop == same_header_loop )
      last_natural_loop = (int)previous_sibling;
    *same_header_loop = new_loop;
    same_header_loop[1] = 0;
    new_loop[2] = same_header_loop;
  }
  if ( is_mem_exit(header_block) )
    *((unsigned char *)loop_view + 24) |= 2u;
  for ( member_chunk = (unsigned int *)loop_view[4]; member_chunk; member_chunk = (unsigned int *)*member_chunk_view )
  {
    member_chunk_view = member_chunk;
    for ( member_index = 0; (signed int)member_chunk_view[1] > (signed int)member_index; ++member_index )
    {
      if ( is_mem_exit(member_chunk_view[member_index + 2]) )
        *((unsigned char *)member_chunk + member_index + 104) |= 2u;
    }
  }
  keep_deepest_block(header_block, (int)new_loop);
  result = (unsigned int *)new_loop[4];
  for ( member_chunk = result; member_chunk; member_chunk = (unsigned int *)*member_chunk_view )
  {
    member_chunk_view = member_chunk;
    for ( deep_index = 0; (signed int)member_chunk_view[1] > (signed int)deep_index; ++deep_index )
      keep_deepest_block(member_chunk_view[deep_index + 2], (int)new_loop);
    result = (unsigned int *)*member_chunk_view;
  }
  return result;
}
