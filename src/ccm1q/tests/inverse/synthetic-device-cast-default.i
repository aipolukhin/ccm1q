/* a device register's uncached address (00489c3c's cast or index, a lossy point: the original compiler trace its
   default the cast, the register read by its lvalue's name (convert_device_cast_default); the index under the reading
   (P12_DEVICE_INDEX) where the allocator caches it (the recorded example)
   @expect device_lvalues SPSR=signed char@0xfffffc1f
   @expect preimage_print qsm_status qsm_status = SPSR */
extern signed char qsm_status;
void read_status(void)
{
    qsm_status = *(signed char *) 0xFFFFFC1F;
}
