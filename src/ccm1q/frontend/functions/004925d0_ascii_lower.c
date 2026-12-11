/* 004925d0. Fold uppercase ASCII while preserving the original integer otherwise. */
#include "ccm1q_raw.h"

int __cdecl ascii_lower(int character) __asm__("FUN_004925d0");

int __cdecl ascii_lower(int character)
{
    if (character >= 'A' && character <= 'Z')
        return character + ('a' - 'A');
    return character;
}
