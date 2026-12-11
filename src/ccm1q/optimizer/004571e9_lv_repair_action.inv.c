/* Inverse of lv_repair_action (004571e9), from its code: under opt_30 (opt_5b: the note
   "LV_repair_action: action: " with the statement's +0x10 word in hex and its end) the
   statement's sets +0x3c and +0x38 cleared (no +0x3c: the template error); unless the
   statement is the last (+0x1c) of a block (+0xc) of branch marker 7, along its uses
   (+0x1c, by word 0): an alias class (+0xc) or-s the class's owners (alias_class_owners:
   its cached set DAT_004b86c8) into +0x38; another use's owner's membership (+0x10, its
   +0x20; -1 none) is set in +0x38 when its bytes +0x20 and +0x22 differ, in +0x3c when
   its byte +0x21 is set (the walk of its +0x1c chunks only sets that bit again); then
   +0x3c without +0x38.  So the sets after are read by the same walk (their words before
   any: cleared): 1, or 0; without opt_30 nothing changed: 1.  The note's text gives the
   word (inv_lv_repair_action_note: 1, or 0 when the text is not one). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_30_repair_action __asm__("DAT_004be670");
extern unsigned int *alias_owner_sets_repair[32] __asm__("DAT_004b86c8");
extern unsigned int bit_masks_repair[32] __asm__("DAT_004a1ed0");
extern char note_prefix_repair[] __asm__("s_LV_repair_action:_action:_004a7cbc");
extern char note_end_repair[] __asm__("DAT_004a7cd8");

#define WORDS 4096
static unsigned int set_38[WORDS], set_3c[WORDS], other[WORDS];

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

static void flatten(const unsigned int *vector, unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    memcpy(flat, vector + 2, 4 * vector[1]);
}

static int equal(const unsigned int *vector, const unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    if ( memcmp(flat, vector + 2, 4 * vector[1]) )
      return 0;
  return 1;
}

static int set_bit(unsigned int *set, unsigned int words, unsigned int bit)
{
  if ( bit >> 5 >= words )
    return 0;
  set[bit >> 5] |= bit_masks_repair[bit & 31];
  return 1;
}

int inv_lv_repair_action(const unsigned int *statement)
{
  const unsigned int *use, *block = (const unsigned int *)statement[3];
  unsigned int words, w;
  if ( !opt_30_repair_action )
    return 1;
  if ( !statement[15] )
    return 0;
  if ( (words = words_of((const unsigned int *)statement[14])) > WORDS || words_of((const unsigned int *)statement[15]) != words )
    return -1;
  memset(set_38, 0, 4 * words), memset(set_3c, 0, 4 * words);
  if ( !(((const unsigned char *)block)[36] == 7 && (const unsigned int *)block[7] == statement) )
  {
    for ( use = (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
      if ( use[3] )
      {
        const unsigned int *owners = use[3] < 32 ? alias_owner_sets_repair[use[3]] : 0;
        if ( !owners || words_of(owners) != words )
          return 0;
        flatten(owners, other);
        for ( w = 0; w < words; ++w )
          set_38[w] |= other[w];
      }
      else
      {
        const unsigned char *bytes = (const unsigned char *)use;
        unsigned int bit = ((const unsigned int *)use[4])[8];
        if ( bit == 0xffffffffu )
          continue;
        if ( (bytes[32] != bytes[34] && !set_bit(set_38, words, bit)) || (bytes[33] && !set_bit(set_3c, words, bit)) )
          return 0;
      }
    for ( w = 0; w < words; ++w )
      set_3c[w] &= ~set_38[w];
  }
  return equal((const unsigned int *)statement[14], set_38) && equal((const unsigned int *)statement[15], set_3c);
}

int inv_lv_repair_action_note(const char *text, unsigned int *word)
{
  size_t prefix = strlen(note_prefix_repair);
  if ( strncmp(text, note_prefix_repair, prefix) || inv_print_hex_word(text + prefix, word) != 8 )
    return 0;
  return !strcmp(text + prefix + 8, note_end_repair);
}
