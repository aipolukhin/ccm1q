/* Fold uppercase ASCII and leave other values unchanged. */
#include "compiler_abi.h"

int ascii_lower(int character)
{
    if (character >= 'A' && character <= 'Z')
        return character + ('a' - 'A');
    return character;
}
