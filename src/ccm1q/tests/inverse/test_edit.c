/* Round trip of ccm_edit_displacement (0041ff4c): random operand texts (registers,
   placeholders, displacements, frame offsets, absolute addresses, indexed forms) and
   edits go through the linked function; its model (inv_inst_edit_displacement) must give
   the same text, and inv_inst_unedit_displacement must give the operand back. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern char *__cdecl ccm_edit_displacement(signed int edit, char *text, char **end, unsigned int limit) __asm__("FUN_0041ff4c");
extern char *__cdecl format_number(char *destination, unsigned int value, int is_signed) __asm__("FUN_0048f510");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");

static unsigned int seed = 777;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

static void operand(char *out)
{
  static const char *registers[] = {"A0", "A1", "A4", "A5", "A6", "A7", "&I&", "&O&"};
  const char *r = registers[next() % 8];
  char d[32];
  format_number(d, next() % 3 ? next() % 300 : next() % 70000, 0);
  switch ( next() % 7 )
  {
    case 0:
      lib_sprintf(out, "(%s)", r);
      break;
    case 1:
      lib_sprintf(out, "%s(%s)", d, r);
      break;
    case 2:
      lib_sprintf(out, "-%s(%s)", d, r);
      break;
    case 3:
      lib_sprintf(out, "%%-_998-%s(A7)", d);
      break;
    case 4:
      lib_sprintf(out, "0x%X", 0x200000 + next() % 0x10000);
      break;
    case 5:
      lib_sprintf(out, "_symbol%d", next() % 50);
      break;
    default:
      lib_sprintf(out, "%s(%s,D%d.L)", d, r, next() % 8);
      break;
  }
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int k, n = argc > 2 ? 0 : 20000, model = 0, back = 0, shown = 0;
  char text[256], forward[256], modelled[256], undone[256];
  (void)envp;
  compiler_init(argv[1]);
  if ( !n )
    for ( k = 0; argv[2][k]; ++k )
      n = n * 10 + argv[2][k] - '0';
  for ( k = 0; k < n; ++k )
  {
    int edit = next() % 3 ? 4 : 2 + 2 * (next() % 6), j;
    char *end;
    operand(text);
    for ( j = 0; (forward[j] = text[j]); ++j )
      ;
    end = forward + j;
    ccm_edit_displacement(edit, forward, &end, (unsigned int)(forward + sizeof(forward) - 1));
    *end = 0;
    {
      const char *m = inv_inst_edit_displacement(text, edit, modelled), *u;
      int same = 1, model_matches, q;
      for ( q = 0; same && (m[q] || forward[q]); ++q )
        same = m[q] == forward[q];
      model_matches = same;
      model += model_matches;
      u = inv_inst_unedit_displacement(forward, edit, undone);
      for ( same = 1, q = 0; same && (u[q] || text[q]); ++q )
        same = u[q] == text[q];
      back += same;
      if ( (!same || !model_matches) && shown++ < 10 )
        lib_printf("edit %d of \"%s\": forward \"%s\", model \"%s\", undone \"%s\"\n", edit, text, forward, m, u);
    }
  }
  lib_printf("ccm_edit_displacement round trip: %d edits, model equal %d, given back %d\n", n, model, back);
  return model != n || back != n;
}
