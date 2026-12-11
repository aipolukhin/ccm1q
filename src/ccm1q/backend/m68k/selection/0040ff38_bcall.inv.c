/* Inverse of bcall (0040ff38, a function call), from its code:

     bcall(arguments, callee): the callee's function descriptor (ccm_function_descriptor);
     a prototype (flags bit 0): the formal parameters walked with 004870a2 (class 115 ends
     them); the argument list through 0040c4c5; the node 0040b773(48 ARGUMENT_SEQUENCE,
     arguments', callee, argument bytes, base_step(callee's type)), or without arguments
     0040b773(31 CALL, callee, 0, 0, ...).

   0040c4c5, on the parser's argument list (COMMA_VALUE 50 nodes, left-nested): a 50
   node's children converted left first and stored swapped, the node retyped to its new
   left; an argument: with a formal parameter, the assignment conversion to its type
   (0040bcb5: backend_convert_expression_type after decay_operand); then the argument
   promotion (00487e73: arithmetic_conversion_code, float to double) when it has one
   (0040bcb5 converts an argument to an arithmetic formal's promotion, not the formal);
   make_unary_node(PUSH 33, argument, its type).

   inv_bcall returns the callee and, per argument in source order, the arguments 0040c4c5
   maps to its PUSH (the promotion's sources whose promotion is the PUSH's kind, through
   the formal's conversion, inv_backend_convert_expression_type_any, and inv_decay_operand): the arguments are
   independent given the formals, so they are listed per position, not as a product. */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct Record Record;
struct Record              /* a nominal record (the formal parameter list) */
{
  Record *next;
  unsigned char flags_04, unknown_05, flags_06, unknown_07;
  unsigned int flags_08;
  unsigned char unknown_0c[8];
  signed char record_class_14;
  unsigned char unknown_15[3];
  InvType type_18;
};
extern Record *__cdecl ccm_function_descriptor(const InvType *type) __asm__("FUN_004857aa");
extern Record **__cdecl next_parameter_record(Record **start, Record **cursor) __asm__("FUN_004870a2");
extern int __cdecl argument_promotion_code(const InvType *type) __asm__("FUN_00487e73");
extern void __cdecl ccm_header_base_step(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern int __cdecl type_base_code(const InvType *type) __asm__("FUN_0048593d");
extern int __cdecl types_assignable(const InvType *first, const InvType *second, int mode) __asm__("FUN_004871ea");
extern int __cdecl derivation_kind_at(const InvType *type, int depth) __asm__("FUN_0048572d");

/* A direct callee's declared function type, rather than a retyped result node.
   O(1) time and memory; no fabricated type descriptor is dereferenced. */
static const InvType *declared_function_type(const InvNode *callee)
{
  const InvNode *symbol;
  const InvType *type;
  if ( inv_rules_off("bcall_declared_type") || !callee || callee->opcode_0a != OP_INDIRECT || !(symbol = (const InvNode *)callee->left_1c)
       || symbol->opcode_0a != OP_SYMBOL || symbol->right_20 || symbol->left_1c < 0x1000 )
    return 0;
  type = (const InvType *)(symbol->left_1c + 24);
  return type->derivation_count && type->derivation_index >= 0 && type->derivation_table && derivation_kind_at(type, 0) == 2 ? type : 0;
}

/* bcall's 00486a80 base step gives the nominal result type. O(1) time/memory. */
int inv_bcall_result_kind(const InvNode *callee)
{
  const InvType *type = declared_function_type(callee);
  InvType result;
  if ( !type )
    return -1;
  ccm_header_base_step(type, &result);
  return inv_inst_type_kind(&result);
}

/* bcall 0040ff38's own prototype walk, for the existing C printer. Only the
   callee's nominal descriptor supplies formals; class 115 ends fixed arguments.
   O(parameter records) time, O(1) additional memory; `out` holds at most max. */
int inv_bcall_formal_types(const InvNode *callee, const InvType **out, int max)
{
  const InvType *type = declared_function_type(callee);
  Record *cursor;
  int n = 0;
  if ( !type || !(cursor = ccm_function_descriptor(type)) || !(cursor->flags_04 & 1) )
    return 0;
  while ( n < max )
  {
    next_parameter_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 == 115 )
      break;
    out[n++] = &cursor->type_18;
  }
  return n;
}

static int of_kind(int kind, const void *context)
{
  return kind == *(const int *)context;
}

static int promotes_to(int kind, const void *context)
{
  InvType t = *inv_inst_kind_type(kind);
  return argument_promotion_code(&t) == *(const int *)context;
}

