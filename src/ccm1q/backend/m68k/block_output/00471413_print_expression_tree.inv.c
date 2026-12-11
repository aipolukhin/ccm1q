/* Inverse of print_expression_tree (00471413), from its code: an infix dump of a tree:
   nothing for no node; a binary node (class 0x40) "( " left " %s " right " )" with its
   rule kind name; 96/97 "( " first " ) ? ( " second " ) : ( " third " )"; a unary one
   (class 0x20) its operator_name and "(" then its operand (no closing); leaves: 4
   "ENONE", 14 "ESTK", 5 "ECOND:" and the condition's name (branch_condition_names, "0"
   for 0), 8 constant_text, 9 "& " and the symbol's name (+0x30), 10 "EREG:unchosen" for
   -1 or the register's text, 12 "_" ccm_symbol_text, "+" for an offset not negative and
   "%ld" of it, 13 "(pc)" then as 12; another its hex_byte_text.  So the text reads back
   as the tree by that grammar: a node's text never starts with a space and every one
   that follows another starts with one, so an empty child is a position at a space or
   the end; "( " opens a binary or 96/97 node (" ) ? ( " after the first child tells
   96/97); a run without spaces holding "(" (but "(pc)") is a unary node's name; the
   fixed texts, "& ", "_" and "(pc)_" the leaves; another run a leaf text (a constant, a
   register or a hex opcode: inv_constant_text, inv_ccm_register_text, inv_hex_byte_text
   read it).  The nodes in tree[] (the shape, the children, the text: the rule's or the
   operator's name, the leaf's; the condition index; the offset), the root (-1: empty),
   or -2 when the text is not a dump. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char open_tree[] __asm__("DAT_004ad088");
extern char rule_format_tree[] __asm__("DAT_004ad08c");
extern char close_tree[] __asm__("DAT_004ad094");
extern char question_tree[] __asm__("s_)_?_(_004ad09c");
extern char colon_tree[] __asm__("s_)_:_(_004ad0a4");
extern char enone_tree[] __asm__("s_ENONE_004ad0b4");
extern char estk_tree[] __asm__("DAT_004ad0bc");
extern char econd_tree[] __asm__("s_ECOND:_004ad0c4");
extern char unchosen_tree[] __asm__("s_EREG:unchosen_004ad0cc");
extern char pc_tree[] __asm__("DAT_004ad0e4");
extern char *branch_condition_names_tree[23] __asm__("PTR_DAT_004abfe0");

static int starts(const char *s, const char *with)
{
  return !strncmp(s, with, strlen(with));
}

/* a run without spaces from at: its end */
static int run_end(const char *s, int at)
{
  return at + (int)strcspn(s + at, " ");
}

static int node(InvDumpNode *tree, int *count, int max, int shape, int form, const char *text, int length)
{
  InvDumpNode *n;
  if ( *count >= max )
    return -1;
  n = &tree[*count];
  memset(n, 0, sizeof(*n)), n->shape = shape, n->form = form, n->text = text, n->length = length, n->left = n->right = n->third = -1;
  return (*count)++;
}

