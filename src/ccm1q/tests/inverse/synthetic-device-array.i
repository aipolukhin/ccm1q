/* a device array's elements (tools/fw/include/mc68332.h: `#define TR (*(short (*)[16])0xfffffd20u)`, the TPU parameter
   RAM's rows `#define PRAM (*(short (*)[16][8])0xffffff00u)`): an indexed element's read (the subscript's pointer
   constant, the default of an uncached address) by the array, `TR[1]`, `PRAM[6][2]`, another type's through the array
   `((int *) PRAM[6])[1]` (parse_operator's inverse, print_device_array)
   @expect device_lvalues TR=short[16]@0xfffffd20,PRAM=short[16][8]@0xffffff00,TR1=short@0xfffffd22
   @expect preimage_print word word = TR[1]|word = PRAM[6][2]|word = ((int *) PRAM[6])[1] */
extern int word;
void dev(void)
{
    word = ((short *) 0xFFFFFD22)[0];
    word = ((short *) 0xFFFFFF64)[0];
    word = ((int *) 0xFFFFFF64)[0];
}
