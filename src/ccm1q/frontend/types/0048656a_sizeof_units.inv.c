/* Inverse of sizeof_units (0048656a), from its code: a function (kind 2) 0; an array (3)
   its mode word; another derived kind the pointer size (ptrf_option for a pointer to a
   function, else the object unit; kind bit 0x10 calls 0045bce1 / 0045bc99, trap stubs of
   the Linux build: outside it); no derivations the base kind's width, for a negative one
   the bit field's mode word >> 8 (kind 0xB) or the complete descriptor's size.  So a size
   gives the ways (a size feature reader checks a header). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short ptrf_option_size __asm__("DAT_004bdb7a");
extern short object_unit_size __asm__("DAT_004bdb78");
extern short type_widths_size[16] __asm__("DAT_004bdb80");

void inv_sizeof_units(int size, InvSizeofUnits *ways)
{
  int b;
  memset(ways, 0, sizeof(*ways));
  ways->size = size;
  ways->function = size == 0;
  ways->array = 1;                                  /* (its mode word the size) */
  ways->pointer_to_function = size == ptrf_option_size;
  ways->pointer = size == object_unit_size;
  for ( b = 0; b < 16; ++b )
    if ( type_widths_size[b] >= 0 && type_widths_size[b] == size )
      ways->base_kinds |= 1u << b;
  ways->bit_field = type_widths_size[11] < 0;      /* (its mode word >> 8 the size) */
  ways->described = 1;                              /* (the descriptor's size) */
}
