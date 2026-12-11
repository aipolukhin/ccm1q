/* a byte register's AND mask (the constant of the register's width, 0x7F): the complement of its named bit,
   `SPSR &= ~SPSR_SPIF` -- the int literal ~0x80 converted to the register's type folds to the same constant
   (parse_operator's inverse, print_device_bits_narrow; a0's 23 functions with SPSR's clear compile to the same code)
   @expect device_lvalues SPSR=signed char@0xfffffc1f,SPSR_SPIF=bit@0x80
   @expect preimage_print SPSR SPSR &= ~SPSR_SPIF */
void clear_spif(void)
{
    *(signed char *) 0xFFFFFC1F &= 0x7F;
}
