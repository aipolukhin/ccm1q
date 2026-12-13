#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern int registers_taken;
int __cdecl ccm_is_temporary_register_node(int node);

int __cdecl ccm_is_temporary_register_node(int node)
{
  return *(unsigned char *)(node + 10) == 10
      && (*(unsigned int *)(node + 28) == -1
       || (register_masks[*(unsigned int *)(node + 28)] & registers_taken) == 0);
}
