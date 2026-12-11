SECTIONS {
 .rdata 0x4a0000 : { "@RDATA@"(.rodata) }
 .original_data 0x4a1000 : { "@DATA@"(.data) }
 ASSERT(SIZEOF(.rdata) <= 0x1000, "Original rdata overflow")
} INSERT AFTER .text;
