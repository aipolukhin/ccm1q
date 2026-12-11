/* Inverse of float_constant_label (0044146f), from its code: the constants of the type's
   size (4: DAT_004b85d0, else DAT_004b85d4) are a list ascending by ccm_compare_fp; a
   constant found gives its label (+0x0c); else a new block (allocate_block16: the next,
   the two words, the label) goes in before the first not below it, its label made by
   emit_aligned_label(4, type_alignment) and flagged 1, the constant written
   (emit_float_constant(4, words, size)).  So a label and the stream's text give: no text
   (1) the constant's node on the list (the list as it is); text (2) the node just put in
   (unlinked: its predecessor's link, or the list's head, its next before), the text the
   label and the constant (inv_emit_aligned_label, inv_emit_float_constant).  The words
   (*words) the node's.  The way, 0 when neither. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *float_constants_4 __asm__("DAT_004b85d0");
extern unsigned int *float_constants_8 __asm__("DAT_004b85d4");

int inv_float_constant_label(int size, int label, const char *text, int section_before, unsigned int *words, unsigned int **predecessor)
{
  unsigned int *node, *previous = 0;
  for ( node = size == 4 ? float_constants_4 : float_constants_8; node && (int)node[3] != label; previous = node, node = (unsigned int *)node[0] )
    ;
  if ( !node )
    return 0;
  words[0] = node[1], words[1] = node[2], *predecessor = previous;
  if ( !text || !text[0] )
    return 1;
  {
    /* the label line, then the constant's lines */
    int section, alignment, counter_before, got_section, got_size;
    unsigned int id, got[2];
    const char *second = strchr(text, '\n');
    static char first[512];
    if ( !second || second - text + 1 >= (int)sizeof(first) )
      return 0;
    /* (a section line before the label's when the section changed: keep it with the label) */
    if ( text[0] != '_' && (second = strchr(second + 1, '\n')) == 0 )
      return 0;
    memcpy(first, text, (unsigned int)(second - text + 1)), first[second - text + 1] = 0;
    if ( !(((unsigned int *)label)[2] & 1) )
      return 0;
    ((unsigned int *)label)[2] &= ~1u;
    if ( !inv_emit_aligned_label(first, section_before, (unsigned int *)label, &section, &id, &alignment, &counter_before) )
      return ((unsigned int *)label)[2] |= 1, 0;
    ((unsigned int *)label)[2] |= 1;
    if ( inv_emit_float_constant(second + 1, section, &got_section, &got_size, got) <= 0 || got_section != 4 )
      return 0;
    if ( got_size == 8 )
      return got[0] == words[0] && got[1] == words[1] ? 2 : 0;
    if ( got_size == 4 )
    {
      /* the narrowed word: the node's double among its pieces */
      static InvDoublePiece pieces[512];
      int n = inv_ccm_narrow_float_encoding(got[0], pieces, 512);
      return inv_ccm_narrow_float_encoding_pieces_hold(pieces, n, words) ? 2 : 0;
    }
    return 2;   /* (another size: no number written) */
  }
}
