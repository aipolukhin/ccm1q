/* parse_postfix_expression 0043e553: exact declared pointees, qualifiers kept.
   @expect front_statement fp fp = &f
   @expect front_statement cp cp = &c
   @expect front_statement ip ip = &n
   @expect front_statement changed changed = ((float *) &different)
   @expect front_statement unqualified unqualified = ((int *) &qualified)
 */
float *fp, *changed;
char *cp;
int *ip, *unqualified;
void f(void)
{
    float f;
    char c;
    int n, different;
    volatile int qualified;
    fp = (float *)&f;
    cp = (char *)&c;
    ip = (int *)&n;
    changed = (float *)&different;
    unqualified = (int *)&qualified;
}
