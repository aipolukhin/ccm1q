/* Inverse of class_size_bytes (004863f0), from its switch: 1 for the classes 2, 3; 2 for
   4, 5, 10, 20; 4 for 6, 7, 8, 11, 21; 8 for 9; 0 for every other class (the class is
   unsigned: the values above 0x7fffffff are the negative ints here); no class for other
   sizes. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_class_size_bytes(int size, InvValueSet *classes)
{
  static const int one[] = {2, 3}, two[] = {4, 5, 10, 20}, four[] = {6, 7, 8, 11, 21}, eight[] = {9};
  static const int sized[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 20, 21};
  const int *listed = 0;
  int count = 0;
  classes->except = 0;
  switch ( size )
  {
    case 1: listed = one, count = 2; break;
    case 2: listed = two, count = 4; break;
    case 4: listed = four, count = 5; break;
    case 8: listed = eight, count = 1; break;
    case 0: listed = sized, count = 12, classes->except = 1; break;
  }
  classes->count = count;
  if ( count )
    memcpy(classes->value, listed, sizeof(int) * (unsigned int)count);
}
