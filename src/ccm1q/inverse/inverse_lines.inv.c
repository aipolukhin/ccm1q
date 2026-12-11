/* Line splitting shared by the inverses of the assembly writers. */
#include "ccm1q_raw.h"
#include "inverse.h"

/* "\t<mnemonic><separator><operands>\n" -> mnemonic and operands (the separator is a
   tab, a space, or " \t" where save_registers rewrote "MOVEM.L" into "MOVE.L ").
   A blank line has an empty mnemonic.  Returns the separator's length. */
int inv_lines_split_line(const char *text, InvLine *line)
{
  int i = 0, n = 0, separator = 0;
  line->mnemonic[0] = 0;
  line->separator[0] = 0;
  line->operands[0] = 0;
  while ( text[i] == '\t' || text[i] == ' ' )
    ++i;
  while ( text[i] && text[i] != '\t' && text[i] != ' ' && text[i] != '\n' && n < (int)sizeof(line->mnemonic) - 1 )
    line->mnemonic[n++] = text[i++];
  line->mnemonic[n] = 0;
  while ( text[i] == '\t' || text[i] == ' ' )
  {
    if ( separator < (int)sizeof(line->separator) - 1 )
      line->separator[separator] = text[i];
    ++separator;
    ++i;
  }
  line->separator[separator < (int)sizeof(line->separator) ? separator : (int)sizeof(line->separator) - 1] = 0;
  n = 0;
  while ( text[i] && text[i] != '\n' && n < (int)sizeof(line->operands) - 1 )
    line->operands[n++] = text[i++];
  line->operands[n] = 0;
  return separator;
}

static int same(const char *a, const char *b)
{
  while ( *a && *a == *b )
  {
    ++a;
    ++b;
  }
  return *a == *b;
}

/* peep_subst_registers (00466fd7) with the shift map the identity: each register
   placeholder "&X&" (X - 'A' a register below register_count) written as its name
   (register_names, DAT_004abf78), in place; the code the inverses read has the names */
extern const char *register_names_lines[] __asm__("PTR_DAT_004abf78");
extern unsigned char register_count_lines __asm__("DAT_004ac10c");
void inv_lines_register_names(char *line)
{
  char out[512];
  int i = 0, n = 0;
  while ( line[i] && n < (int)sizeof(out) - 8 )
  {
    int r = line[i] == '&' && line[i + 1] && line[i + 2] == '&'
              ? (line[i + 1] >= 'A' && line[i + 1] <= 'Z' ? line[i + 1] - 'A' : line[i + 1] - 'a') : -1;
    if ( r >= 0 && r < register_count_lines )
    {
      const char *name = register_names_lines[r];
      while ( *name && n < (int)sizeof(out) - 8 )
        out[n++] = *name++;
      i += 3;
      continue;
    }
    out[n++] = line[i++];
  }
  out[n] = 0;
  for ( i = 0; i <= n; ++i )
    line[i] = out[i];
}

/* the other way (the generating chain reads the stream's text): each register's name as a word (no letter, digit,
   '_' or '$' around it) written as its placeholder (register_placeholders DAT_004ac0a8: peep_subst_registers 00466fd7
   with the shift map the identity), the longest name first; in place.  O(line x registers) */
extern const char *register_placeholders_lines[] __asm__("PTR_DAT_004ac0a8");
static int word_character(char c)
{
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '$';
}
extern char shift_registers_lines __asm__("DAT_004bd6a0");
void inv_lines_register_placeholders(char *line)
{
  char out[512];
  int i = 0, n = 0;
  if ( !shift_registers_lines )
    return;   /* (ccm_register_text 00466793 prints the names then: the text is the stream's already) */
  while ( line[i] && n < (int)sizeof(out) - 8 )
  {
    int r, best = -1, best_length = 0;
    if ( !i || !word_character(line[i - 1]) )
      for ( r = 0; r < register_count_lines; ++r )
      {
        const char *name = register_names_lines[r];
        int l = name ? (int)strlen(name) : 0;
        if ( l > best_length && !strncmp(line + i, name, (unsigned int)l) && !word_character(line[i + l]) )
          best = r, best_length = l;
      }
    if ( best >= 0 && register_placeholders_lines[best] )
    {
      const char *p = register_placeholders_lines[best];
      while ( *p && n < (int)sizeof(out) - 8 )
        out[n++] = *p++;
      i += best_length;
      continue;
    }
    out[n++] = line[i++];
  }
  out[n] = 0;
  memcpy(line, out, (unsigned int)n + 1);
}

