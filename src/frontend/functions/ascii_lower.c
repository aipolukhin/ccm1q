/* Fold uppercase ASCII while preserving the original integer otherwise. */
#include "compiler_abi.h"

int ascii_lower(int character)
{
    if (character >= 'A' && character <= 'Z')
        return character + ('a' - 'A');
    return character;
}
