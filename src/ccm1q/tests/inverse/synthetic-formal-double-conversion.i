/* Exact double formal supplies conversion; variadic and float precision stay.
   @expect front_only yes
   @expect front_statement normal normal = real(count)
   @expect front_statement rounded rounded = real((float) count)
   @expect front_statement variadic_result variadic_result = variadic(1, (double) count)
 */
extern double real(double);
extern int variadic(int, ...);
extern int count;
double normal, rounded;
int variadic_result;
void f(void)
{
    normal=real((double)count);
    rounded=real((double)(float)count);
    variadic_result=variadic(1,(double)count);
}
