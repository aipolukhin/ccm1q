#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern int __cdecl lib_strcmp(const char *left, const char *right);
int __cdecl compare_token_text_chains(const SdsTokenTextFragment *left, const SdsTokenTextFragment *right);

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
