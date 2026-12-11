/* 00481e5d compares the text in each successive scanner continuation. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern int __cdecl lib_strcmp(const char *left, const char *right) __asm__("_strcmp");
int __cdecl compare_token_text_chains(const SdsTokenTextFragment *left, const SdsTokenTextFragment *right) __asm__("FUN_00481e5d");

int __cdecl compare_token_text_chains(const SdsTokenTextFragment *left, const SdsTokenTextFragment *right)
{
    while (left && right) {
        int comparison = lib_strcmp(left->text, right->text);
        if (comparison)
            return comparison;
        left = left->next;
        right = right->next;
    }
    return (left != NULL) - (right != NULL);
}
