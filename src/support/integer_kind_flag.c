#include "compiler_abi.h"

extern char integer_kinds[];
int integer_kind_flag(char kind)
{
    return integer_kinds[(unsigned char)kind & 15];
}
