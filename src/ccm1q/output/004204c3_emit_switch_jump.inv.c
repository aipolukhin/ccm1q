/* Inverse of emit_switch_jump (004204c3), from its code: the size 'L' when opt_16, a
   ptrf_option other than 2 and bit 0x10 of target_cpu_flags byte 3, else 'W' (with a range
   outside 16 bits doubled: the message only); with bit 2 of target_option_word_2 one
   "MOVE.size _label(PC,reg.index*scale),reg", else "ADD.index reg,reg" (twice for 'L') and
   "MOVE.size _label(PC,reg.index),reg"; then "JMP _label(PC,reg.size)"; the label gensym's,
   the register register_names[the index given]; the value "DC.L" or "DC.W".  So the text
   gives the label's number, the register and the index size (the range only decides the
   message: any) (inv_emit_switch_jump: 1 with them, 0 not such a text). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const char *register_names_switch[] __asm__("PTR_DAT_004abf78");
extern char opt_16_switch __asm__("DAT_004be656");
extern short ptrf_option_switch __asm__("DAT_004bdb7a");
extern signed char target_cpu_flags_3_switch __asm__("DAT_004bd3fc+3");
extern short target_option_word_2_switch __asm__("DAT_004bd3f6");
extern char str_move_pc_scaled_switch[] __asm__("s_MOVE.%c__%s(PC,%s.%c*%d),%s_004a47d4");
extern char str_add_switch[] __asm__("s_ADD.%c_%s,%s_004a4798");
extern char str_add_again_switch[] __asm__("s_ADD.%c_%s,%s_004a47a8");
extern char str_move_pc_switch[] __asm__("s_MOVE.%c__%s(PC,%s.%c),%s_004a47b8");
extern char str_jmp_pc_switch[] __asm__("s_JMP__%s(PC,%s.%c)_004a47f4");
extern char str_dc_l_switch[] __asm__("DAT_004a4808");
extern char str_dc_w_switch[] __asm__("DAT_004a4810");
int inv_emit_switch_jump(const char *text, const char *value, unsigned int *label, int *reg, int *index_size)
{
  static char want[512], sym[64], name[16];
  const char *jmp = strstr(text, "\tJMP\t_"), *paren, *dot, *r;
  char size = opt_16_switch && ptrf_option_switch != 2 && (target_cpu_flags_3_switch & 0x10) ? 'L' : 'W';
  int k, n, c;
  if ( value != (size == 'L' ? str_dc_l_switch : str_dc_w_switch) || !jmp || !(paren = strstr(jmp, "(PC,")) || paren - jmp - 6 >= (int)sizeof(sym) )
    return 0;
  memcpy(sym, jmp + 6, (unsigned int)(paren - jmp - 6)), sym[paren - jmp - 6] = 0;
  if ( inv_gensym(sym, label) < 0 || !(dot = strchr(paren + 4, '.')) || dot - paren - 4 >= (int)sizeof(name) )
    return 0;
  memcpy(name, paren + 4, (unsigned int)(dot - paren - 4)), name[dot - paren - 4] = 0;   /* (the register's name, then its entry) */
  for ( k = 0; register_names_switch[k] && strcmp(register_names_switch[k], name); ++k )
    ;
  if ( !register_names_switch[k] )
    return 0;
  r = register_names_switch[k];
  if ( target_option_word_2_switch & 2 )   /* (the index size: after the register's '.' in the MOVE, or the ADD's) */
  {
    const char *index = strstr(text, "(PC,");
    if ( !index || !(index = strchr(index + 4, '.')) )
      return 0;
    c = (unsigned char)index[1];
    n = snprintf(want, sizeof(want), str_move_pc_scaled_switch, size, sym, r, c, size == 'L' ? 4 : 2, r);
  }
  else
  {
    if ( strncmp(text, "\tADD.", 5) )
      return 0;
    c = (unsigned char)text[5];
    n = snprintf(want, sizeof(want), str_add_switch, c, r, r);
    if ( size == 'L' )
      n += snprintf(want + n, sizeof(want) - (unsigned int)n, str_add_again_switch, c, r, r);
    n += snprintf(want + n, sizeof(want) - (unsigned int)n, str_move_pc_switch, size, sym, r, c, r);
  }
  snprintf(want + n, sizeof(want) - (unsigned int)n, str_jmp_pc_switch, sym, r, size);   /* (the pieces read must give the whole text) */
  if ( strcmp(want, text) )
    return 0;
  *reg = k, *index_size = c;
  return 1;
}

/* The generating direction (the decompiler, Phase 12 task 12): the jump's lines as the code has them, with bit 2 of
   target_option_word_2 "MOVE.<s> <table>(PC,<reg>.<i>*<k>),<reg>" then "JMP <table>(PC,<reg>.W)" (the labels'
   spelling the input's): 1 with the table's label and the register's name, 0 else (the ADD form not read).
   O(the lines) */
int inv_emit_switch_jump_generate(const char *move, const char *jump, char *table, char *reg)
{
  char size, index, table2[64], reg2[16], reg3[16];
  if ( sscanf(move, "\tMOVE.%c\t%63[^(](PC,%15[^.].%c", &size, table, reg, &index) != 4 || (size != 'W' && size != 'L')
       || sscanf(jump, "\tJMP\t%63[^(](PC,%15[^.].W)", table2, reg2) != 2 || strcmp(table, table2) || strcmp(reg, reg2)
       || !strstr(move, "),") || sscanf(strstr(move, "),") + 2, "%15[^\n]", reg3) != 1 || strcmp(reg3, reg) )
    return 0;
  return 1;
}
