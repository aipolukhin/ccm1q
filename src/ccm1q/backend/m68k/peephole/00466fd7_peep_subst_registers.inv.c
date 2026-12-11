/* Inverse of peep_subst_registers (00466fd7), from its code:

     every "&X&" of the line (X a letter, 'A'.. or 'a'.., its index below register_count)
     becomes register_names[register_shift_map[index]]; another '&' takes its other branch,
     which moves the output by `Destination - Source` (the line is corrupted: the compiler
     writes '&' only in placeholders, so its lines never take it).

   A register's name in the substituted line was either written so or a placeholder of any
   index the shift map sends to that register (the map need not be one to one: a shifted
   register and its scratch register both print the scratch one), in either letter case.
   inv_peep_subst_registers_sites lists the places where a name can come from a
   placeholder (the text position, the name's length, the indices as a mask);
   inv_peep_subst_registers_apply writes the line with a chosen index (or -1: the name
   itself) per place, the placeholders in upper case. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern const char *register_names_subst[] __asm__("PTR_DAT_004abf78");
extern int register_shift_map_subst[24] __asm__("DAT_004bd400");
extern unsigned char register_count_subst __asm__("DAT_004ac10c");

/* the indices of the placeholders the shift map sends to register `reg` (a mask) */
static unsigned int preimage_indices(int reg)
{
  unsigned int mask = 0;
  int x;
  for ( x = 0; x < register_count_subst && x < 32; ++x )
    if ( register_shift_map_subst[x] == reg )
      mask |= 1u << x;
  return mask;
}

int inv_peep_subst_registers_sites(const char *text, int *at, int *length, unsigned int *indices, int max)
{
  int p, n = 0;
  for ( p = 0; text[p] && n < max; ++p )
  {
    int r, best = -1, best_length = 0;
    for ( r = 0; r < register_count_subst; ++r )
    {
      const char *name = register_names_subst[r];
      int k;
      for ( k = 0; name && name[k] && text[p + k] == name[k]; ++k )
        ;
      if ( name && !name[k] && k > best_length )
        best = r, best_length = k;
    }
    if ( best >= 0 && preimage_indices(best) )
    {
      at[n] = p, length[n] = best_length, indices[n] = preimage_indices(best), ++n;
      p += best_length - 1;
    }
  }
  return n;
}

void inv_peep_subst_registers_apply(const char *text, const int *at, const int *length, const int *chosen, int count, char *out)
{
  int p = 0, o = 0, s = 0;
  while ( text[p] )
  {
    while ( s < count && at[s] < p )
      ++s;
    if ( s < count && at[s] == p && chosen[s] >= 0 )
    {
      out[o++] = '&', out[o++] = (char)('A' + chosen[s]), out[o++] = '&';
      p += length[s];
      continue;
    }
    out[o++] = text[p++];
  }
  out[o] = 0;
}
