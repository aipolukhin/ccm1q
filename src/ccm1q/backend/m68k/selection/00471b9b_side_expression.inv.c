/* Inverse of side_expression (00471b9b), from its code: a debug dump of a tree at an
   indent: no node ";   0x00\n"; a node with a pending list (+0x10): the node without it
   at indent + 2, then ";   ADDR  " "%-15s%*s%s" of "side", indent + 1 and " ", "side
   expression\n", then the pending node at indent + 2; a binary node (class 0x40): its left
   at indent + 2, its dump_type_line named by its opcode (hex_text_slot_b), its right; 96/97:
   left, the line named "?", middle, the line named ":", third; another: its line without
   a name and the opcode's hex (hex_text_slot_c for a unary one, then its operand at indent
   + 2; hex_byte_text for the rest) and a newline.  So the text reads back as the tree:
   the lines (null, pending, node lines through inv_dump_type_line) in the code's order,
   each node line at its indent (inv_dump_type_line_indents), the opcode's class telling
   the shape (a left subtree first for binary, 96/97 and pending nodes).  The nodes in
   tree[] (their header addresses, line fields, opcodes, children), the root's index, or
   -1 when the text is not a dump. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_side[98] __asm__("DAT_004bd5a0");
extern char null_dump_side[] __asm__("s_;_0x00_004ad198");
extern char pending_prefix_side[] __asm__("DAT_004ad1a4");
extern char pending_name_side[] __asm__("s_side_expression_004ad1ac");

#define LINES 4096
typedef struct { int kind; const char *text; int length, m; InvTypeLine line; unsigned int value; } Line;   /* kind 0 null, 1 pending, 2 node; m the indent's spaces */
static Line lines[LINES];
static int line_count;
static char buffer[1 << 16];

static int indent_ok(const Line *l, int indent)
{
  int indents[3], n, k;
  if ( l->kind != 2 && l->kind != 1 )
    return 0;
  for ( n = inv_dump_type_line_indents(l->m, indents), k = 0; k < n; ++k )
    if ( indents[k] == indent )
      return 1;
  return 0;
}

/* a line's indent (the nonnegative one of its spaces: m - 1, or 0 for one space) */
static int indent_of(const Line *l)
{
  return l->m > 1 ? l->m - 1 : 0;
}

static int class_of(unsigned int op)
{
  return backend_opcode_class_flags_side[(signed char)op];
}

static int parse(int i, int indent, InvSideNode *tree, int *count, int max, int *root, int no_pending);

/* a node line at the indent: a unary node (its operand after) or another (none) */
static int node_line(int i, int indent, InvSideNode *tree, int *count, int max, int *root)
{
  InvSideNode *node;
  unsigned int op;
  if ( i >= line_count || lines[i].kind != 2 || !indent_ok(&lines[i], indent) || *count >= max )
    return -1;
  op = lines[i].value;
  if ( (class_of(op) & 0x40) || (signed char)op == 96 || (signed char)op == 97 )
    return -1;
  node = &tree[*root = (*count)++];
  memset(node, 0, sizeof(*node)), node->line = lines[i].line, node->opcode = (int)op, node->shape = 0, node->left = node->right = node->third = node->pending = -1;
  if ( class_of(op) & 0x20 )
  {
    int child;
    node->shape = 1;
    if ( (i = parse(i + 1, indent + 2, tree, count, max, &child, 0)) < 0 )
      return -1;
    tree[*root].left = child;
    return i;
  }
  return i + 1;
}

