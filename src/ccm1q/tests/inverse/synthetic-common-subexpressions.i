/* a common subexpression's temporary (the recorded example: `(unsigned long)add | 0xAAA` three times, its value in A4):
   replace_common_subexpression 0047699e's assignment and its reads merged back
   @expect cse_generate 1 */
void f(unsigned short *add, unsigned char sector)
{
    add = (unsigned short *)((unsigned long)add & 0xFFFFF000);
    if ( sector )
    {
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0xAAAA;
        *(unsigned short *)((unsigned long)add | 0x554) = 0x5555;
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0x8080;
        *(unsigned short *)((unsigned long)add | 0xAAA) = 0xAAAA;
    }
}
