#include "compiler_abi.h"
extern char wanted_opcode;
extern int opcode_present;
extern void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *));
extern void __cdecl opcode_present_callback(SdsExpression *);
int __cdecl tree_has_opcode(SdsExpression *node, char wanted_code);

int __cdecl tree_has_opcode(SdsExpression *node, char wanted_code)
{
  wanted_opcode = wanted_code;
  opcode_present = 0;
  ccm_walk_tree_preorder(node, opcode_present_callback);
  return opcode_present;
}