static int parse(int i, int indent, InvSideNode *tree, int *count, int max, int *root, int no_pending)
{
  int left, j, child, k;
  InvSideNode *node;
  if ( i >= line_count )
    return -1;
  if ( lines[i].kind == 2 && indent_ok(&lines[i], indent) )
    return node_line(i, indent, tree, count, max, root);
  /* a left subtree first (a null one too), or the node itself at indent + 2 (pending); a
     null line is the node itself when the next line is an ancestor's (less indented) */
  if ( lines[i].kind == 0 && (i + 1 >= line_count || lines[i + 1].kind == 0 || indent_of(&lines[i + 1]) < indent) )
    return *root = -1, i + 1;
  if ( (j = parse(i, indent + 2, tree, count, max, &left, 0)) < 0 || j >= line_count )
    return -1;
  if ( lines[j].kind == 1 && indent_ok(&lines[j], indent) && !no_pending )
  {
    /* the pending list: the node above, its address the line's */
    if ( left < 0 || tree[left].line.header != lines[j].line.header )
      return -1;
    if ( (k = parse(j + 1, indent + 2, tree, count, max, &child, 0)) < 0 )
      return -1;
    tree[left].pending = child, *root = left;
    return k;
  }
  if ( lines[j].kind != 2 || !indent_ok(&lines[j], indent) || *count >= max )
    return -1;
  node = &tree[*root = (*count)++];
  memset(node, 0, sizeof(*node)), node->line = lines[j].line, node->left = left, node->right = node->third = node->pending = -1;
  if ( lines[j].length == 1 && lines[j].text[0] == '?' )
  {
    /* 96/97: middle, the ":" line (the same node), third */
    int middle, third;
    node->shape = 3;
    if ( (k = parse(j + 1, indent + 2, tree, count, max, &middle, 0)) < 0 || k >= line_count || lines[k].kind != 2 || !indent_ok(&lines[k], indent)
         || lines[k].length != 1 || lines[k].text[0] != ':' || lines[k].line.header != tree[*root].line.header )
      return -1;
    if ( (k = parse(k + 1, indent + 2, tree, count, max, &third, 0)) < 0 )
      return -1;
    tree[*root].right = middle, tree[*root].third = third, tree[*root].opcode = -1;   /* (96 or 97: the text does not tell) */
    return k;
  }
  if ( !(class_of(lines[j].value) & 0x40) )
    return -1;
  node->shape = 2, node->opcode = (int)lines[j].value;
  if ( (k = parse(j + 1, indent + 2, tree, count, max, &child, 0)) < 0 )
    return -1;
  tree[*root].right = child;
  return k;
}

int inv_side_expression(const char *text, int indent, InvSideNode *tree, int max, int *count)
{
  const char *at = text;
  int root, end;
  unsigned int null_length = (unsigned int)strlen(null_dump_side);
  line_count = 0, *count = 0;
  if ( strlen(text) >= sizeof(buffer) )
    return -1;
  strcpy(buffer, text), at = buffer;
  while ( *at )
  {
    char *newline = strchr(at, '\n'), saved;
    Line *l;
    if ( !newline || line_count == LINES )
      return -1;
    l = &lines[line_count++], saved = newline[1], newline[1] = 0;
    if ( !strcmp(at, null_dump_side) )
      l->kind = 0;
    else if ( !strncmp(at, pending_prefix_side, strlen(pending_prefix_side)) && inv_print_hex_word(at + strlen(pending_prefix_side), &l->line.header) == 8
              && !strncmp(at + strlen(pending_prefix_side) + 8, "  side", 6) && strlen(at) > strlen(pending_name_side)
              && !strcmp(at + strlen(at) - strlen(pending_name_side), pending_name_side) )
    {
      /* ";   ADDR  side" padded to 15, the indent's spaces, "side expression\n" */
      const char *spaces = at + strlen(pending_prefix_side) + 8 + 6;
      int total = (int)strspn(spaces, " ");
      if ( spaces + total != at + strlen(at) - strlen(pending_name_side) || total < 12 )
        return -1;
      l->kind = 1, l->m = total - 11, l->text = spaces + total, l->length = (int)strlen(pending_name_side);
    }
    else
    {
      InvTypeLine parsed[2];
      int n = inv_dump_type_line(at, (int)strlen(at) - 12, parsed);
      if ( n <= 0 || !parsed[0].name_present )
        return -1;
      /* the line's name or text: the first one that is no space after the indent (the
         class read in full: a following "c" or "v" is the qualifiers', and a name never
         starts with a space) */
      l->line = parsed[0], l->text = at + parsed[0].name_high, l->length = parsed[0].name_end - parsed[0].name_high;
      l->kind = 2, l->m = parsed[0].name_high - 14 - parsed[0].line_length - parsed[0].pad;
      if ( !(l->length == 1 && (l->text[0] == '?' || l->text[0] == ':')) )
      {
        char digits[16];
        if ( l->length >= (int)sizeof(digits) )
          return -1;
        memcpy(digits, l->text, (unsigned int)l->length), digits[l->length] = 0;
        if ( inv_hex_byte_text(digits, &l->value) != l->length )
          return -1;
      }
    }
    newline[1] = saved, at = newline + 1;
  }
  end = parse(0, indent, tree, count, max, &root, 0);
  return end == line_count ? root : -1;
}
