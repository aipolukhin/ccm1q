/* Inverse of describe_type_for_message (0040c392), from its code: the buffer DAT_004b70f8
   emptied; a derived type (a derivation count): by ccm_derivation_kind's bits, bit 4 a pointer
   ("const " for bit 1, "volatile " for bit 2, then "pointer"), another derivation "?"; a base
   type: "const ", "volatile ", "unsigned " for qualifier bits 0x40, 0x80, 0x20, then
   base_type_names[kind & 0xf]; the value the buffer.  So the text gives the family of types:
   derived, with the pointer's qualifier bits or another derivation; or a base type, its
   qualifier bits and the base codes whose name is the rest (the table names two codes "int"
   and two "char") (inv_describe_type_for_message: 1 with the family, 0 when the text is no
   such words); a type and its derivation bits are a member when the code gives that text
   (inv_describe_type_for_message_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char type_text_buffer_dt[] __asm__("DAT_004b70f8");
extern char const_text_dt[] __asm__("s_const_004a1ba4");
extern char volatile_text_dt[] __asm__("s_volatile_004a1bac");
extern char pointer_text_dt[] __asm__("s_pointer_004a1bb8");
extern char other_text_dt[] __asm__("DAT_004a1bc0");
extern char base_const_text_dt[] __asm__("s_const_004a1bc4");
extern char base_volatile_text_dt[] __asm__("s_volatile_004a1bcc");
extern char unsigned_text_dt[] __asm__("s_unsigned_004a1bd8");
extern const char *base_type_names_dt[16] __asm__("PTR_DAT_004b4eb0");
/* the text past a word at its start (present 1), or the text itself (present 0) */
static const char *word(const char *at, const char *text, int *present)
{
  size_t n = strlen(text);
  *present = !strncmp(at, text, n);
  return *present ? at + n : at;
}
int inv_describe_type_for_message(const char *text, const char *value, InvTypeText *family)
{
  const char *at;
  int present;
  unsigned int k;
  if ( value != type_text_buffer_dt || text != type_text_buffer_dt )
    return 0;
  memset(family, 0, sizeof(*family));
  if ( !strcmp(text, other_text_dt) )
    return family->derived = 1, 1;
  at = word(text, const_text_dt, &present), family->bits |= present ? 1 : 0;
  at = word(at, volatile_text_dt, &present), family->bits |= present ? 2 : 0;
  if ( !strcmp(at, pointer_text_dt) )
    return family->derived = 1, family->bits |= 4, 1;
  family->bits = 0;
  at = word(text, base_const_text_dt, &present), family->bits |= present ? 0x40 : 0;
  at = word(at, base_volatile_text_dt, &present), family->bits |= present ? 0x80 : 0;
  at = word(at, unsigned_text_dt, &present), family->bits |= present ? 0x20 : 0;
  for ( k = 0; k < 16; ++k )
    if ( !strcmp(at, base_type_names_dt[k]) )
      family->base_codes |= 1u << k;
  return family->base_codes != 0;
}
int inv_describe_type_for_message_holds(const InvTypeText *family, const unsigned char *type_header, int derivation_bits)
{
  if ( family->derived )
    return type_header[1] && (family->bits & 4 ? (derivation_bits & 4) && (unsigned int)(derivation_bits & 3) == (family->bits & 3) : !(derivation_bits & 4));
  return !type_header[1] && (unsigned int)(type_header[0] & 0xe0) == family->bits && (family->base_codes >> (type_header[0] & 0xf) & 1);
}
