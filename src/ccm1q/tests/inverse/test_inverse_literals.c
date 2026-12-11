#include "ccm1q_raw.h"
#include "inverse.h"

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");

/* Literal text from toobj (0047bd6f) and the image registry. O(1) time and space for these fixtures. */
int test_main(int argc, const char **argv, const char **envp)
{
  static const unsigned char old_image[] = "\0\0old";
  static const unsigned char new_image[] = "\0\0new";
  const unsigned int base = 0x1000;
  const InvGenString *string;
  (void)argc, (void)argv, (void)envp;

  if ( inv_lines_same_code("\tDC.B\t\"1+1\",0\n", "\tDC.B\t\"2\",0\n") )
    return 1;
  if ( !inv_lines_same_code("\tDC.B\t\"1+1\",1+1\n", "\tDC.B\t\"1+1\",2\n") )
    return 2;
  if ( inv_lines_same_code("\tDC.B\t\"x\\\"1+1\",0\n", "\tDC.B\t\"x\\\"2\",0\n") )
    return 3;

  inv_gen_strings_image(old_image, base, sizeof(old_image), base + 2, base + sizeof(old_image));
  string = inv_gen_string_in_image(base + 2);
  if ( !string || string->length != 3 || memcmp(string->bytes, "old", 3) )
    return 4;
  inv_gen_strings_image(new_image, base, sizeof(new_image), base + 2, base + sizeof(new_image));
  string = inv_gen_string_in_image(base + 2);
  if ( !string || string->length != 3 || memcmp(string->bytes, "new", 3) )
    return 5;
  inv_gen_strings_image(0, 0, 0, 0, 0);
  if ( inv_gen_string_in_image(base + 2) )
    return 6;
  return 0;
}
