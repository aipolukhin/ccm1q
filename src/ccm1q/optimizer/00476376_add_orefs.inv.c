/* Inverse of add_orefs (00476376), from its code: over the tree a node with a record list
   (+0x18) copies it (copy_orefs of the record and it: its +8's +0x1c cells' words in
   order); else its object (+0x14) is pushed (push_oref_pair), then by the opcode's class
   flags (DAT_004bd5a0) 0x20 its left (+0x1c), 0x40 its right (+0x20) then its left, the
   opcodes 96 and 97 the template error.  Each step pushes a cell on the record's +0x1c
   list.  So the words the walk pushes in order (an explicit stack) are the list now's
   first cells reversed, the list before after them (inv_add_orefs: 1 with *head_before, 0
   when the cells are not so, -1 past the buffers or at the template error). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opcode_class_flags_orefs[98] __asm__("DAT_004bd5a0");
#define STACK 65536
static const InvNode *stack[STACK];
static unsigned int words[STACK];
int inv_add_orefs(const unsigned int *record, const InvNode *tree, const unsigned int **head_before)
{
  int depth = 0, n = 0;
  const unsigned int *cell;
  if ( tree )
    stack[depth++] = tree;
  while ( depth )
  {
    const InvNode *node = stack[--depth];
    int flags, opcode;
    if ( !node )
      continue;
    if ( node->unknown_18 )
    {
      for ( cell = (const unsigned int *)((const unsigned int *)((const unsigned int *)node->unknown_18)[2])[7]; cell; cell = (const unsigned int *)cell[0] )
      {
        if ( n == STACK )
          return -1;
        words[n++] = cell[1];
      }
      continue;
    }
    if ( node->unknown_14 )
    {
      if ( n == STACK )
        return -1;
      words[n++] = node->unknown_14;
    }
    opcode = (signed char)node->opcode_0a, flags = opcode_class_flags_orefs[opcode];
    if ( depth + 2 > STACK )
      return -1;
    if ( flags & 0x20 )
      stack[depth++] = (const InvNode *)node->left_1c;
    else if ( flags & 0x40 )
      stack[depth++] = (const InvNode *)node->left_1c, stack[depth++] = (const InvNode *)node->right_20;
    else if ( opcode == 96 || opcode == 97 )
      return -1;
  }
  for ( cell = (const unsigned int *)record[7]; n; cell = (const unsigned int *)cell[0] )
    if ( !cell || cell[1] != words[--n] )
      return 0;
  *head_before = cell;
  return 1;
}
