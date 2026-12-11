#ifndef CCM1Q_DOMINATOR_LINKS_H
#define CCM1Q_DOMINATOR_LINKS_H

/* 0043a70f links children at +0x50 and siblings at +0x54. 004536a4
 * traverses these links and 0046a850 can splice a loop preheader into them. */
_Static_assert(__builtin_offsetof(SdsSourceFlowBlockCandidate, unknown_50) == 0x50,
               "dominator links in a source flow block");

/* O(1) time and space. */
static inline unsigned int *dominator_first_child_slot(SdsSourceFlowBlockCandidate *block)
{
    return (unsigned int *)block->unknown_50;
}

/* O(1) time and space. Roots also use this link to form a list. */
static inline unsigned int *dominator_next_sibling_slot(SdsSourceFlowBlockCandidate *block)
{
    return (unsigned int *)&block->unknown_50[4];
}

#endif
