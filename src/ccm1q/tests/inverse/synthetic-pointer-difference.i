/* two pointers' integers subtracted: the cast over each pointer's conversion to an int printed once (parse_operator's
   inverse, print_cast_pointer_integer: convert_for_address's integer of a
   pointer printing its cast itself, `(int) p`)
   @expect preimage_print PD PD = (int) PE - (int) PF */
unsigned short *PE, *PF;
int PD;
void pointer_difference(void) { PD = (int) PE - (int) PF; }
