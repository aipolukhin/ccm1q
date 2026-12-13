#ifndef CCM1Q_DOMINATOR_LINKS_H
#define CCM1Q_DOMINATOR_LINKS_H

_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, first_dominator_child) == 0x50 &&
               __builtin_offsetof(SdsSourceFlowBlock, next_dominator_sibling) == 0x54,
               "dominator links in a source flow block");

#endif
