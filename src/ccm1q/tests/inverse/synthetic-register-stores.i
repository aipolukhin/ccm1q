/* a pointer variable in an address register masked (the recorded example `add = (T *) ((unsigned long) add & 0xFFFFF000)`):
   make_assignment 0040f033 normalizes it into `add &= -4096`, add read as unsigned long; inst 0044db64 loads A1 into
   D0, ANDs, and stores it back (MOVE.L A1,D0 / AND.L #-0x1000,D0 / MOVE.L D0,A1)
   @expect register_store add add = (unsigned short *) ((unsigned long) add & -4096)|add = (unsigned short *) ((unsigned long) add & 0xFFFFF000u) */
int a(unsigned long Start)
{
    unsigned short *add;
    add = (unsigned short *) Start;
    add = (unsigned short *) ((unsigned long) add & 0xFFFFF000);
    *(unsigned short *) ((unsigned long) add | 0xAAA) = 0xAAAA;
    return *add;
}
