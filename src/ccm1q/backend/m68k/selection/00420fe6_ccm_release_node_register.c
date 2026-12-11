/* 00420fe6 ccm_release_node_register (READ: crunch spec) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_release_register(_DWORD) __asm__("FUN_00421000");
int __cdecl ccm_release_node_register(int node) __asm__("FUN_00420fe6");

int __cdecl ccm_release_node_register(int node)
{
  return ccm_release_register(*(_DWORD *)(node + 28));
}
