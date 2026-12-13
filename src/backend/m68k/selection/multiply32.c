/* Write the two words of the unsigned 32-bit product. */
#include "compiler_abi.h"

unsigned int __cdecl multiply32(unsigned int *product_high, unsigned int *product_low,
                                const unsigned int *factor, const unsigned int *other_factor);

unsigned int __cdecl multiply32(unsigned int *product_high, unsigned int *product_low,
                                const unsigned int *factor, const unsigned int *other_factor)
{
    unsigned long long product = (unsigned long long)*factor * *other_factor;
    *product_high = (unsigned int)(product >> 32);
    *product_low = (unsigned int)product;
    return (unsigned int)product;
}
