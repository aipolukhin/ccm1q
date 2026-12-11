/* an integer compared with a function's address cast to an integer under a signed branch (the recorded example's
   `Box_Len <= (int) example_symbol`): CMP.L #_init_bufs,D0 / BLE; without the cast make_binary_converted 0040c8a4
   converts the integer to the pointer, BLS (the original compiler trace the reading prints the
   cast (gen_symbol_integer_compare)
   @expect symbol_compare any (int) init_bufs */
extern void init_bufs();
extern int box_len;
extern void hit(int);
void sym_compare(void)
{
    box_len = box_len * 3;
    if (box_len <= (int) init_bufs) hit(1);
}
