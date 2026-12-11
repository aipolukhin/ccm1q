/* @expect front_only yes
   @expect front_statement byte_value byte_value = 14
   @expect front_statement word_value word_value = 33268
   0040bcb5/00489c3c: explicit and assignment conversions fold to the same
   typed constant; print_unsigned_store uses the destination's range.
   Known C: cast_store_fields_literals.c, trace-v1.txt byte/word pairs. */
unsigned char byte_value;
unsigned short word_value;
void literals(void)
{
    byte_value=(unsigned char)0xfffffc0eu;
    word_value=(unsigned short)0x81f4u;
}
