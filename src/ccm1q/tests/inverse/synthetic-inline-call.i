/* an unsplit call (48) under a floating operation (crunch_inline_call): find_argument_sequence 0045a44b stops at the
   floating operation, crunch 00421eaf (998-1022) pushes the argument inside the action and calls: `abs(I[0]) + ...`
   (the recorded example), `y = cos(x * c)`'s double through the stack's copy and A1 the result's address
   (the recorded example; the original compiler trace
   @expect preimage_print GPS_Longitude abs(
   @expect preimage_print y cos( */
extern double locations_num_param[8];
extern int locations_Int_num_param[6];
extern double GPS_Longitude, SEC_TO_RAD, x, y;
extern int abs(int);
extern double cos(double);
void inline_call(void)
{
    GPS_Longitude = abs(locations_Int_num_param[0]) + locations_Int_num_param[1] / 60.0 + locations_num_param[2] / 3600.0;
    y = cos(x * SEC_TO_RAD);
}