static int parse(const char *s, int at, InvDumpNode *tree, int *count, int max, int *root, int depth)
{
  int end, k, child;
  *root = -1;
  if ( depth > 4096 )
    return -1;
  if ( !s[at] || s[at] == ' ' )
    return at;   /* (no node) */
  if ( starts(s + at, open_tree) )
  {
    int first, second, third, p, q;
    if ( (p = parse(s, at + (int)strlen(open_tree), tree, count, max, &first, depth + 1)) < 0 )
      return -1;
    if ( starts(s + p, question_tree) )
    {
      if ( (q = parse(s, p + (int)strlen(question_tree), tree, count, max, &second, depth + 1)) < 0 || !starts(s + q, colon_tree)
           || (q = parse(s, q + (int)strlen(colon_tree), tree, count, max, &third, depth + 1)) < 0 || !starts(s + q, close_tree) )
        return -1;
      if ( (k = node(tree, count, max, 3, 0, s + at, 0)) < 0 )
        return -1;
      tree[k].left = first, tree[k].right = second, tree[k].third = third, *root = k;
      return q + (int)strlen(close_tree);
    }
    /* " %s ": a space, the rule's name, a space */
    if ( s[p] != ' ' || (end = run_end(s, p + 1)) == p + 1 || s[end] != ' ' )
      return -1;
    if ( (q = parse(s, end + 1, tree, count, max, &second, depth + 1)) < 0 || !starts(s + q, close_tree) )
      return -1;
    if ( (k = node(tree, count, max, 2, 0, s + p + 1, end - p - 1)) < 0 )
      return -1;
    tree[k].left = first, tree[k].right = second, *root = k;
    return q + (int)strlen(close_tree);
  }
  end = run_end(s, at);
  if ( starts(s + at, enone_tree) && at + (int)strlen(enone_tree) == end )
    return *root = node(tree, count, max, 0, 4, s + at, end - at), *root < 0 ? -1 : end;
  if ( starts(s + at, estk_tree) && at + (int)strlen(estk_tree) == end )
    return *root = node(tree, count, max, 0, 14, s + at, end - at), *root < 0 ? -1 : end;
  if ( starts(s + at, unchosen_tree) && at + (int)strlen(unchosen_tree) == end )
    return *root = node(tree, count, max, 0, 10, s + at, end - at), *root < 0 ? -1 : (tree[*root].value = -1, end);
  if ( starts(s + at, econd_tree) )
  {
    /* the condition: "0", or a name of the table (the first index with it) */
    int from = at + (int)strlen(econd_tree), index = -1;
    if ( end == from + 1 && s[from] == '0' )
      index = 0;
    for ( k = 1; index < 0 && k < 23; ++k )
      if ( branch_condition_names_tree[k] && (int)strlen(branch_condition_names_tree[k]) == end - from && !strncmp(s + from, branch_condition_names_tree[k], (unsigned int)(end - from)) )
        index = k;
    if ( index < 0 || (*root = node(tree, count, max, 0, 5, s + from, end - from)) < 0 )
      return -1;
    return tree[*root].value = index, end;
  }
  if ( s[at] == '&' && s[at + 1] == ' ' )
  {
    end = run_end(s, at + 2);
    return *root = node(tree, count, max, 0, 9, s + at + 2, end - at - 2), *root < 0 ? -1 : end;
  }
  if ( s[at] == '_' || (starts(s + at, pc_tree) && s[at + (int)strlen(pc_tree)] == '_') )
  {
    /* the symbol's text and the offset: "+" and digits, or "-" and digits, at the end */
    int pc = s[at] != '_', from = at + (pc ? (int)strlen(pc_tree) : 0) + 1, sign = end - 1;
    while ( sign > from && s[sign] >= '0' && s[sign] <= '9' )
      --sign;
    if ( sign == end - 1 || (s[sign] != '+' && s[sign] != '-') || sign == from )
      return -1;
    if ( (*root = node(tree, count, max, 0, pc ? 13 : 12, s + from, sign - from)) < 0 )
      return -1;
    tree[*root].value = (int)strtol(s + (s[sign] == '+' ? sign + 1 : sign), 0, 10);
    return end;
  }
  for ( k = at; k < end && s[k] != '('; ++k )
    ;
  if ( k < end && k > at )
  {
    /* a unary node: its operator's name, "(", its operand */
    int p;
    if ( (p = parse(s, k + 1, tree, count, max, &child, depth + 1)) < 0 )
      return -1;
    if ( (*root = node(tree, count, max, 1, 0, s + at, k - at)) < 0 )
      return -1;
    return tree[*root].left = child, p;
  }
  return *root = node(tree, count, max, 0, 0, s + at, end - at), *root < 0 ? -1 : end;
}

int inv_print_expression_tree(const char *text, InvDumpNode *tree, int max, int *count)
{
  int root, end;
  *count = 0;
  end = parse(text, 0, tree, count, max, &root, 0);
  return end >= 0 && !text[end] ? root : -2;
}
