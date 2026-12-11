/* Inverse of constant_text (00471302), from its code: a type neither integer nor pointer
   gives "flt:%08.08lX%08.08lX" of the words +0x1c, +0x20; else an address-flagged node (+8
   bit 8) "%" and "+" (unless a signed integer's negative value) first, then (a3, no
   address flag) DAT_004ad06c's format of the value, or format_number of it (signed for a
   signed integer).  So a text gives: the float words (1); or the value (2: format_number,
   *value; 4: the a3 format, *plain_value; with *address the "%"/"+" prefix).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char flt_format_constant[] __asm__("s_flt:%08.08lX%08.08lX_004ad070");
extern char a3_format_constant[] __asm__("DAT_004ad06c");

int inv_constant_text(const char *text, unsigned int *words, int *address, int *value, int *plain_value)
{
  int ways = 0, n = 0, got;
  char check[64];
  *address = 0;
  if ( !strncmp(text, "flt:", 4) && strlen(text) == 20 && sscanf(text + 4, "%8x%8x", &words[0], &words[1]) == 2 )
  {
    snprintf(check, sizeof(check), flt_format_constant, words[0], words[1]);
    ways |= !strcmp(check, text) ? 1 : 0;
  }
  if ( text[0] == '%' )
    *address = 1, n = text[1] == '+' ? 2 : 1;
  if ( (got = inv_format_number(text + n, value)) >= 0 && got == (int)strlen(text + n) )
    ways |= 2;
  if ( !*address && sscanf(text, a3_format_constant, plain_value) == 1 && (snprintf(check, sizeof(check), a3_format_constant, *plain_value), !strcmp(check, text)) )
    ways |= 4;
  return ways;
}

extern char *__cdecl format_number_constant(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");

/* a line's immediate in a signed integer's spelling ("#-0x80": constant_text formats a signed type's value signed) as an
   unsigned type's constant of the operation's width prints the same bits ("#0x80", format_number unsigned): the other
   reading of a text whose type the bytes do not carry (A0's adapter spells the signed one first,
   the original compiler trace  The line "\t<MNEMONIC>.<B|W|L>\t...#-<number>..."; 1 with out, 0 none.  O(line) */
int inv_constant_text_unsigned_line(const char *line, char *out, int size)
{
  const char *dot = strchr(line + 1, '.'), *tab = strchr(line + 1, '\t'), *hash = strstr(line, "#-");
  int value, read, bits;
  char number[16];
  if ( inv_rules_off("constant_text_unsigned") || !hash || !dot || !tab || tab - dot != 2 || (read = inv_format_number(hash + 1, &value)) <= 0 )
    return 0;
  bits = dot[1] == 'B' ? 8 : dot[1] == 'W' ? 16 : dot[1] == 'L' ? 32 : 0;
  if ( !bits || (bits < 32 && value < -(1 << (bits - 1))) )
    return 0;
  format_number_constant(number, bits < 32 ? (unsigned int)value & ((1u << bits) - 1) : (unsigned int)value, 0);
  return snprintf(out, (unsigned int)size, "%.*s#%s%s", (int)(hash - line), line, number, hash + 1 + read) < size;
}
