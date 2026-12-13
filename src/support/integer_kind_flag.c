#include "compiler_abi.h"

extern char integer_kinds[];
int __cdecl integer_kind_flag(char kind);

int __cdecl integer_kind_flag(char kind)
{
    return integer_kinds[(unsigned char)kind & 15];
}
