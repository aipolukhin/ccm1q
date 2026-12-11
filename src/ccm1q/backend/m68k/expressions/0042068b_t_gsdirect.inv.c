/* Inverse of t_gsdirect (0042068b), from its code: the value directive by the entry width (1
   DC.B, 2 DC.W, 4 DC.L; another width its message, ccm_template_error "t_gsdirect"), the D1
   and A0 scratch rules spilled (spill_temporary_register), two labels (ccm_new_internal_name_id:
   the loop's, then the search's), then
     "\tMOVE.L\t#_<values>-" "_<search>-<width>,<A0>\n"   (004a483c, 004a484c)
     "\tMOVE.L\t#0x<count-1>,<D1>\n"                      (004a4858)
     "_<loop>\tADDQ.L\t#<width>,<A0>\n"                   (004a486c)
     "_<search>\tCMP.<B|W|L>\t_<search>(PC,<A0>.L),<selector>\n" (004a4880)
     "\tDBLS\t<D1>,_<loop>\n"                              (004a489c)
     "\tBNE\t_<default>\n"                                 (004a48ac)
   and the indexed jump over D1 (emit_switch_jump of the offsets label, count-1, D1, 'L'), whose
   value is the value.  So the text gives the labels, the width, the count and the registers;
   printed back with the same formats it must be the text up to the jump, and the jump's
   inverse reads the rest (inv_t_gsdirect: 1 with them, 0 when the text is not such a search). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char values_format_gs[] __asm__("s_MOVE.L_#_%s-_004a483c");
extern char search_format_gs[] __asm__("s__%s-%d,%s_004a484c");
extern char count_format_gs[] __asm__("s_MOVE.L_#0x%lX,%s_004a4858");
extern char step_format_gs[] __asm__("s__%s_ADDQ.L_#%d,%s_004a486c");
extern char compare_format_gs[] __asm__("s__%s_CMP.%c__%s(PC,%s.L),%s_004a4880");
extern char loop_format_gs[] __asm__("s_DBLS_%s,_%s_004a489c");
extern char default_format_gs[] __asm__("s_BNE__%s_004a48ac");
/* the text from *at up to the first of the stop characters (at most size-1 of them) */
static int piece(const char **at, const char *stops, char *out, size_t size)
{
  size_t n = strcspn(*at, stops);
  if ( !n || n >= size )
    return 0;
  memcpy(out, *at, n), out[n] = 0, *at += n;
  return 1;
}
static int literal(const char **at, const char *text)
{
  size_t n = strlen(text);
  if ( strncmp(*at, text, n) )
    return 0;
  *at += n;
  return 1;
}
int inv_t_gsdirect(const char *text, const char *value, InvSdirectSearch *search)
{
  static char want[1024];
  char values[32], probe[32], width[16], count[16], loop[32], stepped[16], letter[4], base[32], index_again[16], count_again[16], loop_again[32], defaulted[32];
  const char *at = text;
  char *after;
  int k;
  if ( !literal(&at, "\tMOVE.L\t#_") || !piece(&at, "-", values, sizeof(values)) || !literal(&at, "-_") || !piece(&at, "-", probe, sizeof(probe))
       || !literal(&at, "-") || !piece(&at, ",", width, sizeof(width)) || !literal(&at, ",") || !piece(&at, "\n", search->index_register, sizeof(search->index_register))
       || !literal(&at, "\n\tMOVE.L\t#0x") || !piece(&at, ",", count, sizeof(count)) || !literal(&at, ",")
       || !piece(&at, "\n", search->count_register, sizeof(search->count_register)) || !literal(&at, "\n_") || !piece(&at, "\t", loop, sizeof(loop))
       || !literal(&at, "\tADDQ.L\t#") || !piece(&at, ",", stepped, sizeof(stepped)) || !literal(&at, ",") || !piece(&at, "\n", index_again, sizeof(index_again))
       || !literal(&at, "\n_") || !piece(&at, "\t", base, sizeof(base)) || !literal(&at, "\tCMP.") || !piece(&at, "\t", letter, sizeof(letter))
       || !literal(&at, "\t_") || !literal(&at, base) || !literal(&at, "(PC,") || !literal(&at, search->index_register) || !literal(&at, ".L),")
       || !piece(&at, "\n", search->selector_register, sizeof(search->selector_register)) || !literal(&at, "\n\tDBLS\t") || !piece(&at, ",", count_again, sizeof(count_again))
       || !literal(&at, ",_") || !piece(&at, "\n", loop_again, sizeof(loop_again)) || !literal(&at, "\n\tBNE\t_") || !piece(&at, "\n", defaulted, sizeof(defaulted))
       || !literal(&at, "\n") )
    return 0;
  search->width = (int)strtol(width, &after, 10);
  search->last_index = (unsigned int)strtoul(count, &after, 16);
  search->size_letter = letter[0];
  k = snprintf(want, sizeof(want), values_format_gs, values);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, search_format_gs, probe, search->width, search->index_register);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, count_format_gs, (unsigned long)search->last_index, search->count_register);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, step_format_gs, loop, search->width, search->index_register);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, compare_format_gs, probe, search->size_letter, probe, search->index_register, search->selector_register);
  k += snprintf(want + k, sizeof(want) - (unsigned int)k, loop_format_gs, search->count_register, loop);
  snprintf(want + k, sizeof(want) - (unsigned int)k, default_format_gs, defaulted);
  if ( strncmp(want, text, strlen(want)) || (size_t)(at - text) != strlen(want) || strcmp(base, probe) || strcmp(stepped, width) || strcmp(index_again, search->index_register)
       || strcmp(count_again, search->count_register) || strcmp(loop_again, loop) )
    return 0;
  if ( inv_gensym(values, &search->values_label) < 0 || inv_gensym(probe, &search->search_label) < 0 || inv_gensym(loop, &search->loop_label) < 0
       || inv_gensym(defaulted, &search->default_label) < 0 )
    return 0;
  return inv_emit_switch_jump(at, value, &search->offsets_label, &search->jump_register, &search->jump_size);
}

