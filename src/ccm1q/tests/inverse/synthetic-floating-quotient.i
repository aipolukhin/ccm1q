/* a quotient of two integers each converted to double (the recorded example's `percent = (double) percent / (double)
   (END_FLASH_BANK - 0x404000)`): one operand cast by the source (gen_floating_operation_cast: two integers' common type
   an integer's), its helper's long operand the integer's own width (gen_floating_operand_width: a narrower value would
   be extended first), D7 materialized in a frame slot by inst's last gasp before __sltod
   @expect floating_quotient any */
extern unsigned short *END_FLASH_BANK, *free_memory;
extern int share;
void percent_share(void)
{
    int percent;
    percent = 100 * ((int) END_FLASH_BANK - (int) free_memory);
    share = (double) percent / (double) ((int) END_FLASH_BANK - 0x404000);
}
