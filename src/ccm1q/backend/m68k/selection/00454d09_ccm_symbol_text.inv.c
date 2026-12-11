/* Inverse of ccm_symbol_text (00454d09): the symbol entries a printed name can come from.

   A symbol node (opcode 12) prints as '_' + ccm_symbol_text(entry) [+ offset].  An entry
   with no generated number (+0x0c zero) prints its own text at +0x30; the entries live
   in the identifier table identifier_buckets (DAT_004bc820, 251 chains by
   identifier_hash 0047b5b9, linked at +0x20).  The table is only read here:
   ccm_symbol_text itself marks the entry as used (+0x08 |= 2). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int identifier_buckets[256] __asm__("DAT_004bc820");
extern int __cdecl identifier_hash(const char *name) __asm__("FUN_0047b5b9");

/* the printed names of a variable's life pieces (add_sclife 0045195d chains a location record per piece; the core keeps
   the pieces apart as variables, its ALIAS rows name each by its variable for the printed C), sorted by the piece's
   name; none set, every entry prints its own.  O(n log n) */
static InvSymbolAlias *symbol_aliases;
static int symbol_alias_count;

static int by_piece(const void *a, const void *b)
{
  return strcmp(((const InvSymbolAlias *)a)->piece, ((const InvSymbolAlias *)b)->piece);
}

void inv_ccm_symbol_text_aliases(InvSymbolAlias *aliases, int n)
{
  if ( n > 0 )
    qsort(aliases, (unsigned int)n, sizeof(*aliases), by_piece);
  symbol_aliases = aliases, symbol_alias_count = n > 0 ? n : 0;
}

/* an entry's printed text: its own, a piece's its variable's (bsearch).  O(log aliases) */
const char *inv_ccm_symbol_text_name(int entry)
{
  InvSymbolAlias key;
  const InvSymbolAlias *alias;
  if ( (entry & 0xff000000) == INV_TEMPORARY )
  {
    /* an anonymous temporary of the repl_auto inverse */
    static char text[16];
    int id = entry & 0xffffff, k = 15;
    text[k] = 0;
    do
      text[--k] = '0' + id % 10, id /= 10;
    while ( id && k > 4 );
    text[--k] = '?', text[--k] = 't', text[--k] = '_';
    return text + k;
  }
  if ( !entry || *(int *)(entry + 12) )
    return "?";
  key.piece = (const char *)(entry + 48), key.name = 0;
  alias = symbol_alias_count ? bsearch(&key, symbol_aliases, (unsigned int)symbol_alias_count, sizeof(key), by_piece) : 0;
  return alias ? alias->name : key.piece;
}

int inv_ccm_symbol_text_entries(const char *name, int *entries, int max)
{
  int i, n = 0, k;
  for ( i = identifier_buckets[identifier_hash(name)]; i && n < max; i = *(int *)(i + 32) )
  {
    const char *text = (const char *)(i + 48);
    if ( *(int *)(i + 12) )
      continue;
    for ( k = 0; name[k] && name[k] == text[k]; ++k )
      ;
    if ( !name[k] && !text[k] )
      entries[n++] = i;
  }
  return n;
}

/* whether p is an entry of the identifier table (a payload word that may hold one) */
int inv_ccm_symbol_text_known(int p)
{
  int b, i;
  if ( !p )
    return 0;
  for ( b = 0; b < 256; ++b )
    for ( i = identifier_buckets[b]; i; i = *(int *)(i + 32) )
      if ( i == p )
        return 1;
  return 0;
}

/* inv_ccm_symbol_text (the layered inversion), from its code: the entry marked used
   (+0x08 |= 2; its bit before any); no number (+0x0c 0): its own text (+0x30); a number
   with flag 4: gensym_stmt's name; else gensym's.  So a name gives the ways: its own text
   (an entry without a number), a statement number (inv_gensym_stmt), a number (inv_gensym). */
int inv_ccm_symbol_text(const char *name, InvSymbolText *ways)
{
  ways->own = name[0] != 0;
  ways->stmt_numbered = inv_gensym_stmt(name, &ways->stmt_number) == 0;
  ways->numbered = inv_gensym(name, &ways->number) == 0;
  return ways->own + ways->stmt_numbered + ways->numbered;
}
