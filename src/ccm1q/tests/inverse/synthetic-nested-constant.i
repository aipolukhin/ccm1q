/* a local's constant assignment inside an expression (the recorded example `*p = checksum = 0x53`): remove_sides leaves it in
   the action, the code reads the local back; the core's two trees merge (remove_sides_nested_constant)
   @expect nested_constant 1 */
extern unsigned char bump(unsigned char);
void nestr(short *p)
{
    unsigned char checksum, i;
    *p = checksum = 0x53;
    for (i = 0; i < 10; ++i)
        checksum = bump(checksum);
    *p = checksum;
}
