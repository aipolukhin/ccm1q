/* 00499700 runtime_add_cell (READ: C runtime (_add): a word appended in a malloc'd cell to the runtime list DAT_004bc31c / DAT_004bc328) */
#include "ccm1q_raw.h"
extern void *__cdecl runtime_malloc(size_t Size) __asm__("FUN_00498900");
extern int runtime_list_tail_address __asm__("DAT_004bc328");
extern void *runtime_list_head __asm__("DAT_004bc31c");
int __cdecl runtime_add_cell(int value) __asm__("_add");

int __cdecl runtime_add_cell(int value)
{
  _DWORD *cell; // eax

  cell = runtime_malloc(8u);
  if ( !cell )
    return -1;
  *cell = value;
  cell[1] = 0;
  if ( runtime_list_head )
    *(_DWORD *)(runtime_list_tail_address + 4) = cell;
  else
    runtime_list_head = cell;
  runtime_list_tail_address = (int)cell;
  return 0;
}