/* a displacement edit undone in a line as the code shows it: ccm_edit_displacement 0041ff4c's own edit
   (inv_ccm_edit_displacement), else as the assembler evaluated it (the adapter's text, the original compiler trace as68000
   folds a displacement's terms into one number, "_x+8+4" assembled "_x+0xC", "0x10+4(A5)" "0x14(A5)",
   "%-_998-8+4(A7)" "%-_998-4(A7)"): the first token's trailing number less the displacement, spelled as the compiler
   prints it (format_number 0048f510; an absolute 0 stays explicit, a zero suffix or simple register displacement
   can be omitted: "_x", "(A5)").  An indexed mode's text "<d>(An,Xn...)" carries its
   displacement, 0 too (the operand rules' templates "{0}({$l},)", "{$l:1}(,{$l:2.L*8})"), so the edit's "+4" goes after
   it and is folded: no "(An,Xn...)" preimage, the number less the displacement kept, "0(A5,D7.L*8)" (traced:
   the original compiler trace analysis/phase12/traces/indexed-halves-v1.txt: `MOVE.L 0+4(A5,D7.L*8),-(A7)`).
   Numeric addresses use the target's full 32-bit word. The new length, or -1. O(text) time, O(1) space. */
extern char *__cdecl format_number_lines(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");
int inv_lines_undo_displacement(int displacement, char *fragment, int length)
{
  char copy[INV_LINE], number_text[32];
  const char *paren, *from, *to, *number, *digits;
  char *end;
  unsigned int original, value;
  int prefix, indexed;
  if ( length < 0 || length >= INV_LINE )
    return -1;
  memcpy(copy, fragment, (unsigned int)length), copy[length] = 0;
  paren = strchr(copy, '(');
  indexed = paren && paren > copy && paren[1] == 'A' && memchr(paren, ',', strcspn(paren, ")")) && !inv_rules_off("undo_displacement_indexed");
  if ( !indexed && (prefix = inv_ccm_edit_displacement(displacement, fragment, length)) >= 0 )
    return prefix;
  from = copy;
  if ( copy[0] == '(' )
    from = copy + 1, to = from + strcspn(from, ",)");
  else
    to = paren ? paren : copy + strlen(copy);
  /* The first token ends in a signed offset, or consists entirely of an address. */
  const char *plus = memrchr(from, '+', (unsigned int)(to - from)), *minus = memrchr(from, '-', (unsigned int)(to - from));
  const char *sign = !plus ? minus : !minus ? plus : plus > minus ? plus : minus;
  number = sign ? sign : from;
  digits = sign ? sign + 1 : from;
  if ( digits == to || *digits < '0' || *digits > '9' )
    return -1;
  unsigned long long parsed = strtoull(digits, &end, 0);
  if ( end != to || parsed > 0xffffffffu )
    return -1;
  original = (unsigned int)parsed;
  if ( sign && *sign == '-' )
    original = 0u - original;
  value = original - (unsigned int)displacement;

  int absolute = !paren && number == from;
  const char *replacement = number_text;
  if ( !value && !indexed && !absolute )
    number_text[0] = '\0';
  else
  {
    int signed_spelling = sign || (!absolute && original < 0x80000000u);
    int negative = signed_spelling && (value & 0x80000000u);
    format_number_lines(number_text + 1, negative ? 0u - value : value, 0);
    number_text[0] = negative ? '-' : number > from ? '+' : 0;
    if ( !number_text[0] )
      replacement = number_text + 1;
  }
  return snprintf(fragment, INV_LINE, "%.*s%s%s", (int)(number - copy), copy, replacement, to);
}

/* A line emit_branch 0041fdbc printed (its label's spelling aside: the label's number is not in the bytes, so the
   text is read with a placeholder name): 1 with the condition (0..10 a conditional branch, 11 always: BRA) and the
   label (the line's own text, newline aside), 0 for any other line.  O(the line) */
int inv_lines_branch(const char *line, int *condition, char *label)
{
  static char text[INV_LINE];
  char name[64], *tab;
  snprintf(text, sizeof(text), "%s", line);
  if ( text[0] != '\t' || text[1] != 'B' || !(tab = strrchr(text, '\t')) || tab == text )
    return 0;
  snprintf(label, 64, "%.*s", (int)strcspn(tab + 1, "\n"), tab + 1);
  strcpy(tab + 1, "_1\n");
  return inv_emit_branch(text, condition, name) > 0 && *condition <= 11;
}

/* (bsearch's order of the statements' labels) */
typedef struct { const char *label; int statement; } LinesLabel;
static int by_lines_label(const void *a, const void *b)
{
  return strcmp(((const LinesLabel *)a)->label, ((const LinesLabel *)b)->label);
}
/* The statements' flow (statement s: lines first[s] .. first[s + 1] - 1, labels[s] its label or ""): successors[2 s]
   the next statement unless the last line (the drop regions' marks aside) jumps (BRA, emit_branch's condition 11),
   leaves (JMP; RTS, RTE, RTD: endfrm's) or s is the last; successors[2 s + 1] the target statement of a branch (by its
   label, bsearch over the sorted labels), -1 none.  O(statements log statements + lines) time, O(statements) memory */
int inv_lines_statement_flow(char (*lines)[INV_LINE], const int *first, int statements, const char (*labels)[64], int *successors)
{
  LinesLabel *sorted = calloc((unsigned int)statements + 1, sizeof(LinesLabel)), key, *hit;
  int s, n = 0, q, cc;
  char label[64];
  if ( !sorted )
    return -1;
  for ( s = 0; s < statements; ++s )
    if ( labels[s][0] )
      sorted[n].label = labels[s], sorted[n++].statement = s;
  qsort(sorted, (unsigned int)n, sizeof(LinesLabel), by_lines_label);
  for ( s = 0; s < statements; ++s )
  {
    int branch;
    for ( q = first[s + 1] - 1; q >= first[s] && lines[q][0] == '.'; --q )
      ;
    branch = q >= first[s] && inv_lines_branch(lines[q], &cc, label);
    successors[2 * s] = (branch && cc == 11) || (q >= first[s] && (!strncmp(lines[q], "\tJMP", 4) || !strncmp(lines[q], "\tRT", 3)))
                        || s + 1 >= statements ? -1 : s + 1;
    key.label = label;
    successors[2 * s + 1] = branch && (hit = bsearch(&key, sorted, (unsigned int)n, sizeof(LinesLabel), by_lines_label)) ? hit->statement : -1;
  }
  free(sorted);
  return statements;
}

/* Return the width of one quoted token, including delimiters. O(token length) time, O(1) space. */
static size_t quoted_width(const char *text)
{
  const char *end = text + 1;
  while ( *end && *end != *text )
  {
    if ( *end == '\\' && end[1] )
      ++end;
    ++end;
  }
  return (size_t)(end - text) + (*end != 0);
}

/* A numeric factor in inst (0044db64) and format_number (0048f510) output, including
   sign sequences such as the emitted #--1. O(factor length) time, O(1) space. */
static const char *assembly_factor(const char *text, unsigned int *value)
{
  char *end;
  int negative = 0;
  while ( *text == '+' || *text == '-' )
    negative ^= *text++ == '-';
  if ( *text < '0' || *text > '9' )
    return 0;
  *value = (unsigned int)strtoul(text, &end, 0);
  if ( negative )
    *value = 0u - *value;
  return end;
}

/* a line as the assembler evaluates it, for comparing the compiler's text with the adapter's (the original compiler trace
   SDS debug records's code printed as the stream prints it): as68000 folds a displacement's or an address's numeric terms into
   one number ("_x+8+4" is "_x+0xC", "0x10+4(A5)" "0x14(A5)", "%-_998-8+4(A7)" "%-_998-4(A7)", a zero sum after a symbol
   nothing) and assembles an immediate's value at the operation's size (format_number 0048f510 prints a negative
   constant of an unsigned header as its 32-bit word, "#0xFFFFFF99" of CMP.B the adapter's "#-0x67", the same byte).
   A term may be a product (switch lines_scaled_term): inst 0044db64 prints an index's scaled constant as "<s>*<k>"
   (the rule 004aa3c8's "{4*$r}(,{$l})", inv_lines_scaled_product below), which as68000 evaluates, "4*1(A5,D7.L*4)"
   the adapter's "4(A5,D7.L*4)" (the recorded example's `ad_buff[cnt_five + 1]`; traced:
   the original compiler trace analysis/phase12/traces/array-sum-v1.txt). Canonicalize complete numeric runs.
   Other operators outside quoted tokens leave the comparison to the exact text. O(line) time, O(1) space. */
static int assembled_text(const char *line, char *out, int size)
{
  int i = 0, n = 0, immediate = 0, scaled_term_off = inv_rules_off("lines_scaled_term");
  unsigned int mask = 0xffffffffu;
  const char *dot = strchr(line, '.'), *tab = line[0] == '\t' ? strchr(line + 1, '\t') : 0;
  if ( dot && tab && dot < tab )
    mask = dot[1] == 'B' ? 0xffu : dot[1] == 'W' ? 0xffffu : 0xffffffffu;
  while ( line[i] && n < size - 24 )
  {
    char c = line[i];
    if ( c == '"' || c == '\'' )
    {
      /* Quoted operands emitted by toobj (0047bd6f) are literal bytes. */
      size_t width = quoted_width(line + i);
      if ( width >= (size_t)(size - n) )
        return -1;
      memcpy(out + n, line + i, width);
      i += (int)width;
      n += (int)width;
      immediate = 0;
      continue;
    }
    /* A register's fixed index scale is part of the addressing syntax. */
    if ( c == '*' && line[i + 1] && strchr("1248", line[i + 1]) && strchr(",)", line[i + 2]) )
    {
      out[n++] = line[i++];
      out[n++] = line[i++];
      continue;
    }
    if ( c == '&' && ((line[i + 1] >= 'A' && line[i + 1] <= 'Z') || (line[i + 1] >= 'a' && line[i + 1] <= 'z'))
         && line[i + 2] == '&' )
    {
      memcpy(out + n, line + i, 3);
      n += 3, i += 3;
      continue;
    }
    if ( strchr("*/<>=^&|~!", c) )
      return -1;
    unsigned int term;
    int sign = c == '+' || c == '-';
    const char *end = sign || (c >= '0' && c <= '9' && (!i || !word_character(line[i - 1])))
                      ? assembly_factor(line + i, &term) : 0;
    if ( end )
    {
      unsigned int sum = 0;
      int symbol_before = i && (word_character(line[i - 1]) || line[i - 1] == '%');
      for ( ;; )
      {
        while ( *end == '*' && !scaled_term_off )
        {
          unsigned int factor;
          end = assembly_factor(end + 1, &factor);
          if ( !end )
            return -1;
          term *= factor;
        }
        sum += term;
        if ( *end != '+' && *end != '-' )
          break;
        const char *next = assembly_factor(end, &term);
        if ( !next )
          return -1;
        end = next;
      }
      i = (int)(end - line);
      const char *after = line + i + strspn(line + i, " \t");
      /* An absolute operand can carry a size suffix, separate from its value. */
      if ( after == line + i && after[0] == '.' && after[1] && strchr("WwLl", after[1]) )
        after += 2;
      if ( *after && !strchr(",()[]\r\n;", *after) )
        return -1;
      if ( immediate )
        n += snprintf(out + n, (unsigned int)(size - n), "%#x", sum & mask);
      else if ( symbol_before && sum )
        n += snprintf(out + n, (unsigned int)(size - n), "%c%#x", (int)sum < 0 ? '-' : '+', (int)sum < 0 ? -sum : sum);
      else if ( !symbol_before )
        n += snprintf(out + n, (unsigned int)(size - n), "%#x", sum);
      immediate = 0;
      continue;
    }
    if ( sign && (line[i + 1] == '+' || line[i + 1] == '-') )
      return -1;  /* A nonnumeric sign sequence must not be reduced at a later sign. */
    immediate = c == '#';
    if ( word_character(c) || c == '%' )
    {
      /* (an identifier whole: a register's or a symbol's digits are no term) */
      while ( (word_character(line[i]) || line[i] == '%' || line[i] == '.') && n < size - 24 )
        out[n++] = line[i++];
      immediate = 0;
      continue;
    }
    out[n++] = line[i++];
  }
  out[n] = 0;
  return line[i] ? -1 : n;
}

typedef struct { const char *label; int width; unsigned int address; } LinesLiteralBinding;

/* Order literal label spellings without copying or terminating their tokens. O(label length) time, O(1) space. */
static int by_literal_label(const void *a, const void *b)
{
  const LinesLiteralBinding *x = a, *y = b;
  return x->width == y->width ? memcmp(x->label, y->label, (size_t)x->width) : x->width - y->width;
}

/* two lines the same code as the assembler evaluates them (assembled_text); a literal's internal label (`_<digits>`,
   put_internal_label_line of the constant's label: its address the link's) where the other has a number is that
   number when the image has a literal there (the DATA rows' table, inv_gen_literal_words). Every use of a label
   within the comparison must agree on its address. O(line + k log literals + line log k) time for k substitutions,
   O(line) scratch bounded by INV_LINE. */
int inv_lines_same_code(const char *a, const char *b)
{
  char x[2 * INV_LINE], y[2 * INV_LINE];
  LinesLiteralBinding bindings[INV_LINE];  /* Each substitution consumes at least two characters of x. */
  int count = 0;
  const char *p, *q;
  if ( !strcmp(a, b) )
    return 1;
  if ( assembled_text(a, x, (int)sizeof(x)) < 0 || assembled_text(b, y, (int)sizeof(y)) < 0 )
    return 0;
  for ( p = x, q = y; *p && *q; )
  {
    if ( *p == '"' || *p == '\'' || *q == '"' || *q == '\'' )
    {
      if ( *p != *q )
        return 0;
      size_t width = quoted_width(p);
      if ( quoted_width(q) != width || memcmp(p, q, width) )
        return 0;
      p += width;
      q += width;
      continue;
    }
    const char *label = *p == '_' && p[1] >= '0' && p[1] <= '9' ? p : *q == '_' && q[1] >= '0' && q[1] <= '9' ? q : 0;
    const char *number = label == p ? q : p;
    unsigned int words[2];
    if ( label && (label == (label == p ? x : y) || !word_character(label[-1]))
         && *number >= '0' && *number <= '9' && (number == (number == p ? x : y) || !word_character(number[-1]))
         && !inv_rules_off("lines_literal_label") )
    {
      int width = 1 + (int)strspn(label + 1, "0123456789");
      char *number_end;
      unsigned int address = (unsigned int)strtoul(number, &number_end, 0);
      if ( !word_character(label[width]) && !word_character(*number_end) && inv_gen_literal_words(address, words) )
      {
        bindings[count++] = (LinesLiteralBinding){label, width, address};
        if ( label == p )
          p += width, q = number_end;
        else
          q += width, p = number_end;
        continue;
      }
    }
    if ( *p != *q )
      return 0;
    ++p, ++q;
  }
  if ( *p || *q )
    return 0;
  if ( count > 1 )
  {
    qsort(bindings, (size_t)count, sizeof(bindings[0]), by_literal_label);
    for ( int i = 1; i < count; ++i )
      if ( bindings[i - 1].address != bindings[i].address && !by_literal_label(bindings + i - 1, bindings + i) )
        return 0;
  }
  return 1;
}

/* a region's text as the assembler evaluated it, undone for an index's scaled constant: an operand rule whose template
   region is "<s>*$r" (or "$l"; inst 0044db64 at the rule 004aa3c8 "{4*$r}(,{$l})": construct_72's sum of the index and
   a constant under the index's shift by s, the constant printed after the scale, "4*1") is assembled as the product's
   number (as68000 evaluates the term, the original compiler trace "4*1(A1,D1.L*4)" "4(A1,D1.L*4)"), so a region text N
   is "<s>*<N/s>" when s divides N, N/s spelled as the compiler prints a constant (format_number 0048f510, its sign
   before).  The template's region: the target-th brace at depth 0, inv_sds_replace's count ("$(" "$)" literal).  The new
   length, or -1 (no such region, not a number, no divisor).  Traced: the original compiler trace
   analysis/phase12/traces/array-sum-v1.txt (`MOVE.L 4*1(A1,D1.L*4),0(A1,D1.L*4)`).  O(template + text) */
int inv_lines_scaled_product(const char *template, int region, const char *text, int length, char *out, int size)
{
  const char *p;
  char number[32], digits[32], *stop;
  int k = 0, depth = 0;
  long scale, value;
  if ( !template || region < 1 || length <= 0 || length >= (int)sizeof(digits) )
    return -1;
  for ( p = template; *p; ++p )
    if ( *p == '$' && p[1] )
      ++p;
    else if ( *p == '{' && !depth++ && ++k == region )
      break;
    else if ( *p == '}' && depth )
      --depth;
  if ( !*p )
    return -1;
  scale = strtol(p + 1, &stop, 10);
  if ( stop == p + 1 || scale < 2 || stop[0] != '*' || stop[1] != '$' || (stop[2] != 'r' && stop[2] != 'l') )
    return -1;
  memcpy(digits, text, (unsigned int)length), digits[length] = 0;
  value = strtol(digits, &stop, 0);
  if ( stop == digits || *stop || value % scale )
    return -1;
  format_number_lines(number, (unsigned int)(value / scale < 0 ? -(value / scale) : value / scale), 0);
  return snprintf(out, (unsigned int)size, "%ld*%s%s", scale, value < 0 ? "-" : "", number);
}

/* The registers live at each statement from its lines (statement s: lines first[s] .. first[s + 1] - 1, the drop
   regions' marks aside): use the registers a line reads before the statement writes them, def[s] those it writes
   (inv_split_calls_line_registers, line_effect's); over the flow (successors as inv_lines_statement_flow gives them)
   live-in = use | (live-out & ~def), live-out the successors' live-in, to the fixed point (16-bit sets, backwards);
   live[s] = live-in | (def & live-out): a binding the statement reads, one it defines for later, one it keeps (the
   statements a binding holds its register over: avail_asn 00406726's selection).  0, -1 without memory.
   O(statements x passes + lines) time, O(statements) memory */
int inv_lines_statement_lives(char (*lines)[INV_LINE], const int *first, int statements, const int *successors, unsigned int *live, unsigned int *def)
{
  unsigned int *use = calloc((unsigned int)(statements > 0 ? statements : 1), 2 * sizeof(unsigned int)), *in_live = use + statements;
  int s, g, changed = 1;
  if ( !use )
    return -1;
  for ( s = 0; s < statements; ++s )
  {
    unsigned int written = 0, rd, wr, rp, wp;
    int load, call;
    for ( g = first[s]; g < first[s + 1]; ++g )
      if ( lines[g][0] != '.' && inv_split_calls_line_registers(lines[g], &rd, &wr, &rp, &wp, &load, &call) >= 0 )
        use[s] |= rd & ~written, written |= wr;
    def[s] = written, live[s] = 0;
  }
  while ( changed )
  {
    changed = 0;
    for ( s = statements - 1; s >= 0; --s )
    {
      unsigned int out = 0, now;
      if ( successors[2 * s] >= 0 )
        out |= in_live[successors[2 * s]];
      if ( successors[2 * s + 1] >= 0 )
        out |= in_live[successors[2 * s + 1]];
      now = use[s] | (out & ~def[s]);
      live[s] = now | (def[s] & out);
      if ( now != in_live[s] )
        in_live[s] = now, changed = 1;
    }
  }
  free(use);
  return 0;
}
