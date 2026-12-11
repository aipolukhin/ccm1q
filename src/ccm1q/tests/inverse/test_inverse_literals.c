#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int write(int fd, const void *buffer, unsigned int size);
extern int reset_symbol_tables(void) __asm__("FUN_0047b41a");

/* Verify the allocated symbol's type and spelling for this literal. O(length) time, O(1) space. */
static int literal_matches(unsigned int symbol, const InvType *type, int expected_width, const char *expected)
{
  int kind = 0, width = 0;
  char text[32] = "";
  if ( symbol )
  {
    inv_set_derivation_at(type, 0, &kind, &width);
    inv_parse_postfix_expression_string_text(symbol, text, sizeof(text));
  }
  if ( symbol && kind == 3 && width == expected_width && !strcmp(text, expected) )
    return 1;
  char diagnostic[160];
  int size = snprintf(diagnostic, sizeof(diagnostic), "Literal %s produced symbol %x, derivation %d of width %d, text %s\n",
                      expected, symbol, kind, width, text);
  if ( size > 0 && (size_t)size < sizeof(diagnostic) )
    write(2, diagnostic, (unsigned int)size);
  return 0;
}

/* Literal text from toobj (0047bd6f) and the image registry. O(1) time and space for these fixtures. */
int test_main(int argc, const char **argv, const char **envp)
{
  static const unsigned char old_image[] = "\0\0old";
  static const unsigned char new_image[] = "\0\0newer";
  static const unsigned char adjacent[] = "one\0next";
  const unsigned int base = 0x1000;
  const InvGenString *string;
  const InvType *type = 0;
  unsigned int old_symbol, new_symbol;
  char text[32];
  InvGenString table[] = {{base + 2, 3, old_image + 2}};
  (void)envp;

  if ( inv_lines_same_code("\tDC.B\t\"1+1\",0\n", "\tDC.B\t\"2\",0\n") )
    return 1;
  if ( !inv_lines_same_code("\tDC.B\t\"1+1\",1+1\n", "\tDC.B\t\"1+1\",2\n") )
    return 2;
  if ( inv_lines_same_code("\tDC.B\t\"x\\\"1+1\",0\n", "\tDC.B\t\"x\\\"2\",0\n") )
    return 3;
  if ( inv_lines_same_code("\tDC.L\t8/2+2\n", "\tDC.L\t8/4\n")
       || inv_lines_same_code("\tDC.L\t_x/2+2\n", "\tDC.L\t_x/4\n")
       || inv_lines_same_code("\tDC.L\t_x*2+2\n", "\tDC.L\t_x*4\n") )
    return 17;
  if ( !inv_lines_same_code("\tMOVE.L\t4*1(A5,D7.L*4),_x+8+4\n", "\tMOVE.L\t4(A5,D7.L*4),_x+12\n") )
    return 18;
  if ( inv_lines_same_code("\tDC.L\t--1+1\n", "\tDC.L\t--2+2\n")
       || !inv_lines_same_code("\tDC.L\t--1+1\n", "\tDC.L\t2\n")
       || !inv_lines_same_code("\tSUBQ.L\t#--1,D7\n", "\tSUBQ.L\t#1,D7\n")
       || !inv_lines_same_code("\tMOVE.L\t4*-1(A1,D7.L*4),D7\n", "\tMOVE.L\t-4(A1,D7.L*4),D7\n") )
    return 22;
  static const struct { const char *edited, *original; } displacements[] = {
    {"0xFFFFFFF4", "0xFFFFFFF0"}, {"0xFFFFFFF4(A5)", "0xFFFFFFF0(A5)"},
    {"0x7FFFFFF4(A5)", "0x7FFFFFF0(A5)"}, {"4", "0"}, {"_x+4", "_x"}, {"2(A5)", "-2(A5)"},
    {"4(A5)", "(A5)"}, {"4(A5,D7.L*2)", "0(A5,D7.L*2)"},
  };
  for ( unsigned int i = 0; i < sizeof(displacements) / sizeof(displacements[0]); ++i )
  {
    char edited[INV_LINE];
    strcpy(edited, displacements[i].edited);
    int width = inv_lines_undo_displacement(4, edited, (int)strlen(edited));
    if ( width != (int)strlen(displacements[i].original) || strcmp(edited, displacements[i].original) )
      return 23;
  }

  const InvGenLiteral literals[] = {{0x1000, {1, 0}}, {0x2000, {2, 0}}};
  const char repeated_label[] = "\tMOVE.L\t_17,_17\n";
  const char repeated_address[] = "\tMOVE.L\t0x1000,0x1000\n";
  inv_gen_literals_set(literals, 2);
  if ( inv_lines_same_code(repeated_label, "\tMOVE.L\t0x1000,0x2000\n")
       || inv_lines_same_code("\tMOVE.L\t0x1000,0x2000\n", repeated_label) )
    return 19;
  if ( !inv_lines_same_code(repeated_label, repeated_address) || !inv_lines_same_code(repeated_address, repeated_label)
       || !inv_lines_same_code("\tMOVE.L\t_17,_18\n", "\tMOVE.L\t0x1000,0x2000\n") )
    return 20;
  inv_gen_literals_set(0, 0);

  static const struct { const unsigned char byte; const char *text; } spellings[] = {
    {'a', "\"a\""}, {'"', "\"\\\"\""}, {0xff, "\"\\377\""},
  };
  for ( unsigned int i = 0; i < sizeof(spellings) / sizeof(spellings[0]); ++i )
  {
    InvGenString single = {0, 1, &spellings[i].byte};
    int width = (int)strlen(spellings[i].text);
    if ( inv_parse_postfix_expression_string_literal(&single, text, width + 1) != width
         || strcmp(text, spellings[i].text) || inv_parse_postfix_expression_string_literal(&single, text, width) )
      return 21;
  }

  if ( argc < 2 )
    return 4;
  compiler_init(argv[1]);
  reset_symbol_tables();
  inv_gen_strings_image(old_image, base, sizeof(old_image), base + 2, base + sizeof(old_image));
  string = inv_gen_string_in_image(base + 2);
  old_symbol = inv_parse_postfix_expression_string_symbol(string, &type);
  if ( !literal_matches(old_symbol, type, 4, "\"old\"") )
    return 5;
  inv_gen_strings_image(new_image, base, sizeof(new_image), base + 2, base + sizeof(new_image));
  if ( inv_parse_postfix_expression_string_address(old_symbol)
       || inv_parse_postfix_expression_string_text(old_symbol, text, sizeof(text)) )
    return 6;
  string = inv_gen_string_in_image(base + 2);
  new_symbol = inv_parse_postfix_expression_string_symbol(string, &type);
  if ( new_symbol == old_symbol || !literal_matches(new_symbol, type, 6, "\"newer\"") )
    return 7;
  inv_gen_strings_image(0, 0, 0, 0, 0);
  if ( inv_gen_string_in_image(base + 2) || inv_parse_postfix_expression_string_address(new_symbol) )
    return 8;

  inv_gen_strings_set(table, 1);
  string = inv_gen_string_at(base + 2);
  old_symbol = inv_parse_postfix_expression_string_symbol(string, &type);
  if ( !literal_matches(old_symbol, type, 4, "\"old\"") )
    return 9;
  table[0].length = 5;
  table[0].bytes = new_image + 2;
  inv_gen_strings_set(table, 1);
  if ( inv_parse_postfix_expression_string_address(old_symbol)
       || inv_parse_postfix_expression_string_text(old_symbol, text, sizeof(text)) )
    return 10;
  string = inv_gen_string_at(base + 2);
  new_symbol = inv_parse_postfix_expression_string_symbol(string, &type);
  if ( new_symbol == old_symbol || !literal_matches(new_symbol, type, 6, "\"newer\"") )
    return 11;
  inv_gen_strings_set(0, 0);
  if ( inv_gen_string_at(base + 2) || inv_parse_postfix_expression_string_address(new_symbol) )
    return 12;

  inv_gen_strings_image(adjacent, base, sizeof(adjacent), base, base + 3);
  if ( inv_gen_string_in_image(base) )
    return 13;
  inv_gen_strings_image(adjacent, base, 3, base, base + 4);
  if ( inv_gen_string_in_image(base) )
    return 14;
  inv_gen_strings_image(adjacent, base, sizeof(adjacent), base, base + 4);
  string = inv_gen_string_in_image(base);
  if ( !string || string->length != 3 || memcmp(string->bytes, "one", 3) )
    return 15;
  inv_gen_strings_image(adjacent, base, sizeof(adjacent), base + 1, base + 4);
  string = inv_gen_string_in_image(base + 1);
  if ( !string || string->length != 2 || memcmp(string->bytes, "ne", 2) )
    return 16;
  inv_gen_strings_image(0, 0, 0, 0, 0);
  return 0;
}
