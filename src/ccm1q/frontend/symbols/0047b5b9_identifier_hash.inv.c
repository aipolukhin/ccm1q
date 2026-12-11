/* Inverse of identifier_hash (0047b5b9), from its code: over the first
   significant_name_length characters, sum = 8 * sum + character (signed, 16 bits), the
   value sum % 251.  As 8^6 = 0 mod 2^16 (8^5: the low bit), only the last six of those
   characters count.  So a value comes from the sums v, v + 251, ... below 65536
   (inv_identifier_hash: their number), and a sum from the names whose last characters
   give it; inv_identifier_hash_member builds one of six letters/digits from the low
   digit up (each character's residue mod 8 fixes a base-8 digit of the remaining sum). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned short significant_name_length_hash __asm__("DAT_004a2764");

int inv_identifier_hash(int value, unsigned short *sums, int max)
{
  int n = 0, sum;
  for ( sum = value; sum < 65536 && n < max; sum += 251 )
    sums[n++] = (unsigned short)sum;
  return n;
}

/* six characters whose sum is `sum` (the digits base 8 from the last character up) */
int inv_identifier_hash_member(unsigned int sum, char *name)
{
  static const char residues[8][2] = {{'H', 'P'}, {'A', 'I'}, {'B', 'J'}, {'C', 'K'}, {'D', 'L'}, {'E', 'M'}, {'F', 'N'}, {'G', 'O'}};
  int k;
  if ( significant_name_length_hash < 6 )
    return 0;
  for ( k = 5; k >= 0; --k )
  {
    char c = residues[sum & 7][0];
    name[k] = c;
    sum = ((sum - (unsigned int)c) & 0xffffu) >> 3;
  }
  name[6] = 0;
  return 1;
}
