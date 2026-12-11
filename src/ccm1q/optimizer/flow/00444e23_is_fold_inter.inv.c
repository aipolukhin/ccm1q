/* Inverse of is_fold_inter (00444e23), from its code: (opt_5b a note) an assignment (51)
   to an indirection of a flagged variable (is_flagged_variable_indirection) not of the
   memory result kind (assigns_memory_result); its symbol's +0x20 bit not in the block's
   bitmap (+0x78; none: 0); a block ending 3 or 4 whose condition (+0x30) holds the left once
   (find_single_occurrence: *out); then none of the statement's uses conflicting with the
   block tail's (+0x14's +0x0c's uses: chkalias classes, the same owner) and no expression
   action between (actions_between_have_kind2).  So the value and *out are read by the same
   tests (inv_is_fold_inter_holds; the occurrence counted by a walk, the counter globals left
   alone). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_inter[98] __asm__("DAT_004bd5a0");
extern int __cdecl chkalias_inter(int first, int second) __asm__("FUN_00483ea9");

static int occurrences(const InvNode *node, const InvNode *target, const InvNode **first, int depth)
{
  int op, f, n;
  if ( !node || depth > 4096 )
    return 0;
  n = inv_ccm_same_expression_holds(node, 1, target) == 1;
  if ( n && !*first )
    *first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_inter[op];
  if ( f & 0x10 )
    return n;
  n += occurrences((const InvNode *)node->left_1c, target, first, depth + 1);
  if ( !(f & 0x20) )
    n += occurrences((const InvNode *)node->right_20, target, first, depth + 1);
  if ( op == 96 || op == 97 )
    n += occurrences((const InvNode *)node->third_24, target, first, depth + 1);
  return n;
}

int inv_is_fold_inter_holds(const unsigned char *block, const unsigned char *statement, const InvNode *node, int value, const void *out)
{
  const InvNode *left = (const InvNode *)node->left_1c, *single = 0;
  const unsigned char *symbol, *tail_statement;
  const unsigned int *i, *j;
  if ( (signed char)node->opcode_0a != 51 || inv_is_flagged_variable_indirection_holds(left, 1) != 1 || inv_assigns_memory_result_holds(node, 1) == 1 )
    return value == 0;
  symbol = *(const unsigned char *const *)((const unsigned char *)left->left_1c + 12);
  if ( !*(const unsigned int *)(block + 120) || inv_bv_test_holds(*(const unsigned int *const *)(block + 120), *(const unsigned int *)(symbol + 32), 1) == 1 )
    return value == 0;
  if ( block[36] != 3 && block[36] != 4 )
    return value == 0;
  if ( occurrences(*(const InvNode *const *)(block + 48), left, &single, 0) != 1 )
    single = 0;
  if ( out != (const void *)single )
    return 0;
  if ( !single )
    return value == 0;
  tail_statement = *(const unsigned char *const *)(*(const unsigned char *const *)(block + 20) + 12);
  for ( i = *(const unsigned int *const *)(statement + 28); i; i = (const unsigned int *)i[0] )
  {
    if ( i[3] && ((const unsigned char *)i)[38] )
    {
      for ( j = *(const unsigned int *const *)(tail_statement + 28); j; j = (const unsigned int *)j[0] )
        if ( j[3] && chkalias_inter((int)j[3], (int)i[3]) )
          return value == 0;
    }
    else if ( !i[3] && ((const unsigned char *)i)[33] && (const unsigned char *)i[4] != symbol )
      for ( j = *(const unsigned int *const *)(tail_statement + 28); j; j = (const unsigned int *)j[0] )
        if ( !j[3] && j[4] == i[4] )
          return value == 0;
  }
  return (value != 0) == (inv_actions_between_have_kind2_holds(statement, tail_statement, 0) == 1);
}
