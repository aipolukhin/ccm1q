#ifndef CCM1Q_DOMINATOR_LINKS_H
#define CCM1Q_DOMINATOR_LINKS_H

_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, first_dominator_child) == 0x50 &&
               __builtin_offsetof(SdsSourceFlowBlock, next_dominator_sibling) == 0x54,
               "dominator links in a source flow block");

extern SdsSourceFlowBlock *dominator_root_head;
extern SdsSourceFlowBlock *dominator_root_tail;

SdsSourceFlowBlock *order_dominator_tree(SdsSourceFlowBlock *first_block);

void attach_dom_block(SdsSourceFlowBlock *parent, SdsSourceFlowBlock *successor);
void build_dom_branch(SdsSourceFlowBlock *root);

#endif
