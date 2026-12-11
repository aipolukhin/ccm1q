/* pointer elements cast to integers (the recorded example): a signed comparison of the casts (construct_86_91 compares
   pointers unsigned, so BGE compares the source's casts: gen_signed_compare_pointer) and an integer sum of a cast
   element under it (construct_72 would scale the constant of a pointer's sum: gen_integer_sum_pointer_cast)
   @expect cast_pointer_read any */
unsigned short *IC[7];
extern void hit(int);
void erase(unsigned short *add, unsigned char i)
{
    if ((long) add >= (long) IC[i + 1])
        hit(1);
    if ((long) add >= (long) IC[i] + 0x1F0000)
        hit(2);
}
