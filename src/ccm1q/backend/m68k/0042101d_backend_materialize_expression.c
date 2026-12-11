/* 0042101d. Materialize an operand in a frame slot when it cannot remain in its register. */
/* IDA 0042101d. The materialized expression clears the +0x28 node word after marking the indirection. Other
 * node variants use this word for context. */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl allocate_frame_slot(_BYTE *, char *Source) __asm__("FUN_00434378");
extern int __cdecl frame_off(int, int) __asm__("FUN_00455426");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern void __cdecl copy_words48(void *, const void *) __asm__("FUN_004291a0");
extern SdsSpillBookkeepingCandidate *__cdecl new_closed_spill(int stack_offset, int stack_delta) __asm__("FUN_004814bb");
extern SdsSpillBookkeepingCandidate *__cdecl new_open_spill() __asm__("FUN_00481561");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl begin_drop_region() __asm__("FUN_00466670");
extern int __cdecl crunch(int, int, int, int *, int, int *) __asm__("FUN_00421eaf");
extern int __cdecl end_drop_region() __asm__("FUN_004666c1");
extern int __cdecl spill_record_set(SdsSpillBookkeepingCandidate *record, int before_position, int after_position, int stack_offset, int stack_delta) __asm__("FUN_00481483");
extern unsigned int __cdecl ccm_release_register(int) __asm__("FUN_00421000");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");

void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode)
{
  _BYTE *frame_address; // eax
  int drop_end_position; // eax
  const void *spill_assignment; // [esp-4h] [ebp-34h]
  int delta_argument; // [esp-4h] [ebp-34h]
  unsigned int before_position; // [esp+Ch] [ebp-24h]
  SdsSpillBookkeepingCandidate *record; // [esp+10h] [ebp-20h]
  int indirection; // [esp+14h] [ebp-1Ch]
  int stack_offset; // [esp+18h] [ebp-18h]
  int slot_type[2]; // [esp+1Ch] [ebp-14h] BYREF
  SdsNodeCandidate *materialized; // [esp+24h] [ebp-Ch]
  SdsNodeCandidate *node_copy; // [esp+28h] [ebp-8h]
  int stack_delta; // [esp+2Ch] [ebp-4h]

  materialized = node;
  if ( !mode
    || materialized->opcode != 10
    || materialized->value_or_left_1c == -1
    || (register_masks[materialized->value_or_left_1c] & registers_taken) != 0 )
  {
    materialized = node;
    copy_words8(slot_type, node);
    stack_delta = allocation_size;
    stack_offset = allocate_frame_slot(slot_type, nullptr);
    stack_delta -= allocation_size;
    frame_address = (_BYTE *)frame_off(stack_offset, (int)slot_type);
    indirection = make_indirection(frame_address);
    materialized = (SdsNodeCandidate *)indirection;
    *(_WORD *)(indirection + 8) |= 1u;
    materialized->unknown_28 = 0;
    if ( node->opcode == 10 && node->value_or_left_1c == -1 )
    {
      copy_words48(node, materialized);
      new_closed_spill(stack_offset, stack_delta);
    }
    else
    {
      record = new_open_spill();
      *(_DWORD *)(indirection + 40) = record;
      node_copy = backend_copy_expression_node(node);
      spill_assignment = (const void *)make_node(51, indirection, (int)node_copy, (int)slot_type);
      copy_words48(node, spill_assignment);
      select_section(0);
      before_position = begin_drop_region();
      crunch((int)node, 0, 80, nullptr, 0, nullptr);
      delta_argument = stack_delta;
      drop_end_position = end_drop_region();
      spill_record_set(record, before_position, drop_end_position, stack_offset, delta_argument);
    }
  }
  else
  {
    ccm_release_register(materialized->value_or_left_1c);
    node->value_or_left_1c = -1;
  }
}
