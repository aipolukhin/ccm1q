/* registers a device header declares as lvalues (tools/fw/include/mc68332.h: `#define SCSR (*(short *)0xfffffc0cu)`):
   the preimages' reads by the name, `status = SCSR & 0x40`, another type's through the name's address,
   `*((signed char *) &SPCR1)` (parse_operator's inverse, print_device_lvalue: the preprocessor's expansion one tree with
   the cast's; the casts the device registers' default, convert_device_cast_default)
   @expect device_lvalues SCSR=short@0xfffffc0c,SPCR1=short@0xfffffc1a
   @expect preimage_print status status = SCSR & 0x40|status = *((signed char *) &SPCR1) */
extern short status;
void dev(void)
{
    status = *(short *) 0xFFFFFC0C & 0x40;
    status = *(signed char *) 0xFFFFFC1A;
}
