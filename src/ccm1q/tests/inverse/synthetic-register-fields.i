/* PLATFORM mask contexts; unrelated literals and reserved bits stay numeric.
 @expect device_lvalues SCSR_L=signed char@fffffc0d,SPCR0=short@fffffc18,SPCR1=short@fffffc1a,SCSR=short@fffffc0c,SCSR_TDRE=bit@100,SCSR_PF=bit@1,SCSR_TC=bit@80,PORTQS=signed char@fffffc15
 @expect front_device SPCR0 SPCR0_MSTR | SPCR0_BITS(8) | SPCR0_CPHA | SPCR0_SPBR(17)
 @expect front_device SPCR0 mask | SPCR0_BITS(8)
 @expect front_device SPCR1 SPCR1_SPE >> 8
 @expect front_statement highstatus SCSR_TDRE >> 8
 @expect front_statement wordstatus != (SCSR_TDRE | SCSR_TC)
 @expect front_statement shifted 0x8000u
 @expect front_statement shifted_bits 0x80u
 @expect front_statement negative_direct != -1
 @expect front_statement negative_masked != -1
 @expect front_statement erased != -1
 @expect front_statement wide & 0x80
 @expect front_statement port PORTQS_PQS(7)
 @expect front_statement ordered < 384
 @expect front_statement lowstatus SCSR_PF
 @expect front_statement reserved reserved = SPCR0 & 0x4000
 @expect front_device SPCR0 SPCR0_BITS(16)
 @expect front_statement unrelated unrelated = 32768
*/
extern int config, compose, high, highstatus, lowstatus, reserved, zero_bits, unrelated, wordstatus, ordered, wide, port;
extern short mask;
extern int negative_direct, negative_masked, erased;
extern unsigned int shifted, shifted_bits;
void fields(void)
{
    config = (*(short *)0xfffffc18u = 0xA111);
    compose = (*(short *)0xfffffc18u = mask | 0x2000);
    high = (*(signed char *)0xfffffc1au |= 0x80);
    highstatus = (*(signed char *)0xfffffc0cu & 1) != 1;
    wordstatus = (*(short *)0xfffffc0cu & 384) != 384;
    ordered = (*(short *)0xfffffc0cu & 384) < 384;
    lowstatus = (*(signed char *)0xfffffc0du & 1) != 1;
    reserved = *(short *)0xfffffc18u & 0x4000;
    zero_bits = (*(short *)0xfffffc18u = 0x8101);
    wide = *(short *)0xfffffc15u & 0x80;
    port = *(signed char *)0xfffffc15u & 0x80;
    shifted = (*(short *)0xfffffc18u | 0x8000u) >> 1;
    shifted_bits = (*(short *)0xfffffc0cu | 0x80u) >> 1;
    negative_direct = *(short *)0xfffffc18u != -1;
    negative_masked = (*(short *)0xfffffc18u | 0x8000) != -1;
    erased = *(short *)0x400000 != -1;
    unrelated = 32768;
}
