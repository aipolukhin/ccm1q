/* Inverse of opt_recur (0045a9f1), from its code: nothing without opt_74 or with inline asm;
   the call's callee (a CALL 31's left, an argument call's right) compared with the current
   function's value (make_symbol_value of current_function_symbol in the callee's type,
   ccm_same_expression): another callee 0; no arguments 1; the arguments (a COMMA's left, its
   right the pending effects) a list (50) or an ARG (33), else 0; the function's descriptor
   (ccm_function_descriptor of function_type; none an internal error); its formals by
   next_parameter_record until the end (class 115), a variable one (+8 bit 0x400) or 16: an end
   that is not the end, or varargs (+4 bit 1), 0; the arguments matched to the formals (a list
   per formal but the first, each an ARG), else 0; with formals: per formal its variable
   (make_variable_node), the earlier arguments searched for it (count_expression_occurrences
   until one has it), its read (make_indirection), the effects searched when none had it; the
   formal's target its read, or (searched and found) a temporary of the read's type
   (make_temporary); then from the last formal the targets assigned (a temporary's copy:
   copy_expression_tree) the argument's value converted to the formal
   (convert_argument_to_formal, make_assignment 51, bb_iexp_an); then the temporaries' values
   assigned to the formals' reads; then the pending effects inserted before the jump
   (bb_iexp_an under add_svstk_push/pop), 1.  So the call and the trace give the value
   (inv_opt_recur_member: 1, 0, or -1 for the internal error). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_74_recur __asm__("DAT_004be6b4");
extern char has_inline_asm_recur __asm__("DAT_004be87c");
extern int current_function_symbol_recur __asm__("DAT_004bd6a8");
extern InvType function_type_recur __asm__("DAT_004bd6b0");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_opt_recur_member(const void *flow_block, const void *flow_statement, const void *call_node, int value, const InvDriverCall *calls, int count)
{
  const InvNode *call = call_node;
  unsigned int callee, arguments, effects = 0, list, formal;
  int k = 0, formals;
  if ( !opt_74_recur || has_inline_asm_recur )
    return count == 0 && !value;
  if ( call->opcode_0a == 31 )
    callee = call->left_1c, arguments = 0;
  else
    callee = call->right_20, arguments = call->left_1c;
  if ( !record_is(calls, count, k, INV_DRIVER_SYMBOL_VALUE, (unsigned int)current_function_symbol_recur) || calls[k].c != 0
       || !record_is(calls, count, k + 1, INV_DRIVER_SAME_EXPRESSION, callee) || calls[k + 1].b != calls[k].value )
    return 0;
  if ( !calls[k + 1].value )
    return k + 2 == count && !value;
  k += 2;
  if ( !arguments )
    return k == count && value == 1;
  if ( ((const InvNode *)arguments)->opcode_0a == 49 )
    effects = ((const InvNode *)arguments)->right_20, arguments = ((const InvNode *)arguments)->left_1c;
  if ( ((const InvNode *)arguments)->opcode_0a != 50 && ((const InvNode *)arguments)->opcode_0a != 33 )
    return k == count && !value;
  if ( !record_is(calls, count, k, INV_DRIVER_DESCRIPTOR, (unsigned int)&function_type_recur) )
    return 0;
  if ( !calls[k++].value )
    return -1;   /* (opt_recur - no barg: ccm_template_error) */
  for ( formals = 0;; ++formals )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_PARAMETER || !(formal = calls[k].b) )
      return 0;
    ++k;
    if ( ((const SdsNominalRecordCandidate *)formal)->record_class_14 == 115 || (((const SdsNominalRecordCandidate *)formal)->flags_08 & 0x400) || formals >= 16 )
      break;
  }
  if ( ((const SdsNominalRecordCandidate *)formal)->record_class_14 != 115 || (((const SdsNominalRecordCandidate *)formal)->flags_04 & 1) )
    return k == count && !value;
  {
    unsigned int formal_records[16], argument[16], variable[16], read[16], target[16], copy, converted, assignment;
    int temporary[16], j, q, n = formals, first_parameter = k - formals - 1;
    for ( j = 0; j < n; ++j )
      formal_records[j] = calls[first_parameter + j].b;
    for ( list = arguments, j = n - 1; j >= 1; --j )   /* (the last formal's argument first: a list each but the first's) */
    {
      if ( ((const InvNode *)list)->opcode_0a != 50 || ((const InvNode *)((const InvNode *)list)->left_1c)->opcode_0a != 33 )
        return k == count && !value;
      argument[j] = ((const InvNode *)list)->left_1c, list = ((const InvNode *)list)->right_20;
    }
    if ( n >= 1 )
    {
      if ( ((const InvNode *)list)->opcode_0a != 33 )
        return k == count && !value;
      argument[0] = list;
    }
    for ( j = 0; j < n; ++j )   /* (each formal: its variable, the searches, its read, its target) */
    {
      int found = 0;
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_VARIABLE_NODE, formal_records[j]) )
        return 0;
      variable[j] = calls[k++].value;
      for ( q = 0; q < j && !found; ++q )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_COUNT_OCC, argument[q]) || calls[k].b != variable[j] )
          return 0;
        found = calls[k++].value != 0;
      }
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_INDIRECTION, variable[j]) )
        return 0;
      read[j] = calls[k++].value;
      if ( !found && effects )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_COUNT_OCC, effects) || calls[k].b != variable[j] )
          return 0;
        found = calls[k++].value != 0;
      }
      temporary[j] = found, target[j] = read[j];
      if ( found )
      {
        if ( k >= count || calls[k].kind != INV_DRIVER_MAKE_TEMPORARY || calls[k].c != ((const unsigned int *)read[j])[0] || calls[k].d != ((const unsigned int *)read[j])[1] )
          return 0;
        target[j] = calls[k++].value;
      }
    }
    for ( j = n - 1; j >= 0; --j )   /* (the targets assigned the converted arguments) */
    {
      copy = target[j];
      if ( temporary[j] )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_COPY_TREE, target[j]) )
          return 0;
        copy = calls[k++].value;
      }
      if ( !record_is(calls, count, k, INV_DRIVER_CONVERT_ARGUMENT, copy) || calls[k].b != ((const InvNode *)argument[j])->left_1c )
        return 0;
      converted = calls[k++].value;
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_ASSIGNMENT, 51) || calls[k].b != copy || calls[k].c != converted )
        return 0;
      assignment = calls[k++].value;
      if ( !record_is(calls, count, k, INV_DRIVER_INSERT_EXPRESSION, (unsigned int)flow_block) || calls[k].b != (unsigned int)flow_statement || calls[k].c != assignment )
        return 0;
      ++k;
    }
    for ( j = n - 1; j >= 0; --j )   /* (the temporaries' values assigned to the reads) */
      if ( temporary[j] )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_CONVERT_ARGUMENT, read[j]) || calls[k].b != target[j] )
          return 0;
        converted = calls[k++].value;
        if ( !record_is(calls, count, k, INV_DRIVER_MAKE_ASSIGNMENT, 51) || calls[k].b != read[j] || calls[k].c != converted )
          return 0;
        assignment = calls[k++].value;
        if ( !record_is(calls, count, k, INV_DRIVER_INSERT_EXPRESSION, (unsigned int)flow_block) || calls[k].b != (unsigned int)flow_statement
             || calls[k].c != assignment )
          return 0;
        ++k;
      }
  }
  if ( effects )
  {
    while ( ((const InvNode *)effects)->opcode_0a == 49 )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_INSERT_EXPRESSION, (unsigned int)flow_block) || calls[k].b != (unsigned int)flow_statement
           || calls[k].c != ((const InvNode *)effects)->left_1c )
        return 0;
      ++k, effects = ((const InvNode *)effects)->right_20;
    }
    if ( !record_is(calls, count, k, INV_DRIVER_INSERT_EXPRESSION, (unsigned int)flow_block) || calls[k].b != (unsigned int)flow_statement || calls[k].c != effects )
      return 0;
    ++k;
  }
  return k == count && value == 1;
}
