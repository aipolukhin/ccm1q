/* a long converted to float, then to double by the division (the recorded example `(float) pHSurvey->UTCLTZ /
   3600000.0`: __sltos, __stod, __divd): the float conversion the source's cast
   @expect read_conversion any dv = (float) *((long *) ((gi / 9 << 2) + Options_Int)) / 3600000.0 */
long Options_Int[20];
unsigned char gi;
double dv;
void a(void)
{
    dv = (float) Options_Int[gi / 9] / 3600000.0;
}
