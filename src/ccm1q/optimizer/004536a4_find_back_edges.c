/* 004536a4. Walk the dominator tree and add a natural loop for each back
 * edge from a predecessor dominated by the current block. */
#include "ccm1q_raw.h"
#include "dominator_links.h"
extern _DWORD __cdecl add_natural_loop(SdsSourceFlowBlockCandidate *, SdsSourceFlowBlockCandidate *) __asm__("FUN_0045376e");
extern int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a883");
int __cdecl find_back_edges(SdsSourceFlowBlockCandidate *first) __asm__("FUN_004536a4");

int __cdecl find_back_edges(SdsSourceFlowBlockCandidate *first)
{
  int result; // eax
  SdsSourceFlowBlockCandidate *predecessor; // [esp+Ch] [ebp-14h]
  int pred_index; // [esp+10h] [ebp-10h]
  unsigned __int16 pred_count; // [esp+14h] [ebp-Ch]
  int child; // [esp+18h] [ebp-8h]
  SdsSourceNeighborChunkCandidate *pred_chunk; // [esp+1Ch] [ebp-4h]

  for ( pred_chunk = first->neighbor_chunks_60; pred_chunk; pred_chunk = pred_chunk->next )
  {
    pred_count = pred_chunk->count;
    for ( pred_index = 0; pred_count > pred_index; ++pred_index )
    {
      predecessor = *(&pred_chunk->first_neighbor_08 + pred_index);
      if ( block_in_relation(first, predecessor) )
        add_natural_loop(first, predecessor);
    }
  }
  result = *dominator_first_child_slot(first);
  for ( child = result; child; child = result )
  {
    find_back_edges((SdsSourceFlowBlockCandidate *)child);
    result = *dominator_next_sibling_slot((SdsSourceFlowBlockCandidate *)child);
  }
  return result;
}
