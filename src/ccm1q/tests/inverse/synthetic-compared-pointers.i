/* pointers compared through a signed cast (the recorded example `(long) add >= (long) IC[i + 1]`: CMP.L / BGE); construct_86_91
   0040dc5e's own conversion of a compared pointer is to the unsigned integer (BHS); the condition printed is the branch's,
   the if's negated, as the inverted relation (print_not_relation; traced: the original compiler trace
   @expect compared_pointer gp (signed int) gp < (signed int) gq|(signed long) gp < (signed long) gq|(long) gp < (long) gq|(int) gp < (int) gq */
unsigned short *gp, *gq;
int hit;
void f(void)
{
    if ( (long)gp >= (long)gq )
        hit = 1;
}
