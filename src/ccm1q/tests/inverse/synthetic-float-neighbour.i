/* @expect preimage_print gd gd = 0.015259021896696422
   a double constant whose 15- to 17-digit nearest texts convert_decimal_double 00492fd0 reads back one bit lower
   (the 17 digits accumulated on the binary grid above 2^53: a0's measure.c TEMP_SF_OLD 0x3F8F401F401F401F): the
   17-digit neighbour that reads back (lossy_rules.md, the floating literal's text) */
double gd;
void float_store(void)
{
    gd = 0.015259021896696422;
}
