/* a byte variable compared with a read through a constant address, CMP.B 0x206A92,D7: crunch's narrowed_comparison
   compares one class, so the read is the variable's unsigned char (gen_compare_read_class; a signed read promotes both,
   EXT.W / CMP.W; the recorded example on A1's own SDS debug records; traced: the original compiler trace
   @expect register_home m
   @expect compare_read m == *((unsigned char *) 0x206A92)|m == ((unsigned char *) 0x206A92)[0] */
extern void again(void);
void u(void)
{
  unsigned char m;
  m = *((volatile unsigned char *) 0x206a92u);
  while (m == *((volatile unsigned char *) 0x206a92u))
    again();
}
