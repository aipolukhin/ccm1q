/* the reuse list's register claimed by find_reused_register (the recorded example's switch selector): A0
   holds *cursor from the statement before, the sum's load takes A1 (find_reused_register_claimed)
   @expect reused_generated 1 */
unsigned char *map;
int *cursor;
int gi;
int reused_busy(void)
{
    gi = *cursor / 9;
    switch ((map + *cursor)[6])
    {
    case 0x15:
        return 2;
    case 0x16:
        return 3;
    }
    return 0;
}
