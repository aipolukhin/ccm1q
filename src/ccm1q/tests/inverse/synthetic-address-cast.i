/* an integer constant address read through with no temporary (the recorded example's QSM registers, every data register
   taken): the cast `*(T *) c` (convert_for_address 00489c15, flag 4: a data register's class) or the index
   `((T *) c)[0]` (a pointer constant, an address register's) compile alike here; the lossy reading
   (the original compiler trace P12_ADDRESS_CAST) prints the cast
   @expect address_cast_reading on
   @expect preimage_print qsm_status qsm_status = *((signed char *) 0xfffffc1fu) */
extern signed char qsm_status;
void read_status(void)
{
    qsm_status = *(signed char *) 0xFFFFFC1F;
}