/* the arguments 0040c4c5 maps to the PUSH t, for the formal f (0: none) */
static int argument_sources(const InvTree *t, const Record *f, InvTree *out, int max)
{
  static InvTree *promoted, *assigned;
  if ( !promoted )
    promoted = inv_chain_trees(256), assigned = inv_chain_trees(256);
  const InvTreeNode *n = &t->node[t->root];
  int np = 0, na, i, j, count = 0, code;
  InvTree x;
  if ( n->opcode != OP_PUSH || n->left < 0 || t->node[n->left].kind != n->kind )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &x);
  if ( f )
  {
    InvType ft = f->type_18;
    int fcode = argument_promotion_code(&ft);
    if ( fcode )
    {
      /* an arithmetic formal: 0040bcb5 converts an argument (a nonzero ordinal) to the
         formal's promotion, which the argument promotion keeps */
      if ( n->kind != fcode )
        return 0;
      np = inv_backend_convert_expression_type_any(&x, x.root, fcode, promoted, 256);
      for ( i = 0; i < np && count < max; ++i )
        count += inv_decay_operand(&promoted[i], out + count, max - count);
      return count;
    }
  }
  code = argument_promotion_code(inv_inst_kind_type(n->kind));
  /* the promotion: none when the argument's promotion code is 0 (x as it is), else
     convert(argument, its promotion code) */
  if ( !code )
    promoted[np++] = x;
  else
  {
    int m = inv_backend_convert_expression_type_any(&x, x.root, n->kind, promoted, 256);
    for ( i = 0; i < m; ++i )
      if ( inv_backend_convert_expression_type_restrict_root(&promoted[i], promotes_to, &code) )
        promoted[np++] = promoted[i];
  }
  for ( i = 0; i < np && count < max; ++i )
  {
    if ( f )
    {
      /* the formal's conversion gave the formal's kind; a struct formal keeps a
         compatible struct as it is (0040bcb5, 004871ea) */
      int formal = inv_inst_type_kind(&f->type_18);
      if ( type_base_code(&f->type_18) == 10 )
      {
        InvType ft = f->type_18;
        if ( types_assignable(&ft, inv_inst_kind_type(promoted[i].node[promoted[i].root].kind), 0) )
          count += inv_decay_operand(&promoted[i], out + count, max - count);
        continue;
      }
      if ( !inv_backend_convert_expression_type_restrict_root(&promoted[i], of_kind, &formal) )
        continue;
      na = inv_backend_convert_expression_type_any(&promoted[i], promoted[i].root, formal, assigned, 256);
      for ( j = 0; j < na && count < max; ++j )
        count += inv_decay_operand(&assigned[j], out + count, max - count);
    }
    else
      count += inv_decay_operand(&promoted[i], out + count, max - count);
  }
  return count;
}

/* the PUSH nodes of a converted list in source order (0040c4c5 stored each 50 node's
   children swapped): the right subtree first */
static int pushes(const InvTree *t, int i, int *out, int n, int max)
{
  const InvTreeNode *x = &t->node[i];
  if ( x->opcode == 50 && x->left >= 0 && x->right >= 0 )
  {
    n = pushes(t, x->right, out, n, max);
    return pushes(t, x->left, out, n, max);
  }
  if ( n < max )
    out[n++] = i;
  return n;
}

int inv_bcall(const InvTree *t, InvTree *callee, InvCallArguments *arguments)
{
  const InvTreeNode *n = &t->node[t->root];
  int callee_index, list = -1, leaves[INV_CALL_ARGUMENTS], nl, k;
  Record *cursor = 0, *descriptor;
  InvType function;
  arguments->count = 0;
  if ( n->opcode == OP_CALL && n->left >= 0 && n->right < 0 )
    callee_index = n->left;
  else if ( n->opcode == OP_ARGUMENT_SEQUENCE && n->left >= 0 && n->right >= 0 )
    callee_index = n->right, list = n->left;
  else
    return 0;
  inv_make_binary_folded_subtree(t, callee_index, callee);
  function = *inv_inst_kind_type(t->node[callee_index].kind);
  descriptor = ccm_function_descriptor(&function);
  if ( !descriptor )
    return 0;
  if ( descriptor->flags_04 & 1 )
    cursor = descriptor;   /* a prototype: its formals */
  {
    InvType result;
    ccm_header_base_step(&function, &result);
    if ( inv_inst_type_kind(&result) != n->kind )
      return 0;            /* the call's type: base_step of the callee's */
  }
  if ( list < 0 )
    return 1;
  nl = pushes(t, list, leaves, 0, INV_CALL_ARGUMENTS);
  for ( k = 0; k < nl; ++k )
  {
    Record *formal = 0;
    InvTree push;
    if ( cursor )
    {
      next_parameter_record(&cursor, &cursor);
      if ( cursor && cursor->record_class_14 != 115 )
        formal = cursor;
      else
        cursor = 0;        /* past the formals (variadic): promotion only */
    }
    inv_make_binary_folded_subtree(t, leaves[k], &push);
    arguments->candidates[k] = argument_sources(&push, formal, arguments->argument[k], INV_CALL_CANDIDATES);
  }
  arguments->count = nl;
  return 1;
}

