/* Inverse of enum_kind_code (00486d8f), from its code: the integer class of the
   descriptor's size (struct_descriptor in the opt_50 dialect, else
   complete_struct_descriptor), 4 when it has none.  So a code gives the sizes: its
   class's (inv_integer_class_of_size), and for 4 also every size of no class. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

void inv_enum_kind_code(int code, InvValueSet *sizes)
{
  InvValueSet none, own;
  int k, q;
  inv_integer_class_of_size(code, &own);
  if ( code != 4 )
  {
    *sizes = own;
    if ( code == 0 )
      sizes->except = 0, sizes->count = 0;   /* (0 is never the code) */
    return;
  }
  /* 4: the int width, and every size not of a class: all but the other classes' widths */
  inv_integer_class_of_size(0, &none);
  sizes->except = 1, sizes->count = 0;
  for ( k = 0; k < none.count; ++k )
  {
    int width = none.value[k], mine = 0;
    for ( q = 0; q < own.count; ++q )
      mine |= own.value[q] == width;
    if ( !mine )
      sizes->value[sizes->count++] = width;
  }
  qsort(sizes->value, (unsigned int)sizes->count, sizeof(int), compare_ints);
}
