/* a call inside a floating operation (split_calls_nested_float_call): find_argument_sequence 0045a44b stops at the
   floating ADD, abs's argument pushed by crunch inside the statement's one action after the __divd's whose results the
   sums read after the call (the recorded example, the original compiler trace
   @expect nested_pushes 2 */
extern double locations_num_param[8];
extern int locations_Int_num_param[6];
extern double GPS_Longitude, GPS_Latitude;
extern int abs(int);
void nested_float_call(void)
{
    GPS_Longitude = abs(locations_Int_num_param[0]) + locations_Int_num_param[1] / 60.0 + locations_num_param[2] / 3600.0;
    GPS_Latitude = abs(locations_Int_num_param[3]) + locations_Int_num_param[4] / 60.0 + locations_num_param[5] / 3600.0;
}
