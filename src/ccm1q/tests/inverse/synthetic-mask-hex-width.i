/* an OR's mask of a narrow type with its high bit set (a byte of SPCR1, the QSPI's enable SPE): its hex at the type's
   width, `*((signed char *) &SPCR1) |= 0x80` -- the int literal converted to the operand's type folds to the same
   constant -128 (the front end's tree (71:2 (19:2 (CONST:10000 -998)) (CONST:2 -128)) either way; parse_operator's
   inverse, print_mask_hex_width).  The expectation is the text after the operator: `|` splits alternatives.
   The platform printer may name the same positive mask; disabling width
   preservation still prints -128 and must fail this check.
   @expect device_lvalues SPCR1=short@0xfffffc1a
   @expect preimage_print SPCR1 = (SPCR1_SPE >> 8) */
void qspi_on(void)
{
    *(signed char *) 0xFFFFFC1A |= 0x80;
}
