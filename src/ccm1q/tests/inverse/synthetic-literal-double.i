/* @expect preimage_print gd gd += 6.2831852
   a double literal added through its address (the recorded example's `DET += 6.2831852`: PEA of the literal, __added): crunch's
   floating literal of the float's class retyped to the operation's double keeps the image's second word
   (0x401921FB 4D12D84A, not 6.283184051513672) */
double gd;
void literal_double(void)
{
    gd += 6.2831852;
}
