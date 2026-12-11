/* a mask on a device register as the register's bits (tools/fw/include/mc68332.h, the MC68332 manual's names,
   `#define SCSR_RDRF (0x40)`): one bit, several OR'ed (the parser folds `(0x100) | (0x80)` into the code's one constant),
   a byte register's (SCSR_L: its word's bits 7-0) (parse_operator's inverse, print_device_bits)
   @expect device_lvalues SCSR=short@0xfffffc0c,SCSR_L=signed char@0xfffffc0d,SCSR_TDRE=bit@0x100,SCSR_TC=bit@0x80,SCSR_RDRF=bit@0x40
   @expect preimage_print status status = SCSR & SCSR_RDRF|status = SCSR & (SCSR_TDRE | SCSR_TC)|status = SCSR_L & SCSR_RDRF */
extern short status;
void dev(void)
{
    status = *(short *) 0xFFFFFC0C & 0x40;
    status = *(short *) 0xFFFFFC0C & 0x180;
    status = *(signed char *) 0xFFFFFC0D & 0x40;
}