/* The generating direction (the decompiler, Phase 12 task 12): t_gsdirect's search as the code has it (formats
   004a483c..004a48ac, the labels' spelling the input's; the statements SDS debug records's: one per label): statement t
   "MOVE.L #<values>-<search>-<width>,<index>" and "MOVE.L #0x<count-1>,<count>" (MOVEQ.L the peephole's), statement
   t + 1 labelled <loop> "ADDQ.L #<width>,<index>", statement t + 2 labelled <search> "CMP.<s> <search>(PC,<index>.L),
   <selector>", "DBLS <count>,<loop>", "BNE <default>".  1 with the values' label, the entry width, the case count, the
   count register and the default's label; 0 else.  O(the lines) */
int inv_t_gsdirect_generate(const InvOwnerInput *in, const char (*labels)[64], int t, InvSearch *out)
{
  char index[16], index2[16], search[64], search2[64], loop[64], count_reg[16], count_reg2[16], selector[16], size;
  int width, width2, last, n;
  unsigned int count;
  const char *l;
  if ( t + 2 >= in->statements || in->first[t + 1] - in->first[t] != 2 || in->first[t + 2] - in->first[t + 1] != 1
       || in->first[t + 3] - in->first[t + 2] != 3 )
    return 0;
  l = in->line[in->first[t]];
  if ( sscanf(l, "\tMOVE.L\t#%63[^-]-%63[^-]-%d,%15[^\n]", out->values, search, &width, index) != 4 )
    return 0;
  l = in->line[in->first[t] + 1];
  if ( (sscanf(l, "\tMOVE.L\t#0x%x,%15[^\n]", &count, count_reg) != 2 && sscanf(l, "\tMOVEQ.L\t#0x%x,%15[^\n]", &count, count_reg) != 2
        && sscanf(l, "\tMOVEQ.L\t#%u,%15[^\n]", &count, count_reg) != 2 && sscanf(l, "\tMOVE.L\t#%u,%15[^\n]", &count, count_reg) != 2) )
    return 0;
  snprintf(loop, sizeof(loop), "%s", labels[t + 1]);
  if ( !loop[0] || strcmp(labels[t + 2], search) || sscanf(in->line[in->first[t + 1]], "\tADDQ.L\t#%d,%15[^\n]", &width2, index2) != 2 || width2 != width
       || strcmp(index2, index) )
    return 0;
  l = in->line[in->first[t + 2]];
  if ( sscanf(l, "\tCMP.%c\t%63[^(](PC,%15[^.].L),%15[^\n]", &size, search2, index2, selector) != 4 || strcmp(search2, search) || strcmp(index2, index)
       || (size == 'B' ? 1 : size == 'W' ? 2 : 4) != width )
    return 0;
  n = 0, last = sscanf(in->line[in->first[t + 2] + 1], "\tDBLS\t%15[^,],%63[^\n]%n", count_reg2, search2, &n);
  if ( last != 2 || strcmp(count_reg2, count_reg) || strcmp(search2, loop)
       || sscanf(in->line[in->first[t + 2] + 2], "\tBNE\t%63[^\n]", out->default_label) != 1 )
    return 0;
  out->width = width, out->count = (int)count + 1;
  snprintf(out->count_register, sizeof(out->count_register), "%s", count_reg);
  snprintf(out->selector, sizeof(out->selector), "%s", selector);
  return 1;
}
