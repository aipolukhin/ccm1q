/* A forward function's trees at its entry and exit, for a live test: the truth at the stage the test names by the
   function's address (user 2026-11-04: the forward's own tree as the reference, not a form read from the code).

   PROBE_TREES(address, __asm__("FUN_<address>"), __asm__("FUN_<address>_real"), result type, name, (parameters),
   (arguments), entry node, exit node) defines the wrapper of FUN_<address> (the labels written out at the use: the
   build's bindings rewrite each `__asm__("...")` of the source text to the object's symbol); inverse_test.py renames
   the compiler's own definition to FUN_<address>_real when a test defines the symbol.  Before and after the real call the wrapper reads the node expressions (a parameter; `result_`, the call's
   result, at the exit) as trees of kinds (inv_inst_tree_of_node with the compiler's own types; root -1 outside the
   model) and hands both to the test's tree_probe_seen(address, before, after).  A call the function makes to itself
   inside its own object is not seen (the rename covers the object's references).  Each probe O(the trees' nodes). */
#ifndef TREE_PROBE_H
#define TREE_PROBE_H
#include "inverse.h"

void tree_probe_seen(const char *address, const InvTree *before, const InvTree *after);

/* a compiler node as a tree of kinds (its own types), root -1 when none or outside the model.  O(nodes) */
static void tree_probe_read(const void *node, InvTree *out)
{
  int root = -1, reason = 0, exact = inv_inst_tree_of_node_exact_types;
  out->count = 0, out->root = -1;
  inv_inst_tree_of_node_exact_types = 1;
  if ( node && inv_inst_tree_of_node((InvNode *)node, out, &root, &reason) )
    out->root = root;
  inv_inst_tree_of_node_exact_types = exact;
}

#define PROBE_TREES(address, label, real_label, result_type, name, params, args, entry, exit)                         \
  extern result_type __cdecl name##_real params real_label;                                                             \
  result_type __cdecl name##_probe params label;                                                                        \
  result_type __cdecl name##_probe params                                                                                \
  {                                                                                                                      \
    InvTree before_, after_;                                                                                             \
    result_type result_;                                                                                                 \
    tree_probe_read((const void *)(entry), &before_);                                                                    \
    result_ = name##_real args;                                                                                          \
    tree_probe_read((const void *)(exit), &after_);                                                                      \
    tree_probe_seen(address, &before_, &after_);                                                                         \
    return result_;                                                                                                      \
  }
/* PROBE_BLOCKS(address, label, real label, result type, name, (parameters), (arguments), first block): a function given
   a block list (genblk 004479d4's form: the next block at +0, the actions at +0x10, an action's next at +0, its kind at
   +0x15, its tree at +0x18, emit_trace.c's walk), each expression action's tree (kind 1; another kind's payload is no
   node: root -1) read at the entry and handed to the test's
   tree_probe_action(address, block, action, kind, tree) before the real call.  O(the blocks' trees) */
void tree_probe_action(const char *address, int block, int action, int kind, const InvTree *tree);
#define PROBE_BLOCKS(address, label, real_label, result_type, name, params, args, first)                                 \
  extern result_type __cdecl name##_real params real_label;                                                             \
  result_type __cdecl name##_probe params label;                                                                        \
  result_type __cdecl name##_probe params                                                                                \
  {                                                                                                                      \
    const unsigned char *b_, *a_;                                                                                        \
    int block_ = 0, action_;                                                                                             \
    InvTree tree_;                                                                                                       \
    for ( b_ = (const unsigned char *)(first); b_; b_ = *(const unsigned char *const *)b_, ++block_ )                     \
      for ( a_ = *(const unsigned char *const *)(b_ + 0x10), action_ = 0; a_; a_ = *(const unsigned char *const *)a_, ++action_ ) \
      {                                                                                                                  \
        tree_.count = 0, tree_.root = -1;                                                                                \
        if ( a_[0x15] == 1 )   /* (an expression's tree; another kind's payload no node) */                              \
          tree_probe_read(*(const void *const *)(a_ + 0x18), &tree_);                                                   \
        tree_probe_action(address, block_, action_, a_[0x15], &tree_);                                                   \
      }                                                                                                                  \
    return name##_real args;                                                                                             \
  }
#endif
