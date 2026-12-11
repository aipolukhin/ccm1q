/* 0047ad04 first_minimum_of_five (READ: the index (1..5) of the first of five values not above all later ones) */
#include "ccm1q_raw.h"
int __cdecl first_minimum_of_five(int value_1, int value_2, int value_3, int value_4, int value_5) __asm__("FUN_0047ad04");

int __cdecl first_minimum_of_five(int value_1, int value_2, int value_3, int value_4, int value_5)
{
  if ( value_2 >= value_1 && value_3 >= value_1 && value_4 >= value_1 && value_5 >= value_1 )
    return 1;
  if ( value_3 >= value_2 && value_4 >= value_2 && value_5 >= value_2 )
    return 2;
  if ( value_4 >= value_3 && value_5 >= value_3 )
    return 3;
  if ( value_5 < value_4 )
    return 5;
  return 4;
}
