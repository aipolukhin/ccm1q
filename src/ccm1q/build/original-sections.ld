SECTIONS {
 .rdata 0x4a0000 : { "@RDATA@"(.rodata) }
 .original_data 0x4a1000 : { "@DATA@"(.data) }
 /* Leave a page between writable recovered data and the default read-only sections. */
 . = ALIGN(CONSTANT(MAXPAGESIZE)) + CONSTANT(MAXPAGESIZE);
 ASSERT(SIZEOF(.rdata) <= 0x1000, "Original rdata overflow")
} INSERT AFTER .fini;