/* The trace inverse of bcall, from its code: the callee's type copied on the stack, its
   function descriptor (ccm_function_descriptor; none an internal error); prototyped when the
   descriptor's flag 1 (the word before ccm_set_descriptor_count changes it), the cursor the
   descriptor then; without a prototype, unless the diagnostic function symbol is flagged (+10
   bit 1), the "without prototype" warning when enabled (warning_enabled of opt_19:
   report_format2_0x1b with the callee's name, and the symbol's +8 bit 0x10000 set).  The
   arguments converted from ordinal 1 and no bytes (convert_call_argument: its outer record; the
   diagnostic symbol given back after); a prototype's cursor left reports "too few arguments"
   unless the next formal is the end (next_parameter_record, class 115; diagnostic_context_text
   -1, report_format_0x12); the descriptor's count set to the bytes pushed
   (ccm_set_descriptor_count, mode 1); the call counted (function_call_count); a CALL (48) of
   the arguments and the callee, or (31) of the callee alone (make_typed_node, the bytes, the
   result type on the stack).  So the arguments, the callee and the trace give the value and
   the warning's mark (inv_bcall_member: 1, 0, or -1 for the internal error and the C++
   dialect). */
extern char opt_50_dialect_call __asm__("DAT_004be690");
extern char opt_19_call __asm__("DAT_004be659");
extern int diagnostic_function_symbol_call __asm__("DAT_004be874");
extern unsigned char str_empty_name_004a1e18_call[] __asm__("DAT_004a1e18");
extern unsigned char str_empty_name_004a1e34_call[] __asm__("DAT_004a1e34");
extern unsigned char str_without_prototype_call[] __asm__("DAT_004a1c00");
extern char str_call_call[] __asm__("DAT_004a1e2c");
extern char str_too_few_arguments_call[] __asm__("s_%stoo_few_arguments_004a1c90");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_bcall_member(const void *argument_tree, const void *callee_node, const void *value, const InvDriverCall *calls, int count, int *warned)
{
  unsigned int descriptor, name, cursor_pointer = 0, bytes, tree = (unsigned int)argument_tree;
  int k = 0, prototype, set_at;
  InvValueSet forced;
  *warned = 0;
  if ( opt_50_dialect_call )
    return -1;
  if ( k >= count || calls[k].kind != INV_DRIVER_DESCRIPTOR )
    return 0;
  if ( !(descriptor = calls[k++].value) )
    return -1;   /* (bcall - no barg: ccm_template_error) */
  name = diagnostic_function_symbol_call ? (unsigned int)diagnostic_function_symbol_call + 48 : (unsigned int)str_empty_name_004a1e18_call;
  for ( set_at = k; set_at < count && !(calls[set_at].kind == INV_DRIVER_SET_COUNT && calls[set_at].a == descriptor); ++set_at )
    ;
  if ( set_at == count )
    return 0;
  prototype = (int)(calls[set_at].c & 1);   /* (the descriptor's word before its count was set) */
  if ( !prototype && (!diagnostic_function_symbol_call || !(*(const unsigned char *)(diagnostic_function_symbol_call + 10) & 1)) )
  {
    inv_warning_enabled(str_without_prototype_call, 1, &forced);
    if ( inv_ccm_is_address_register_id_value_set_has(&forced, opt_19_call) )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_FORMAT1B, (unsigned int)str_without_prototype_call) || calls[k].b != name
           || calls[k].c != (unsigned int)str_call_call )
        return 0;
      ++k, *warned = diagnostic_function_symbol_call != 0;
    }
  }
  if ( tree )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_CALL_ARGUMENT, tree) )
      return 0;
    cursor_pointer = calls[k].c, tree = calls[k++].value;
  }
  if ( prototype && k < count && calls[k].kind == INV_DRIVER_NEXT_PARAMETER )   /* (the cursor left: the next formal) */
  {
    if ( (cursor_pointer && calls[k].a != cursor_pointer) || calls[k].value != calls[k].a || !calls[k].b )
      return 0;
    if ( ((const SdsNominalRecordCandidate *)calls[k++].b)->record_class_14 != 115 )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_DIAG_CONTEXT, 0xffffffffu)
           || !record_is(calls, count, k + 1, INV_DRIVER_FORMAT12, (unsigned int)str_too_few_arguments_call) || calls[k + 1].b != calls[k].value )
        return 0;
      k += 2;
    }
  }
  if ( k != set_at )
    return 0;
  bytes = calls[k++].b;
  if ( !argument_tree && bytes )
    return 0;   /* (no arguments: no bytes) */
  if ( tree )
    return record_is(calls, count, k, INV_DRIVER_TYPED_NODE, 48) && calls[k].b == tree && calls[k].c == (unsigned int)callee_node && calls[k].d == bytes
           && k + 1 == count && calls[k].value == (unsigned int)value;
  return record_is(calls, count, k, INV_DRIVER_TYPED_NODE, 31) && calls[k].b == (unsigned int)callee_node && calls[k].c == 0 && calls[k].d == bytes
         && k + 1 == count && calls[k].value == (unsigned int)value;
}
