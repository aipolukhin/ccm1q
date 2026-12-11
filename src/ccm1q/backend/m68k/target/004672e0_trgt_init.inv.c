/* Inverse of trgt_init (004672e0), from its code: the magic without bits 2, 3 and 14 found
   in a processor entry's list of target_processor_table (20 bytes: the magic list, then the
   four option words); none: the family's default (0xa00 for filter 2, else 0x510; the
   default itself missing is the fatal "trgt_init"); the four words copied to
   target_option_words (its first halfword then the magic); every option entry of
   target_option_table (bits list, then four words) whose list has bits meeting the magic
   merged by merge_target_option_bits with its first such bits (the bits into the first
   halfword, the entry's halfwords at +8, +10 and words at +12, +16 into the target words at
   +4, +6, +8, +12); a negative index is the magic's position in target_table (missing:
   fatal); the index byte at +2, target_magic the first halfword, target_index_word the
   index; the value the index byte.  So the magic given is any with the same bits but 2, 3
   and 14 that the option lists meet alike (or any not found, for the default), the index
   given that value or negative (inv_trgt_init_holds: 1 when the state after is the call's
   for those arguments, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *target_processor_table_init[] __asm__("PTR_DAT_004abd60");
extern const unsigned short *target_option_table_init[] __asm__("PTR_DAT_004abf30");
extern unsigned char target_family_filter_init __asm__("DAT_004b5cd0");
extern unsigned int target_option_words_init[4] __asm__("DAT_004bd3f0");
extern const unsigned short target_table_magics_init[] __asm__("DAT_004ab954");
extern unsigned short target_magic_init __asm__("DAT_004b5cc8");
extern int target_index_word_init __asm__("DAT_004b5ccc");
int inv_trgt_init_holds(unsigned short magic, int index, int value)
{
  const unsigned int *const *entry;
  const unsigned short *m;
  unsigned short wanted = magic & 0xbff3;
  unsigned int want[4];
  int k, again;
  for ( again = 0; ; again = 1 )   /* (the magic's processor entry, or the default's) */
  {
    for ( entry = (const unsigned int *const *)target_processor_table_init; *entry; entry += 5 )
    {
      for ( m = (const unsigned short *)entry[0]; *m && *m != wanted; ++m )
        ;
      if ( *m )
        break;
    }
    if ( *entry )
      break;
    if ( again )
      return 0;   /* (the default missing: the fatal error) */
    wanted = magic = target_family_filter_init == 2 ? 0xa00 : 0x510;
  }
  want[0] = (((const unsigned int *)entry)[1] & 0xff000000u) | wanted, want[1] = ((const unsigned int *)entry)[2];
  want[2] = ((const unsigned int *)entry)[3], want[3] = ((const unsigned int *)entry)[4];
  for ( k = 0; target_option_table_init[5 * k]; ++k )   /* (merge_target_option_bits per entry, its first bits meeting the magic) */
    for ( m = target_option_table_init[5 * k]; *m; ++m )
      if ( *m & magic )
      {
        const unsigned int *option = (const unsigned int *)&target_option_table_init[5 * k];
        want[0] |= *m, want[1] |= option[2], want[2] |= option[3], want[3] |= option[4];
        break;
      }
  if ( index < 0 )
  {
    for ( index = 0; target_table_magics_init[6 * index] && target_table_magics_init[6 * index] != wanted; ++index )
      ;
    if ( !target_table_magics_init[6 * index] )
      return 0;   /* (missing: the fatal error) */
  }
  index &= 0xff;
  return target_option_words_init[0] == (want[0] | (unsigned int)index << 16) && target_option_words_init[1] == want[1]
         && target_option_words_init[2] == want[2] && target_option_words_init[3] == want[3] && target_magic_init == (unsigned short)want[0]
         && target_index_word_init == index && value == index;
}
