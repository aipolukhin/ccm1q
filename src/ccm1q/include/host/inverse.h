/* Inverses of named ccm1q functions (the *.inv.c files next to their forward sources).

   Conventions: an inverse takes what its forward function produced (text, records)
   and returns the forward function's inputs, or -1 when the input is not something the
   forward function can produce.  Round-trip tests in inverse-tests/ run the forward
   function from the linked compiler and check inverse(forward(x)) == x and
   forward(inverse(text)) == text.  Written in the forward sources' dialect
   (ccm1q_raw.h types, __asm__ link labels), compiled by inverse_test.py. */
#ifndef CCM1Q_INVERSE_H
#define CCM1Q_INVERSE_H

/* One assembly line as the code generator writes it: "\t<mnemonic>\t<operands>\n". */
typedef struct
{
  char mnemonic[16];
  char separator[8];     /* raw blanks between mnemonic and operands */
  char operands[240];
} InvLine;
int inv_lines_split_line(const char *text, InvLine *line);

/* format_number (0048f510): decimal up to 9, "0x" hexadecimal above, '-' if signed. */
int inv_format_number(const char *text, int *value);
/* the frame layer's leaves inverted: hex_digit (00494580), hex_digits (0048f44a),
   hex_text (0048f4c1), fits_signed (0048f5e1), select_section (00454ad8) */
int inv_hex_digit(int c);
int inv_hex_digits(const char *text, int digits, int overflow, unsigned int *low_bits);
int inv_hex_text(const char *text, unsigned int *number);
void inv_fits_signed(int width, int *low, int *high);
int inv_select_section(const char *text, int current_before, int *section);
/* save_registers (0041f21d), restore_registers (0041f7ad) inverted from their text */
int inv_save_registers_list_line(const char *text, const char *mnemonic, int letter, const char *before, int first, int last, const char *tail, int *mask);
int inv_save_registers(const char *text, int *mask);
int inv_restore_registers(const char *text, int *mask, int *fp_taken);

/* format_register_list (0041f4a9): "D2/D3/A2" over register indices [first, last] of
   register_masks (D0-D7 = 0-7, A0-A7 = 8-15, FP0-FP7 = 16-23); returns the characters
   read, ORs the registers into *mask; *count = registers read. */
int inv_format_register_list(const char *text, int first, int last, int *mask, int *count);

/* The frame of one function as begin_frame (0041f55c) and endfrm (0041f9d5) print it,
   inverted from their text (0041f55c_begin_frame.inv.c, 0041f9d5_endfrm.inv.c) */
typedef struct
{
  int needs_frame_link;  /* LINK A6 ... UNLK A6 */
  int frame_size;        /* frame_size (DAT_004bdc20): 0 or negative */
  int frame_size_known;  /* endfrm: the release printed it */
  int registers_taken;   /* save / restore mask: bits 0-14 MOVEM.L, 16-23 FMOVEM.X */
  int is_interrupt;      /* RTE */
  int callee_pop_bytes;  /* RTD #n, or MOVE.L (A7)+,A0 / LEA n(A7),A7 / JMP (A0) */
  int link_form;         /* 0 LINK A6,#n; 1 LINK.L; 2 MOVE.L A6,-(A7) / MOVE.L A7,A6 + allocation */
  int uses_rtd;          /* RTD #n */
  int adjusted_negative; /* "_998 = %" (ccm_adjusted_negative_constant) */
  int symbol_999;        /* "_999 = %" (DAT_004bd6b8) */
} InvFrame;
int inv_begin_frame(const char *text, InvFrame *frame);
int inv_endfrm(const char *text, InvFrame *frame);
/* fprintf of a format with one number text / none, as the C library prints the format */
int inv_format_number_printed(const char *text, const char *format, int *value);
int inv_format_number_printed_text(const char *text, const char *format);


/* peep (004667cf) inverted: the temporary-stream inputs a final text comes from, as a
   lattice over the text (nodes: a position and the peepholer's control state; edges: the
   input lines that print a piece; 004667cf_peep.inv.c) */
typedef struct
{
  int pos;               /* the text position */
  unsigned int flags;    /* the control state there */
  int counter;           /* internal_label_counter there (a BEQ rewrite takes it), -1 not yet fixed */
  int next;              /* the next node at the same position */
  int first_edge, edges; /* its edges, in rank order */
  double count;          /* log10 of the inputs' number from here to the end (-HUGE_VAL: none) */
} InvPeepNode;
typedef struct
{
  int kind, to;          /* the edge's kind, its node (-1: a window group, its ends' nodes) */
  double count;          /* its own readings (a window's parses; a group: to the ends reached) */
  int at, end;           /* what it prints: text[at, end) (a group: from at) */
  int state, variant, y_at, y_length, x, y, labelled, a1, dbf_at, field_dangling;
  int ends_at, ends;     /* a group's ends (InvPeep.end_node, end_pos) */
} InvPeepEdge;
typedef struct
{
  const char *text;
  int n, nodes, edges, capacity_nodes, capacity_edges, end_count, capacity_ends;
  int *head;             /* the first node at each position (-1 none) */
  InvPeepNode *node;
  InvPeepEdge *edge;
  int *end_node, *end_pos;
  int member_counter;    /* the last member's internal_label_counter before peep (-1: any) */
} InvPeep;
double inv_peep(const char *text, InvPeep *lattice);   /* log10 of the inputs' number (-HUGE_VAL: none) */
/* an input of the lattice by local choices: choose(count, context) picks one of `count`
   alternatives at each node and in each window; its length, -1 */
int inv_peep_member(const InvPeep *lattice, unsigned int (*choose)(unsigned int count, void *context), void *context, char *input, int max);
void inv_peep_free(InvPeep *lattice);
int inv_peep_edge(const InvPeep *lattice, int edge, unsigned int choice, char *lines, int max, int *to);

/* Instruction selection (inst 0044db64): the expression node trees whose code, as the
   linked inst prints it for one node, is the given instruction lines.  Candidate trees
   come from the operand syntax (registers, immediates, (An), d(An), absolute
   addresses), the opcodes whose rule templates start with the mnemonic, and the types
   of the operand texts; each is checked by running inst on it in a child process, so
   every returned tree is exact. */
#define INV_LINE 256
#define INV_STATEMENT_PART 0x00ffffff   /* a tree's statement number (bits 0-11: its STMT id) with its part (12-23: a statement
                                          of a tail's copy, inv_opt_tail_generate_rows' ".S"): one source statement */
typedef struct
{
  unsigned char kind_qualifiers, derivation_count;
  short derivation_index;
  void *derivation_table;
} InvType;
/* node opcodes (+0x0a), names.json node_opcodes */
enum
{
  OP_CONST = 8,
  OP_VARIABLE = 9,
  OP_REG = 10,
  OP_SYMBOL = 12,
  OP_SYMBOL_PCREL = 13,
  OP_STACK_VALUE = 14,
  OP_NEG = 16,
  OP_COMPL = 17,
  OP_LNOT = 18,
  OP_INDIRECT = 19,
  OP_ADDRESS = 20,
  OP_CONVERT = 25,
  OP_NEG_IN_PLACE = 28,
  OP_COMPL_IN_PLACE = 29,
  OP_EXTEND_IN_PLACE = 30,
  OP_CALL = 31,
  OP_PUSH = 33,
  OP_TEST = 34,
  OP_TRANSPARENT = 40,
  OP_ARGUMENT_SEQUENCE = 48,
  OP_COMMA = 49,
  OP_COMMA_VALUE = 50,
  OP_ASSIGN = 51,
  OP_ADD_ASSIGN = 52,
  OP_SUB_ASSIGN = 53,
  OP_MUL_ASSIGN = 54,
  OP_DIV_ASSIGN = 55,
  OP_MOD_ASSIGN = 56,
  OP_CALL_VALUE = 59,
  OP_TEST_VALUE = 64,
  OP_BIT_TEST = 66,
  OP_RSHIFT_ASSIGN = 67,
  OP_LSHIFT_ASSIGN = 68,
  OP_AND_ASSIGN = 69,
  OP_XOR_ASSIGN = 70,
  OP_OR_ASSIGN = 71,
  OP_ADD = 72,
  OP_SUB = 73,
  OP_MUL = 74,
  OP_DIV = 75,
  OP_MUL_BYTES = 76,
  OP_MUL_WORDS = 77,
  OP_MOD = 80,
  OP_RSHIFT = 81,
  OP_LSHIFT = 82,
  OP_AND = 83,
  OP_XOR = 84,
  OP_OR = 85,
  OP_EQ = 86,
  OP_NE = 87,
  OP_LT = 88,
  OP_GT = 89,
  OP_LE = 90,
  OP_GE = 91,
  OP_CONDITIONAL = 96,
  OP_CONDITIONAL_VALUE = 97
};
typedef struct InvNode InvNode;
struct InvNode            /* the compiler's 48-byte expression node */
{
  InvType type;
  unsigned short flags_08;
  unsigned char opcode_0a, unknown_0b;
  unsigned int unknown_0c, unknown_10, unknown_14, unknown_18;
  unsigned int left_1c, right_20, third_24, unknown_28, unknown_2c;
};
/* A tree description (node opcode, type kind byte, register index / constant value,
   children); built into fresh compiler nodes for every check, because inst rewrites
   the node it emits (into condition codes or its left operand). */
#define INV_TREE_NODES 256
/* node kinds: the type header's kind byte, plus INV_POINTER for a pointer to that
   basic type (derivation_count 1, derivation_index -4: make_pointer_type 00486adc's
   inline form, no derivation table) */
#define INV_POINTER 0x100
/* a kind INV_TYPE | i is the compiler type registered as i (inv_inst_type_kind): a symbol's
   declared type, a function's result type */
#define INV_TYPE 0x10000
#define INV_TYPES 65536
#define INV_KIND_SET 0x40000000   /* a kind set (0044db64_inst.inv.c: inv_inst_kind_set) */
/* a kind family: every pointer kind backend_convert_expression_type retypes to the kind
   (LABEL_139 of case 256: compatible, 00489a91, and of its class): a cast's type, whose
   header a later conversion drops.  inv_inst_kind_type gives the kind's own type for it. */
#define INV_KIND_RETYPED 0x20000000
#define INV_KIND_BYTE_POINTER 0x10000000   /* with INV_KIND_RETYPED: the byte pointers only
                                              (00485be3: a pointer to kind 0) */
#define INV_KIND_ANY_BYTE 0x08000000       /* with INV_KIND_RETYPED: any byte pointer (retyped
                                              by a type copy, not LABEL_139) */
#define INV_KIND_POINTER_TO 0x04000000      /* with INV_KIND_RETYPED: make_pointer_type of the
                                              kind (00486adc: its inline form or a fresh
                                              table, compared by content) */
/* a pattern node's flags: the explicit cast's 0x100 (0043e553) not known (the node the
   cast marked was replaced): the real flags with or without it */
#define INV_FLAG_CAST_UNKNOWN 0x40000000
/* likewise the address conversion's 4 (convert_for_address) */
#define INV_FLAG_ADDRESS_UNKNOWN 0x20000000
/* a pattern node whose two children may come in either order (the replaced sum's order
   is not in the code: ADD(c, &v) and ADD(&v, c) both become one frame address) */
#define INV_FLAG_EITHER_ORDER 0x10000000
/* (the core's marks, cleared before any compiler node: a value p12_core's gen_temporaries put in the place of an opt_freq
   temporary's data register / address register) */
#define INV_FLAG_TEMP_DATA 0x08000000
#define INV_FLAG_TEMP_ADDRESS 0x04000000
#define inv_flags_unknown(pattern) \
  ((((pattern) & INV_FLAG_CAST_UNKNOWN) ? 0x100 : 0) | (((pattern) & INV_FLAG_ADDRESS_UNKNOWN) ? 4 : 0))
#define inv_flags_match(pattern, real) \
  (((pattern) & ~(INV_FLAG_CAST_UNKNOWN | INV_FLAG_ADDRESS_UNKNOWN | INV_FLAG_EITHER_ORDER | inv_flags_unknown(pattern))) == ((real) & ~inv_flags_unknown(pattern)))
#define inv_kind_family(kind) ((kind) >= 0 && ((kind) & (INV_KIND_SET | INV_KIND_RETYPED)) == INV_KIND_RETYPED)
#define INV_KIND_FAMILY_TARGET(kind) ((kind) & ~(INV_KIND_RETYPED | INV_KIND_BYTE_POINTER | INV_KIND_ANY_BYTE | INV_KIND_POINTER_TO))
/* a constant's value2 marking a value family: every value congruent to the value modulo
   2^bits (the source of a constant a conversion narrowed), without 0 when
   INV_VALUE_NONZERO is set */
#define INV_VALUE_MOD 0x4d000000
#define INV_VALUE_NONZERO 0x100
#define inv_value_family(value2) (((value2) & 0xff000000) == INV_VALUE_MOD)
/* a floating constant's kind (float, double, long double: its value2 a double's second word, no family's marker;
   switch gen_literal_double_words) */
int inv_inst_kind_floating(int kind);
#define inv_value_family_of(kind, value2) (inv_value_family(value2) && !inv_inst_kind_floating(kind))
int inv_inst_kind_set(const int *kinds, int n);
int inv_inst_kind_set_members(int kind, const int **members);
int inv_inst_kind_in(int pattern, int kind);
/* Call first in every forked check: a compiler error ends the child with _exit (the
   runtime's exit would flush the stdio buffers inherited from the compilation into the
   parent's files); output goes to /dev/null. */
void inv_inst_child_begin(void);
/* a check file's path in /dev/shm for this process (call it before forking) */
const char *inv_inst_scratch_path(const char *name);
void inv_inst_child_begin_keep(int keep);
typedef struct
{
  int opcode, kind, value, left, right;   /* left/right: node indices or -1 */
  int flags;   /* the node's flags (+0x08) where they change the code: 8 on a constant
                  marks a frame offset (printed "%-_998d(A7)" in stack-pointer mode) */
  int value2;  /* a leaf's second word (+0x20): a symbol's offset, a double's low word */
  int converted;   /* with flag 4: +0x2c, the class convert_for_address converted (6 an int
                      literal, 7 unsigned, 0x0b a pointer: a cast address + 0) */
} InvTreeNode;
typedef struct
{
  int count, root;
  InvTreeNode node[INV_TREE_NODES];
} InvTree;
int inv_inst_tree_add(InvTree *t, int opcode, int kind, int value, int left, int right);
/* symbol entries (00454d09_ccm_symbol_text.inv.c): the printed text of an entry, and
   the entries printing as `name` (without the '_'); returns how many (at most max) */
typedef struct { unsigned int address; const char *name, *type, *reg; int count, row, bytes; } InvDeviceName;   /* a device address's name
   (DEVICES rows); type: a register the header declares an lvalue of it, `(*(type *)address)`, else 0; count > 0: an array
   of count elements of type (rows of row elements: `(*(type (*)[count][row])address)`), bytes its extent; reg: a bit of
   that register (`#define SCSR_RDRF (0x40)`: reg "SCSR", address the bit's value), else 0 */
void inv_parse_operator_device_names(InvDeviceName *names, int n);   /* the final C's names; n 0: none */
int inv_parse_operator_device_names_used(void);   /* the names printed since they were set */
int inv_parse_operator_c_argument(void *node, char *out, int size);   /* an expression as a call's argument (its pointer type dropped) */
typedef struct { const char *piece, *name; } InvSymbolAlias;   /* a life piece's variable (the core's ALIAS rows) */
void inv_ccm_symbol_text_aliases(InvSymbolAlias *aliases, int n);   /* the printed names; n 0: none */
const char *inv_ccm_symbol_text_name(int entry);
int inv_ccm_symbol_text_entries(const char *name, int *entries, int max);
int inv_ccm_symbol_text_known(int p);   /* p an entry of the identifier table */
/* a copy of node n (with its flags) over new children */
int inv_inst_tree_add_like(InvTree *t, const InvTreeNode *n, int left, int right);
InvNode *inv_inst_tree_build(const InvTree *t, int index);
int inv_inst_tree_equal(const InvTree *a, int i, const InvTree *b, int j);
int inv_inst_tree_matches(const InvTree *pattern, int i, const InvTree *real, int j);
int inv_inst_tree_expand(const InvTree *t, InvTree *out, int max);
int inv_inst_node_matches_tree(const InvNode *n, const InvTree *t, int i);
unsigned int inv_inst_tree_hash(const InvTree *t, int i);   /* equal trees hash alike */
int inv_inst_tree_equivalent(const InvTree *a, int i, const InvTree *b, int j);
int inv_inst_kind_class(int kind);   /* backend_type_class of a tree kind (-1 unknown) */
int inv_inst_type_kind(const InvType *type);   /* the kind of a compiler type (registered) */
const InvType *inv_inst_kind_type(int kind);
void inv_inst_tree_text(const InvTree *t, int index, char *text, int size);
void inv_inst_tree_signature_text(const InvTree *t, int index, char *text, int size);
/* inst on the tree into lines (without the empty line that ends an emission);
   returns the line count, -1 if the compiler rejects the tree. */
int inv_inst_emit(const InvTree *tree, char (*out)[INV_LINE], int max);
/* forward checks run in parallel (INV_PARALLEL children at a time): inst on the tree, or
   codexp on the statement; count -1 when the compiler rejects it */
#define INV_PARALLEL 8
#define INV_CHECK_LINES 16
typedef struct
{
  const InvTree *tree;
  int codexp;
  int count;
  char lines[INV_CHECK_LINES][INV_LINE];
} InvCheck;
void inv_inst_check_batch(InvCheck *checks, int n);
/* candidate trees for `count` instruction lines; returns how many (at most max). */
int inv_inst(char (*lines)[INV_LINE], int count, InvTree *trees, int max);

/* Code generation of one expression statement (codexp 00421c63 -> crunch 00421eaf ->
   inst per node, temporaries in registers): the statement trees whose code is the
   given lines.  The lines are split into one-node emissions (inv_inst), executed
   symbolically on register values, and the composed statements (and their commutative
   variants) are checked by running codexp in a child process; registers that are
   leaves of a candidate (D2-D7, A2-A6) count as allocated variables (registers_taken). */
int inv_codexp_emit(const InvTree *tree, char (*out)[INV_LINE], int max);
/* Inverting inside a real compilation (inv_context_set): the forward checks run in
   children of the compiler as it is right before the statement, with its state
   untouched; otherwise leaf registers D2-D7/A2-A6 count as allocated variables.  The
   other fields record the context for reports. */
extern int inv_context_set, inv_context_taken, inv_context_frame_size, inv_context_frame_mode;
void inv_codexp_read_reuse_list(void);
unsigned int inv_find_reused_register_claimed(void);   /* (00484db6: the reused registers an emission reads, busy) */   /* the reuse list's values into inv_codexp_cached (00421c63_codexp.inv.c) */
extern unsigned int inv_context_shifted;   /* scratch registers shift_register 00447709 gave variables (00421c63_codexp.inv.c) */
extern int (__cdecl *inv_codexp_function)(void *rule, InvNode *node);
int inv_codexp(char (*lines)[INV_LINE], int count, InvTree *trees, int max);
int inv_codexp_condition(char (*lines)[INV_LINE], int count, int cc, const int *labels, InvTree *trees, int max);
extern int (__cdecl *inv_condition_function)(InvNode *node, int *labels);

/* the front end (00489c3c_backend_convert_expression_type.inv.c, 0048b28d_make_negate.inv.c):
   the sources of a widening conversion to `target`, the operands of make_negate */
int inv_backend_convert_expression_type_widening(const InvTree *b, int root, int target, InvTree *out, int max);
int inv_backend_convert_expression_type_promoted_kind(int kind);
int inv_make_negate(const InvTree *t, InvTree *out, int max);
int inv_backend_convert_expression_type_arithmetic(const InvTree *b, int root, int target, InvTree *out, int max);
int inv_backend_convert_expression_type_any(const InvTree *b, int root, int target, InvTree *out, int max);
int inv_backend_convert_expression_type_narrowed_by_operands(int opcode);   /* LABEL_95's opcodes: narrowed through their operands */
int inv_backend_convert_expression_type_arithmetic_sets(const InvTree *b, int root, int target, InvTree *out, int max);
int inv_backend_convert_expression_type_restrict_root(InvTree *t, int (*keep)(int kind, const void *context), const void *context);
int inv_make_assignment(int op, const InvTree *t, InvTree *lefts, InvTree *rights, int max);
void inv_make_binary_folded_subtree(const InvTree *t, int i, InvTree *out);
int inv_make_binary_folded_tree_copy_into(InvTree *out, const InvTree *t, int i);
int inv_make_logical_not(const InvTree *t, InvTree *out, int max);
/* the operand pairs of 0040c91a's node (unfolded), of construct_72's arithmetic + */
int inv_make_binary_folded(int opcode, const InvTree *t, InvTree *lefts, InvTree *rights, int max);
int inv_ccm1q_construct_72(const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_72_pointer_split(const InvTree *t, int split, InvTree *pointers, int maxp, int *np,
                                   InvTree *integers, int maxi, int *ni);
int inv_ccm1q_construct_73(const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_86_91(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_49_50(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_72_arithmetic_pairs(const InvTree *lefts, const InvTree *rights, int pairs, int d, InvTree *firsts, InvTree *seconds,
                         int max, int (*accept)(const InvTree *a, const InvTree *b, const void *context), const void *context);
int inv_ccm1q_construct_74(const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_75(const InvTree *t, int exact, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_80(const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_81_82(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
int inv_ccm1q_construct_83_85(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max);
/* the operands n of construct_74(n, constant c) (0040d7ed_ccm1q_construct_74.inv.c) */
int inv_ccm1q_construct_74_scale_by_constant(const InvTree *t, int c, InvTree *out, int max);
/* a MUL_WORDS 77 / MUL_BYTES 76 node's operand classes narrowed to the half width, 0 when it cannot be the parser's */
int inv_ccm1q_construct_74_half_operands(int opcode, unsigned int classes, unsigned int *left, unsigned int *right);
/* the operands decay_operand maps to t (004899a0_decay_operand.inv.c) */
int inv_decay_operand(const InvTree *t, InvTree *out, int max);
int inv_decay_operand_readable(const void *p, unsigned int size);
int inv_decay_operand_kind(const InvType *declared);   /* an array's decayed address's kind, -1 */
int inv_make_variable_node_pointer_to(const InvType *source, InvType *destination);
int inv_make_variable_node_is_pointer_to(const InvType *p, const InvType *source);
int inv_make_variable_node_natural_kinds(const InvTree *t, int i, int *out, int max);
int inv_make_indirection(const InvTree *t, InvTree *out, int max);
/* inv_bcall's arguments: per position in source order, the candidates */
#define INV_CALL_ARGUMENTS 16
#define INV_CALL_CANDIDATES 64
typedef struct
{
  int count;
  int candidates[INV_CALL_ARGUMENTS];
  InvTree argument[INV_CALL_ARGUMENTS][INV_CALL_CANDIDATES];
} InvCallArguments;
int inv_bcall(const InvTree *t, InvTree *callee, InvCallArguments *arguments);
/* inv_genblk's items of a function's code (004479d4_genblk.inv.c) */
enum
{
  INV_ITEM_LABEL, INV_ITEM_STATEMENT_LABEL, INV_ITEM_HOME, INV_ITEM_TEMPORARY, INV_ITEM_STATEMENT, INV_ITEM_CONDITION,
  INV_ITEM_JUMP, INV_ITEM_STK, INV_ITEM_SWITCH
};
typedef struct
{
  int kind;
  int first, count;   /* lines [first, first + count) */
  int label;          /* a label line's id */
  int alternative;    /* a statement that may be a folded exit's condition code instead */
} InvGenItem;
/* the registers' values known when the statement begins (crunch's reuse list, DAT_004bb8a8:
   a register still holding an earlier statement's value): set before inv_codexp, a REG
   leaf where not set; the code reads them without loading them again */
void inv_lines_register_names(char *line);
void inv_lines_register_placeholders(char *line);
/* a displacement edit undone: ccm_edit_displacement 0041ff4c's, else the assembler's folded number less it (the
   adapter's text); the new length or -1 (inverse_lines.inv.c) */
int inv_lines_scaled_product(const char *template, int region, const char *text, int length, char *out, int size);   /* "<s>*<N/s>" of an evaluated region */
int inv_lines_undo_displacement(int displacement, char *fragment, int length);   /* the names back to the stream's placeholders "&X&" */
int inv_lines_same_code(const char *a, const char *b);   /* two lines the same code as the assembler evaluates them */
/* a line emit_branch 0041fdbc printed: its condition (0..10 conditional, 11 BRA) and label (the line's own text) */
int inv_lines_branch(const char *line, int *condition, char *label);
/* the statements' flow: the next statement unless the last line jumps or leaves, a branch's target by its label */
int inv_lines_statement_flow(char (*lines)[INV_LINE], const int *first, int statements, const char (*labels)[64], int *successors);
int inv_lines_statement_lives(char (*lines)[INV_LINE], const int *first, int statements, const int *successors, unsigned int *live, unsigned int *def);
/* peep_subst_registers (00466fd7) inverted: the places a register name may come from a
   placeholder (indices: a mask), and the line with a chosen index (-1 none) per place */
/* the system C library (glibc, linked with the compiler's Linux build; its 32-bit
   headers are not installed): the string functions the inverses use */
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned int n);
char *strstr(const char *haystack, const char *needle);
int snprintf(char *out, unsigned int size, const char *format, ...);
int sscanf(const char *text, const char *format, ...);
int memcmp(const void *a, const void *b, unsigned int n);
void *memchr(const void *s, int c, unsigned int n);
void *memrchr(const void *s, int c, unsigned int n);
void *memcpy(void *to, const void *from, unsigned int n);
void *memmove(void *to, const void *from, unsigned int n);
void *memset(void *s, int c, unsigned int n);
void *malloc(unsigned int size);
void *calloc(unsigned int count, unsigned int size);
char *strrchr(const char *s, int c);
unsigned int strnlen(const char *s, unsigned int n);
/* glibc libm (linked): log-sum-exp of the peep lattice counts */
double log10(double x);
double log1p(double x);
double exp(double x);
void *realloc(void *p, unsigned int size);
void free(void *p);
char *strcpy(char *to, const char *from);
char *strncpy(char *to, const char *from, unsigned int n);
char *strcat(char *to, const char *from);
char *strncat(char *to, const char *from, unsigned int n);
char *strchr(const char *s, int c);
int strcasecmp(const char *a, const char *b);   /* (A-Z as a-z in the C locale: zero exactly when the compiler's compare_folded is) */
int strncasecmp(const char *a, const char *b, unsigned int n);
void qsort(void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
void *bsearch(const void *key, const void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
void *lfind(const void *key, const void *base, unsigned int *count, unsigned int size, int (*compare)(const void *, const void *));
void *tsearch(const void *key, void **root, int (*compare)(const void *, const void *));
void *tfind(const void *key, void *const *root, int (*compare)(const void *, const void *));
void tdestroy(void *root, void (*free_node)(void *node));
void *tdelete(const void *key, void **root, int (*compare)(const void *, const void *));
/* peep_put_stage (004825fe) inverted in closed form: the (comments, label) pairs printing
   text[0..n): no label (always), the label after the comments (their end, -1 none), the
   label first (its length in [low, high]) */
typedef struct
{
  char comments[512], label[512];
} InvPeepStage;
typedef struct
{
  int after_comments;
  int first_low, first_high;
} InvPeepStageSet;
int inv_peep_put_stage(const char *text, int n, int a2, int a3, InvPeepStageSet *set);   /* their number */
void inv_peep_stage_member(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, int k, InvPeepStage *out);
int inv_peep_stage_rank(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, const InvPeepStage *stage);
int inv_peep_stage_find(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, const InvPeepStage *stage);
/* the print of a held window (peep_abort_window, peep_emit_rewrite_prefix, peepins): a
   sequence of items parsed from the right with counts (0048212e_peep_abort_window.inv.c) */
enum { INV_WINDOW_LINE, INV_WINDOW_FIELD, INV_WINDOW_STAGE, INV_WINDOW_TEXT, INV_WINDOW_REST };
#define INV_WINDOW_ITEMS 8
#define INV_WINDOW_TEXT 2048
typedef struct
{
  int kind;
  const char *text;       /* TEXT: printed as it is */
  int newline_before;     /* STAGE: the previous item's value gives its newline before */
  int newline_after;      /* STAGE: a3 */
  int labelled;           /* STAGE: -1 any, 0 no label, 1 a label */
  int comments_least;     /* STAGE: comments of at least this length */
  int comment_lines;      /* STAGE: comments are whole comment lines (peepcmts feeds lines) */
  int statement_labels;   /* STAGE: a label is a statement label (the only ones peeplab keeps) */
  int dangling;           /* FIELD: a newline first */
  int least, max;         /* LINE: length in [least, max]; FIELD, REST: at most max */
  const double *weight;   /* REST: the readings of the rest from each start (NULL: one) */
} InvWindowItem;
typedef struct
{
  const char *text;
  int n, items, value;    /* value: the last item's value required (-1 any) */
  const double *accept;   /* the parses' ends: a weight at each position (0: the end n) */
  InvWindowItem item[INV_WINDOW_ITEMS];
  char tab_text[3][24];
  double count[INV_WINDOW_ITEMS + 1][INV_WINDOW_TEXT + 1][2];
} InvWindowParse;
typedef struct
{
  int at[INV_WINDOW_ITEMS + 1];         /* where each item begins (at[items] = n) */
  InvPeepStage stage[INV_WINDOW_ITEMS]; /* the stages' pairs (empty for the other items) */
  double weight_rank;                   /* the rank left in the end's weight (the rest's reading) */
} InvWindowMember;
void inv_peep_abort_window_item(InvWindowItem *item, int kind);   /* an item of `kind`, no constraints */
double inv_peep_abort_window_parse(InvWindowParse *parse);
void inv_peep_abort_window_member(const InvWindowParse *parse, double rank, InvWindowMember *out);
double inv_peep_abort_window_rank(const InvWindowParse *parse, const InvWindowMember *member);
/* the window texts' places in their block of ten (DAT_004b4760, 16 bytes each) */
enum { INV_TEXT_2 = 0x00, INV_TEXT_3 = 0x10, INV_TEXT_5 = 0x20, INV_TEXT_7 = 0x30, INV_TEXT_8 = 0x40, INV_TEXT_6 = 0x50, INV_TEXT_11 = 0x60,
       INV_REWRITE_11 = 0x70, INV_TEXT_20_END = 0x80, INV_REWRITE = 0x90 };
void inv_peep_tab_text(const char *texts, int place, char *out);
int inv_peep_window_stages(int state);
/* the window a parse names (its line or the prefix's label field, the stages printed) */
typedef struct
{
  int state;               /* peep_window_state */
  char line[256];
  InvPeepStage stage[3];   /* the stages, in the order printed */
  int result;              /* the last stage's value */
} InvPeepWindow;
void inv_peep_window_of(const InvWindowParse *parse, const InvWindowMember *member, int state, InvPeepWindow *out);
int inv_peep_window_places(const InvWindowParse *parse, const InvPeepWindow *window, InvWindowMember *member);
double inv_peep_window_rank(const InvWindowParse *parse, const InvPeepWindow *window);
/* peep_abort_window (0048212e), peep_emit_rewrite_prefix (00483194), peep_finish (00483484)
   inverted: the window of `state` printing a text, as a parse; their number (value: the
   call's value required, -1 any) */
double inv_peep_abort_window(const char *text, int newline_after_last, int dangling, const char *texts, int state, int value, InvWindowParse *parse);
double inv_peep_emit_rewrite_prefix(const char *text, int dangling, const char *texts, int state, int value, InvWindowParse *parse);
double inv_peep_finish(const char *text, int value, int dangling, const char *texts, int state, InvWindowParse *parse);
/* the items of those windows, to extend (peepins): their number */
int inv_peep_abort_items(int newline_after_last, int dangling, const char *texts, int state, InvWindowParse *parse);
int inv_peep_prefix_items(int dangling, const char *texts, int state, InvWindowParse *parse);
/* peeplab (00481f2c), peepcmts (004826fc), peepcmtc (00482891) inverted: per kind and
   window state before, the preimages (a parse where the window was printed) */
enum
{
  INV_PEEP_FED_STORED = 1,   /* held in the window's last stage */
  INV_PEEP_FED_LABEL_TAKEN,  /* a statement label, the stage's label taken: window printed */
  INV_PEEP_FED_NOT_LABEL,    /* not a statement label: the window printed */
  INV_PEEP_FED_NO_WINDOW,    /* no window held (state 0): nothing printed */
  INV_PEEP_FED_NONE,         /* peeplab(NULL): the window printed */
  INV_PEEP_FED_FULL          /* the stage's comments full: the window printed */
};
double inv_peeplab(const char *text, int value, int dangling, int state_after, const char *label_after, const char *texts, int kind, int state,
                   InvWindowParse *parse);
double inv_peepcmts(const char *text, int value, int dangling, int state_after, const char *comments_after, const char *texts, int kind, int state,
                    InvWindowParse *parse);
double inv_peepcmtc(const char *text, int dangling, int state_after, const char *comments_after, const char *texts, int kind, int state,
                    InvWindowParse *parse);
/* peepins (00482a3a) inverted: its branches for a text and the state after, each a parse */
enum { INV_PEEPINS_MOVE = 1, INV_PEEPINS_DBF, INV_PEEPINS_TST_L, INV_PEEPINS_COPY_BACK, INV_PEEPINS_PRINTED, INV_PEEPINS_OPENED };
typedef struct
{
  int kind, state;           /* the branch, peep_window_state before */
  int line_length;           /* an opening's own-kind window: its line's length, else -1 */
  int dangling;              /* peep_label_dangling before */
  char texts[160];           /* the ten window texts before (DAT_004b4760 .. 004b47ff) */
} InvPeepInsCase;
typedef struct
{
  int state;                 /* peep_window_state before */
  char line[256];            /* the line (head_unknown: only its instruction) */
  int instruction_at;        /* the instruction = line + instruction_at (-1: not read) */
  int head_unknown;
  int printed_window;        /* 0 none, 1 the window printed, 2 the rewrite prefix */
  InvPeepWindow window;      /* that window (the TST.L rewrite: stage 11 as stage[1]) */
  int internal_label;        /* the BEQ rewrite's new internal label (the counter before), -1 */
  int dangling_after;        /* peep_label_dangling after */
  char texts[160];           /* the window texts before */
} InvPeepIns;
int inv_peepins_cases(const char *text, int dangling, int state_after, InvPeepInsCase *cases, int max);
double inv_peepins_parse(const char *text, int dangling, int state_after, const InvPeepInsCase *c, InvWindowParse *parse);
void inv_peepins_member(const char *text, int state_after, const InvPeepInsCase *c, const InvWindowParse *parse, double rank, InvPeepIns *out);
int inv_peepins_opens(const char *instruction);
int inv_peepins_takes(int state, const char *line, const char *instruction, const char *texts);
void inv_peepins_patch(int kind, const char *instruction, char *texts);
double inv_peepins_rank(const char *text, int state_after, const InvPeepInsCase *c, const InvWindowParse *parse, const InvPeepIns *ins);
int inv_put_label_line(const char *text, char *name);
int inv_gensym(const char *text, unsigned int *number);
int inv_ccm_new_internal_name_id(int id, int *counter_before, int *counter_after);
int inv_put_internal_label_line(const char *text, unsigned int *number);
/* put_label (00454b94), peep_flush_pending_label (00466f53), peep_flush_pending_text
   (00466f95) inverted: the name / the buffer from the text printed */
int inv_put_label(const char *text, char *name);
int inv_peep_flush_pending_label(const char *text, char *pending);
int inv_peep_flush_pending_text(const char *text, char *pending);
/* peep_put_label_field (004833eb) inverted: the field from the text and the dangling flag */
int inv_peep_put_label_field(const char *text, int dangling, char *field);
/* is_statement_label (00467187) inverted: the label of a statement number; a label's number */
int inv_is_statement_label(int digit, unsigned int number, char *out);
int inv_statement_label_number(const char *text, int n, int *digit);
int inv_peep_subst_registers_sites(const char *text, int *at, int *length, unsigned int *indices, int max);
void inv_peep_subst_registers_apply(const char *text, const int *at, const int *length, const int *chosen, int count, char *out);
/* ccm_edit_displacement (0041ff4c) modelled and inverted (0044db64_inst.inv.c) */
const char *inv_inst_edit_displacement(const char *text, int edit, char *out);
const char *inv_inst_unedit_displacement(const char *text, int edit, char *out);   /* "&X&" placeholders as register names (inverse_lines.inv.c) */
extern InvTree inv_codexp_cached[24];
extern int inv_codexp_cached_set[24];
int inv_genblk(char (*lines)[INV_LINE], int n, InvGenItem *items, int max);
int inv_replace_common_subexpression_trees(InvTree *trees, int *ids, int count, int (*fresh_temporary)(int entry));
int inv_replace_common_subexpression_generate(InvTree *trees, int *ids, int count);   /* the core's segment: the temporaries
                                                    read twice or more put back (0047699e) */
int inv_split_calls(InvTree *trees, int count);
int inv_split_calls_ids(InvTree *trees, int *ids, int count);   /* the same, each tree's statement number moved with it */
/* the codexp emissions of one source statement's lines (00459663_split_calls.inv.c): their ends and roles */
enum { INV_EMISSION_PLAIN, INV_EMISSION_ARGUMENT, INV_EMISSION_CALL, INV_EMISSION_CALL_ARGUMENT, INV_EMISSION_TEMPORARY, INV_EMISSION_CONDITION };
int inv_split_calls_emissions(char (*lines)[INV_LINE], int n, unsigned int declared, int condition, int *ends, int *roles, int max);
unsigned int inv_split_calls_subexpression_register(char (*lines)[INV_LINE], int n, unsigned int declared, int k);   /* (a common subexpression's temporary register an emission ending at k assigns) */
extern unsigned int inv_split_calls_shifted;   /* the scratch registers shift_register gave a saved binding (the caller's) */
extern unsigned int inv_split_calls_temporary_webs;   /* the registers whose web the statement defines the owners found no variable's (the caller's) */
extern unsigned int inv_split_calls_bindings;   /* the registers a binding (a variable's, opt_freq's temporary) holds past the
                                                   statement (the caller's: the lives) */
unsigned int inv_split_calls_shifted_registers(char (*lines)[INV_LINE], int n, unsigned int declared);
int inv_split_calls_shifting(char (*lines)[INV_LINE], int n);   /* dofunc may shift: no call, no RTE */
int inv_split_calls_line_registers(const char *line, unsigned int *read, unsigned int *written, unsigned int *read_parts,
                                   unsigned int *written_parts, int *address_load, int *call);   /* a line's registers (line_effect's) */
int inv_split_calls_push_halves(char (*lines)[INV_LINE], int k);   /* lines k, k + 1 one push's halves (a double's) */
int inv_split_calls_line_push(const char *line);   /* the bytes a line pushes (a PUSH rule's MOVE / CLR / PEA), 0 none */
/* the owners of the registers several declarations name (00402c7f_alloc_register_binding.inv.c, P12_OWNERS) */
#define INV_OWNER_LINES 4096
#define INV_OWNER_STATEMENTS 1024
#define INV_OWNER_WEBS 1024
#define INV_OWNER_VARIABLES 128
typedef struct
{
  const char *name;
  int size;          /* its type's bytes */
  int parameter;     /* a register parameter (repl_param's entry) */
  int declared;      /* its declaration's order */
  int kind;          /* its declared type's kind (inv_inst_type_kind), -1 unknown */
  int source;        /* the variable whose piece this record is (SDS debug records's repeated name: the core's ALIAS rows), -1 none */
} InvOwnerVariable;
typedef struct
{
  int lines;
  char (*line)[INV_LINE];          /* every statement's lines, in order */
  int statements;
  const int *first;                /* statement s: its lines first[s] .. first[s + 1] - 1 */
  const int *successors;           /* statement s: successors[2 s], [2 s + 1] (-1 none) */
  int variables;
  const InvOwnerVariable *variable;
  int candidates[16][32], counts[16];   /* register r: a candidate (variable index) per record */
  unsigned int registers;          /* the registers declared variables live in */
  int forced;                      /* rule 6's choices given (the allocation's order read back: the core's P12_OWNER_CHOICES) */
  int forced_register[64], forced_line[64], forced_variable[64];   /* (a tie's register, its web's first line, the owner) */
  const int *copy_of;              /* line g: the first line copied from the same row (opt_tail's tail taken back), -1 none;
                                      0: no copies */
  int records_open;                /* the lossy reading RECORDS_OPEN: a record may own no web the code shows (rule 5 off) */
  const int *source_line;          /* statement s: the source line of the SDS debug records `.mark` its first line has, -1 none (0: no
                                      marks given) */
} InvOwnerInput;
typedef struct
{
  int webs;
  int web_register[INV_OWNER_WEBS], web_first[INV_OWNER_WEBS], web_last[INV_OWNER_WEBS];
  int web_owner[INV_OWNER_WEBS];   /* a variable, -2 a temporary (no variable), -1 undecided */
  int web_rule[INV_OWNER_WEBS], web_entry[INV_OWNER_WEBS], web_temporary[INV_OWNER_WEBS], web_size[INV_OWNER_WEBS], web_conflict[INV_OWNER_WEBS];
  int *def_web, *use_web;          /* lines x 16: the web a line writes / reads, -1 none (the caller's arrays) */
  unsigned int registers_added;    /* the registers of webs no record names given a variable (rule 10, fold_constants') */
  int ambiguities, tiebreaks, rule5, choices;
  char log[65536];
} InvOwnerResult;
unsigned int inv_alloc_register_binding_declared(char (*lines)[INV_LINE], int n, unsigned int registers);   /* rule 9: D0
                                                    aside in a function that cannot shift (unreferenced variables') */
int inv_alloc_register_binding_owners(const InvOwnerInput *in, InvOwnerResult *out);
unsigned int inv_alloc_register_binding_variable_registers(const InvOwnerInput *in, const InvOwnerResult *out, int s);   /* (the webs' variables' registers at s) */
/* the webs of a temporary-area slot several records share (00401cb0_opt_freq.inv.c, opt_freq at 205-228): per statement
   the record whose web it reads or writes (-1 none); the webs counted */
int inv_opt_freq_frame_webs(const InvOwnerInput *in, int offset, int size, int records, int *owner);
int inv_opt_freq_frame_webs_wanted(const int *offset, const int *size, const int *records, int n, int k);   /* (the slots whose records need their webs) */
int inv_opt_freq_frame_scopes(const InvOwnerInput *in, int n, const int *offset, const int *size, int *first, int *last, char *active);   /* (block-scoped locals over overlapping frame homes: their statements) */
/* scrub_expressions inverted (00468dff_scrub_expressions.inv.c): the auto-increment marks back into v += c */
int inv_scrub_expressions_trees(const InvTree *trees, int count, InvTree *out, int max);
/* the homes at a statement after opt_freq (00404ec3_repl_auto.inv.c): the variable entry
   each register homes, the frame homes, the registers holding a temporary load's value */
#define INV_HOME_FRAMES 256
typedef struct
{
  int reg[16];
  int frames, frame_entry[INV_HOME_FRAMES], frame_offset[INV_HOME_FRAMES], frame_size[INV_HOME_FRAMES];
  int temp[16];
  InvTree temp_value[16];
  int slots, slot_offset[INV_HOME_FRAMES], slot_temporary[INV_HOME_FRAMES], next_temporary;
  int reg_temporary[16];          /* a front-end temporary a register holds (no home note) */
  int temp_stamp[16], reg_temporary_stamp[16], stamp;   /* the register's latest writer */
} InvHomes;
#define INV_TEMPORARY 0x7e000000   /* an anonymous front-end temporary's entry: | its id */
void inv_repl_auto_homes_clear(InvHomes *h);
void inv_repl_auto_homes_note(InvHomes *h, int note_class, int value, int entry);
int inv_repl_auto_homes_has(const InvHomes *h, int entry);
void inv_repl_auto_homes_temporary(InvHomes *h, int r, const InvTree *loaded);
int inv_repl_auto(const InvTree *after, InvHomes *h, InvTree *before);
int inv_repl_auto_homes_frame(const InvHomes *h, int offset, int *entry, int *into);   /* the frame home over an offset */
extern const InvHomes *inv_split_calls_homes;   /* the core's homes: an indexed address's register object (split_calls' halves) */
/* the front end's blocks as statement() builds them (00411a57_statement.inv.c): each
   block's items in order (labels by class and symbol, expression actions by tree,
   other actions by kind; the block tail 23 left out) and its exit (kind, target block,
   exit tree, the labelled jump's label, a switch's case table); trees and symbols are
   identities (the compiler's pointers) */
#define INV_FLOW_BLOCKS 2048
#define INV_FLOW_ITEMS 16384
#define INV_FLOW_CASES 2048
enum { INV_IT_LABEL = 1, INV_IT_EXPR, INV_IT_ACTION };
typedef struct
{
  int kind, value, ident, block;   /* LABEL: value its class, ident the symbol; EXPR: ident the tree; ACTION: value its kind */
  int line;                        /* the source line: a label's (+18, the token position when it was
                                      made), an expression action's (+0x2c); 0 unknown */
  int tree;                        /* the chain's (InvChain): an action's tree (kinds 1-3) in the pool, -1 none */
  int statement;                   /* the chain's: the statement index (event) the action is at (repl_actions') */
  int note_class, note_value;      /* the chain's: a home note's (action 10: class +0x18, value +0x1c; ident its name) */
  int alternatives;                /* the chain's: trees tree .. tree + alternatives - 1 (the code's readings), 0 or 1 one */
} InvFlowItem;
#define INV_JUMP_LABELS 8
typedef struct
{
  int exit, target, tree, jump_label;
  int case_first, cases;           /* a switch's (value, block) entries in the flow's case arrays */
  int flags;                       /* the model's: 8 has code or closed */
  int block_flags, preds;          /* the block's +0x04 flags and +0x08 predecessor count (the real flow's) */
  int jump_labels, jump_label_list[INV_JUMP_LABELS];   /* a jump's label list (+0x2c), in order */
  int default_target;              /* a switch's default (+0x28) */
  int tree_negated;                /* the fold model's: the exit tree is make_logical_not of `tree` (a new node) */
  int tree_lnot;                   /* an LNOT root's +0x24 when the flow was taken (-1: not an LNOT) */
  int exit_tree;                   /* the chain's: the exit tree in the pool, -1 none */
} InvFlowBlock;
typedef struct
{
  int nblocks, nitems, ncases;
  InvFlowBlock block[INV_FLOW_BLOCKS];
  InvFlowItem item[INV_FLOW_ITEMS];
  int case_value[INV_FLOW_CASES], case_block[INV_FLOW_CASES];
} InvFlow;
/* the statements (the inverse's result) */
enum
{
  INV_ST_FUNCTION = 1, INV_ST_COMPOUND, INV_ST_EMPTY, INV_ST_EXPR, INV_ST_IF, INV_ST_WHILE, INV_ST_DO, INV_ST_FOR, INV_ST_SWITCH,
  INV_ST_CASE, INV_ST_DEFAULT, INV_ST_BREAK, INV_ST_CONTINUE, INV_ST_GOTO, INV_ST_LABEL, INV_ST_RETURN, INV_ST_ASM, INV_ST_DECL,
  INV_ST_CONDITION,        /* a condition bb_ebcc branches on: its hoisted items, the exit tree (ident[0]) */
  INV_ST_CHOICE            /* a condition l ? r : t (bb_ebcc of 96/97): ident[0..2] the conditions l, r, t */
};
#define INV_STMTS 8192
#define INV_STMT_IDENTS 12
typedef struct
{
  int kind, child, next;           /* children: a list through next */
  int child2;                      /* a second list (if: else; for: none) */
  int ident[INV_STMT_IDENTS];      /* the construct's trees and label symbols (by kind) */
  int item_first, items;           /* an expression statement's or a declaration's items (EXPR/ACTION) in the flow */
  int item2_first, items2;         /* a for loop's increment */
  int value;                       /* flags (a constant condition, a falling then-part, ...) */
} InvStmt;
typedef struct
{
  int count;
  InvStmt stmt[INV_STMTS];
} InvStmts;
int inv_statement_list(const InvFlow *flow, InvStmts *out, char *why, int why_size);
/* the same on a folded flow (after remove_tail_recursion and fold_branches) */
int inv_statement_list_folded(const InvFlow *flow, InvStmts *out, char *why, int why_size);
const InvFlow *inv_statement_list_folded_flow(void);   /* the flow its statements' items index */
/* an expression statement's value flag: its items are another statement's (opt_tail's
   redirected tail read back: the copy the tail kept) */
#define INV_STMT_SHARED_ITEMS 0x1000
int inv_statement_list_text(const InvStmts *s, int root, char *out, int size);   /* C-like text of a parse */
/* the parser inverted (00440cf0_parse_operator.inv.c): a tree's C text; a function's
   statements as C (`declarations` put first in its body) */
int inv_parse_operator_c_expression(void *node, char *out, int size);
char *inv_parse_operator_c_layout_mark(const char *row);
char *inv_parse_operator_c_layout(const char *row, int width);
int inv_parse_operator_c_condition(void *node, char *out, int size);   /* a condition's tree as C, its root a truth */
int inv_parse_operator_c_statement(void *node, char *out, int size);   /* (an expression statement: v += 1 printed v++) */
int inv_parse_operator_c_return_value(void *node, char *out, int size);   /* (a return's value: its pointee when returned in
                                                                         memory, statement 00411a57 1118-1120) */
int inv_parse_operator_c_type(const InvType *type, const char *declarator, char *out, int size);   /* a type as C text */
int inv_parse_operator_c_function(const InvStmts *s, int root, const InvFlow *flow, const char *declarations, char *out, int size);
int inv_parse_operator_c_typed_at(const InvType *type, int offset, const InvType *want);   /* an access the front end types as want without a cast */
int inv_parse_operator_c_scalar_at(const InvType *type, int offset, int size, InvType *out);   /* the scalar an access reads there */
int inv_parse_operator_member_type_at(const InvType *type, int offset, InvType *member);   /* the member starting there */
int inv_statement_list_emit(const InvStmts *s, int root, const InvFlow *source, InvFlow *out);
int inv_statement_flow_equal(const InvFlow *a, const InvFlow *b, char *why, int why_size);
int inv_statement_flow_equal_expressions(const InvFlow *a, const InvFlow *b, char *why, int why_size);   /* expressions by same_expression */
/* fold_branches (00441788_fold_branches.inv.c): the forward model on a flow; the block
   numbers of the result in the flow's order */
int inv_fold_branches_model(const InvFlow *before, InvFlow *after, int a2, int a3, int *rules);
void inv_fold_branches_tail_model(InvFlow *f, int exit_block);
int inv_fold_branches_late_fold(const InvFlow *after, InvFlow *before);   /* analyze_flow's fold_branches(1, x) on the corpus' cases */
int inv_rebuild_items(InvFlow *f);   /* its nops back to removed actions (the chain: after inv_opt_freq) */
int inv_fold_branches_late_split(InvFlow *f);      /* its rule 0x10000 split back (the chain: after inv_fold_complex_chain) */
/* The chain (inverse_chain.inv.c): a function between the passes' inverses, its blocks
   and actions as a flow whose actions and exits hold tree descriptions in a pool; the
   inverses of the middle passes on it, newest first:
     inv_opt_freq          repl_actions / repl_local / repl_param / the lifetime notes
     inv_rebuild_items     (on c->flow) the late fold_branches' rebuild_items
     inv_scrub_expressions_chain       scrub_expressions' auto-increment marks
     inv_fold_complex_chain  fold_expressions' folded definitions
     inv_fold_branches_late_split        (on c->flow) analyze_flow's fold_branches(1, 0) rule 0x10000
     inv_fold_expressions_entry_conditions_chain  fold_expressions' folds of the loop entries' conditions
     inv_split_calls_chain split_calls' argument splits
   then inv_chain_nodes builds the trees into compiler nodes (the idents the statement
   reader and the C printer take). */
#define INV_CHAIN_TREES 16384   /* a pool's capacity (its owner allocates it) */
typedef struct
{
  InvFlow flow;
  int ntrees, capacity;
  InvTree *tree;
} InvChain;
int inv_chain_add(InvChain *c, const InvTree *t);       /* t into the pool: its index, -1 full */
InvTree *inv_chain_trees(unsigned int n);   /* a large working set of trees on the heap, once (zeroed; inverse_chain.inv.c) */
void inv_chain_remove(InvChain *c, int item);           /* an action out of the flow */
int inv_chain_insert(InvChain *c, int item, const InvFlowItem *x);   /* an action before `item`: its index */
int inv_opt_freq(InvChain *c, int *trees, int *undone);   /* 0 when an action is outside the model */
int inv_scrub_expressions_chain(InvChain *c);
int inv_fold_complex_chain(InvChain *c);
int inv_fold_expressions_entry_conditions_chain(InvChain *c);
int inv_split_calls_chain(InvChain *c);
int inv_chain_nodes(InvChain *c);   /* the trees outside the model left without nodes */
void inv_chain_choose(InvTree *t);   /* choose's kinds, flags and values by the declared types on one tree */
InvNode *inv_inst_tree_nodes(const InvTree *t);   /* t as compiler nodes that stay (0044db64_inst.inv.c) */
int inv_inst_tree_of_node(InvNode *n, InvTree *t, int *index, int *reason);   /* a compiler node as a tree (0044db64_inst.inv.c) */
extern int inv_inst_tree_of_node_keep_flag4, inv_inst_tree_of_node_exact_types, inv_inst_tree_of_node_virtual;
extern int inv_inst_tree_of_node_represented, inv_inst_tree_of_node_derived_class[32];
int inv_inst_pointee_kind(int kind);   /* the kind a pointer kind points to, -1 (0044db64_inst.inv.c) */
/* fold_complex (004431f6_fold_expressions.inv.c): a block exit carrying a folded
   definition statement back into the definition and the exit */
int inv_fold_complex(const InvTree *exit, int exit_kind, InvTree *definition, InvTree *unfolded_exit);
int inv_fold_last_generate(const InvTree *definition, int branch_equal, InvTree *exit);   /* the exit of a folded last definition (00444704_fold_last.inv.c) */
int inv_make_address_of(const InvTree *t, InvTree *out, int max);
int inv_make_address_of_function(const InvTree *t, InvTree *out, int max);
int inv_make_unary_plus(const InvTree *t, InvTree *out, int max);
int inv_make_complement(const InvTree *t, InvTree *out, int max);
int inv_make_increment(const InvTree *t, int up, InvTree *out, int max);


/* The inst layer's leaves.  A preimage over integers: the listed values (ascending), or
   with `except` every integer but them; inv_ccm_is_address_register_id_value_set_has looks one up (bsearch). */
#define INV_VALUES 40
typedef struct
{
  int except, count;
  int value[INV_VALUES];
} InvValueSet;
int inv_ccm_is_address_register_id_value_set_has(const InvValueSet *set, int value);   /* 00471155_ccm_is_address_register_id.inv.c */
void inv_ccm_is_address_register_id(int value, InvValueSet *ids);
void inv_ccm_frame_offset_fit_allowed(int value, InvValueSet *modes);   /* (frame_pointer_mode as it is) */
void inv_class_size_bytes(int size, InvValueSet *classes);
void inv_integer_class_of_size(int integer_class, InvValueSet *sizes);   /* (the type widths as they are) */
void inv_unset_or_equal(int left_value, int value, InvValueSet *right_values);
/* integer_type_of_size: the header's signedness and the sizes [*low, *high] (empty when
   low > high) giving it; 0 when the header is none of the eight */
int inv_integer_type_of_size(const void *header, int *signed_requested, int *low, int *high);
/* bit masks: a preimage is the words w with (w & *care) == *bits (or, where said, the rest) */
unsigned int inv_fits_unsigned(int width);   /* the bits the numbers accepted lie in */
void inv_constant_fits_width(int width, int *low, int *high);
int inv_fold_to_width(unsigned int folded, int bit_width, int signed_requested, unsigned int *low_bits);
int inv_descriptor_argument_count(unsigned int count, unsigned int *care, unsigned int *bits);
void inv_descriptor_count_applies(unsigned int *care, unsigned int *bits);   /* the words giving 0 */
void inv_nonzero(unsigned int care[2], unsigned int bits[2]);   /* the two words giving 0 (+0, -0) */
void inv_negate_fp(const unsigned int *negated, unsigned int *operand);
/* type header predicates: a header's class is kind_qualifiers & 15, plus 16 when it has
   derivations; the headers giving 1 are those whose class bit is in the mask */
unsigned int inv_header_is_void(void);
unsigned int inv_header_is_bit_field(void);
unsigned int inv_ccm_header_is_floating(void);
unsigned int inv_ccm_header_is_integer(void);   /* (integer_kinds as it is) */
/* ccm_header_base_step: the source of a destination header, its index in
   [*index_low, *index_high]; 0 when no source gives it */
int inv_ccm_header_base_step(const InvType *destination, InvType *source, int *index_low, int *index_high);
/* derivation_entry_count: the derivation counts giving `entries` for a kind and an index
   sign, ascending; their number (0..2) */
int inv_derivation_entry_count(int entries, int kind_qualifiers, int index_negative, int counts[2]);

/* batch 2: rule tables and lists */
int inv_rule_mode_tables_a(void);   /* the mode's class from the rule table pointers: 1 nonzero, 0, -1 none */
int inv_rule_mode_tables_b(void);
int inv_rule_mode_tables_c(void);
int inv_rule_mode_tables_d(void);
int inv_rule_mode_tables_e(void);
void inv_backend_select_result_rule(const void *rule, int requires_nonregister_path, InvValueSet *classes);
void inv_backend_select_arm_result_rule(const void *rule, int requires_nonregister_path, InvValueSet *classes);
int inv_tmpneeds(const void *table, int selectors[2]);   /* (the special table mode as it is) */
typedef struct InvSpillRecord
{
  struct InvSpillRecord *next, *previous;
  int before_position, after_position, stack_offset, stack_delta;
} InvSpillRecord;
int inv_spill_record_set(const InvSpillRecord *record, int *before_position, int *after_position, int *stack_offset, int *stack_delta);
int inv_spill_list_push(const InvSpillRecord *record, InvSpillRecord **head);   /* pops it: 1, or 0 */
int inv_spill_list_unlink(InvSpillRecord *record, InvSpillRecord **head);       /* links it back: 1, or 0 */
int inv_reuse_entry_free(void *entry);                                          /* takes it off the free list: 1, or 0 */
int inv_release_counted_block(int block_size);                                  /* allocated_bytes back: its value */
/* printed numbers, labels, directives, branches: the characters read, or -1 */
int inv_hex_byte_text(const char *text, unsigned int *number);
int inv_print_hex_word(const char *text, unsigned int *number);
int inv_put_number(const char *text, unsigned int *number);
int inv_put_internal_label(const char *text, unsigned int *number);
int inv_put_data_directive(const char *text, int *size);
int inv_emit_branch(const char *text, int *condition, char *label);
unsigned int strspn(const char *s, const char *accept);
int open(const char *path, int flags, ...);                      /* (glibc: a file's bytes, pread) */
int pread(int fd, void *buffer, unsigned int size, long offset);
int close(int fd);
unsigned int strcspn(const char *s, const char *reject);
unsigned long strtoul(const char *s, char **end, int base);
unsigned long long strtoull(const char *s, char **end, int base);
long strtol(const char *s, char **end, int base);
char *strpbrk(const char *s, const char *accept);
int isalnum(int c);                                             /* (glibc's character classes) */
int isxdigit(int c);
/* glibc's hash tables, a table per user (hcreate_r / hsearch_r; the layouts of glibc's ENTRY and struct
   hsearch_data, the actions FIND 0 and ENTER 1) */
typedef struct { char *key; void *data; } InvHashEntry;
typedef struct { void *table; unsigned int size, filled; } InvHashTable;
int hcreate_r(unsigned int count, InvHashTable *table);
int hsearch_r(InvHashEntry item, int action, InvHashEntry **found, InvHashTable *table);
void hdestroy_r(InvHashTable *table);
char *strdup(const char *s);

/* batch 3: registers, rule lists, copies, label ids, drop regions */
void inv_is_single_bit_in(int low_width, int high_width, int value, InvValueSet *candidates);
int inv_ccm_release_register(unsigned int kept_mask, unsigned int *free_bits, InvValueSet *registers);
int inv_ccm_any_register_rule_free(void **records, unsigned int *masks, int max);
int inv_ccm_any_register_rule_free_holds(const unsigned int *masks, int n, unsigned int used);
void inv_ccm_is_temporary_register_node(InvValueSet *registers);   /* (REG nodes; registers_taken as it is) */
void inv_copy_words48(const unsigned int *destination, unsigned int *read);
void inv_copy_derivations(const void *destination, int entry_count, void *read);
unsigned int inv_copy_words8(const unsigned int *destination, unsigned int *read);
unsigned int inv_allocate_rule_register(int chosen, int wanted, int *taken_before);   /* the type classes (bits) */
unsigned int inv_rule_register_supports(int wanted);                                 /* the type classes giving 1 */
int inv_descriptor_class_code(int code, int *bit0, int *bit1, int *no_count);
void inv_get_state(int value);
void inv_is_direct_operand_opcode(int value, InvValueSet *opcodes);
int inv_jump_pair_first_label(int id);    /* the ways: bit 0 the pair had it, bit 1 made now */
int inv_jump_pair_second_label(int id);
int inv_begin_drop_region(const char *text);
int inv_end_drop_region(const char *text);
int inv_keep_drop_region(char *stream, int length, int before_position, int after_position);
int inv_keep_drop_region_places(const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max);

/* batch 4: walkers, their callbacks, derivations, conversions, conditions */
typedef struct
{
  int n, width;
  const signed char *opcodes;
  double *count;   /* log10 parses from (position, open slots) */
} InvPreorder;
int inv_ccm_walk_tree_preorder_arity(int opcode);
double inv_ccm_walk_tree_preorder(const signed char *opcodes, int n, InvPreorder *p);
int inv_ccm_walk_tree_preorder_member(const InvPreorder *p, int (*choose)(void *ctx, double fill, double null_slot), void *ctx, int *parent, int *slot);
int inv_ccm_walk_tree_preorder_holds(const InvPreorder *p, const int *parent, const int *slot);
void inv_ccm_walk_tree_preorder_free(InvPreorder *p);
int inv_count_node_callback(void);
int inv_find_register_node_callback(const InvNode *node);          /* ways: 2 set by it (before any), 1 left, 0 none */
int inv_register_operand_in_mask_callback(const InvNode *node);
int inv_flagged_node_callback(const InvNode *node, int *count_before);
int inv_opcode_present_callback(const InvNode *node);
int inv_set_derivation_at(const InvType *header, int entry, int *kind, int *payload);
int inv_set_derivation(const InvType *header, int entry, int *table_kind, int *table_payload, int *inline_kind);   /* ways */
int inv_ccm_derivation_kind(InvType *header, int kind);
void inv_ccm_function_descriptor(InvType *header, unsigned int value);
void inv_ccm_header_mode_word(InvType *header, unsigned int value);
void inv_register_class_conversion(int first, int value, InvValueSet *seconds);
void inv_binary_float_conversion(int opcode, int left_class, int value, InvValueSet *right_classes);
void inv_unary_float_conversion(int opcode, int value, InvValueSet *classes);
int inv_condition_rule_list(const void *list, int *low, int *high);
int inv_backend_lower_condition_selector(int result, int *condition_code, unsigned int *classes);
int inv_chkalias(int first, int value, InvValueSet *seconds);
int inv_ccm_copy_backward(const char *destination, char *read, int max);
const char *inv_ccm_find_char_backward(const char *at, char wanted);
int inv_identifier_hash(int value, unsigned short *sums, int max);
int inv_identifier_hash_member(unsigned int sum, char *name);

/* batch 5: soft float, 64-bit words, powers */
typedef struct
{
  unsigned int hi, lo;
  short exponent;
  unsigned short reserved;
  unsigned int flags;   /* bit 0 sign, bit 1 infinity, bits 2..3 the NaN kind */
} InvRecord16;
typedef struct
{
  unsigned int flags_care, flags_bits, hi_care, hi_bits, lo_care, lo_bits;
  int exponent_low, exponent_high, nonzero;
} InvEncodeFamily;
typedef struct
{
  unsigned int high, low, high_free, low_free;   /* the words before; the bits free */
} InvWordPair;
int inv_power_of_two(int *low, int *high);   /* 1: the numbers [low, high]; 2: all but 1..2^30 */
unsigned int inv_warning_class_enabled(void);
int inv_warning_class_enabled_first_byte(unsigned int mask, int value, int byte);
int inv_vfree(const unsigned char *space, unsigned int *addresses);
int inv_ccm_decode_fp(const InvRecord16 *record, unsigned int *words);
int inv_ccm1q_decode_scalar(const InvRecord16 *record, unsigned int *word);
int inv_ccm1q_encode_pair(const unsigned int *words, InvEncodeFamily *families);   /* their number (up to 8) */
int inv_ccm1q_encode_scalar(unsigned int word, InvEncodeFamily *families);
int inv_ccm1q_encode_pair_family_holds(const InvEncodeFamily *f, const InvRecord16 *record);
int inv_sds_shift(unsigned int high_after, unsigned int low_after, int count, int fill, int value, InvWordPair *before);
int inv_sds_shift_left(unsigned int high_after, unsigned int low_after, int count, unsigned int fill, int value, InvWordPair *before);
int inv_add64(unsigned int high_after, unsigned int low_after, unsigned int addend_high, unsigned int addend_low, int value, unsigned int *high, unsigned int *low);
int inv_add32_carry(unsigned int sum_after, unsigned int addend, int value, unsigned int *sum);
int inv_multiply32(unsigned int product_high, unsigned int product_low, unsigned int other_factor, unsigned int *factor);
int inv_leading_zero_count(int zeros, unsigned int *low, unsigned int *high, int *with_zero);
long long inv_ccm_compare_fp_order_key(const unsigned int *words, int *nan);
int inv_ccm_compare_fp(const unsigned int *b, int value, long long *low, long long *high);   /* up to 4 key intervals; -1 all, -2 the NaNs */

/* batch 6: compositions of the leaves */
int inv_fold_pointer_constant(unsigned int folded, int source_type_class, int target_size, unsigned int *low_bits, unsigned int *care);
int inv_fold_constant_to_pointer_class(unsigned int folded, int target_type_class, unsigned int *low_bits);
int inv_ccm_count_tree_nodes(int count);
int inv_find_register_node(InvNode *tree, const InvNode *result, InvValueSet *wanted);
unsigned int inv_tree_uses_register_mask(InvNode *tree);   /* the registers (bits) giving 1 */
int inv_count_flagged_nodes(InvNode *tree, int count, const InvNode *first, unsigned short *forbidden, unsigned short *first_flags, unsigned short *later, int max);
int inv_count_flagged_nodes_holds(unsigned short mask, int count, unsigned short forbidden, unsigned short first_flags, const unsigned short *later, int n);
int inv_tree_has_opcode(InvNode *tree, int value, InvValueSet *opcodes);
int inv_ccm_release_node_register(unsigned int kept_mask, unsigned int *free_bits, InvValueSet *registers);
void inv_derivation_has_kind8(int value, unsigned int *care, unsigned int *bits);
void inv_derivation_has_kind16(int value, unsigned int *care, unsigned int *bits);
int inv_emit_jump_to_label(const char *text, int section_before, int *condition, char *label, int *splits, int max);
void inv_warning_enabled(const unsigned char *message, int value, InvValueSet *forced);
int inv_hex_text_slot_a(const char *text, unsigned int *number);
int inv_hex_text_slot_b(const char *text, unsigned int *number);
int inv_hex_text_slot_c(const char *text, unsigned int *number);
int inv_backend_end_saved_codegen_context(const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max);
int inv_rule_mode_tables_front(void);
int inv_rule_mode_tables_back(void);
int inv_select_rule_mode_tables(void);
int inv_set_rule_mode(int value, int *mode, int *mode_before);

/* batch 7: reuse lists, alias classes, type header shapes and codes, 64-bit normalization */
typedef struct
{
  int derived;                 /* -1 any, 0 no derivations, 1 derivations */
  int kind_care, kind_bits;    /* ccm_derivation_kind & care == bits (or == bits when kind_equal) */
  int kind_equal;
  unsigned int base_kinds;     /* bits of kind_qualifiers & 15 */
  int qualifier_care, qualifier_bits;
  int kind1_zero;              /* derivation_kind_at(h, 1) == 0 */
  int descriptor_flag2;        /* -1 any, else the function descriptor's flag 2 */
  int self_pointer;            /* the header itself a pointer (kind bit 4), before the steps */
  int steps, strip_arrays;     /* the shape holds for the header after that many base steps, then past arrays (kind 3) */
  int kind_not;                /* a derivation kind excluded (-1 none) */
} InvHeaderShape;
typedef struct
{
  int low, high, unsigned_bit;   /* a bit field width range and its unsigned bit (-1 any) */
} InvFieldWidths;
int inv_reuse_list_push(void **head, void **entry);
int inv_reuse_list_remove(void **head, void **entry);
void inv_alias_class_merge(int first_class, int value, InvValueSet *seconds);
int inv_derivation_kind_at(InvType *header, int depth, int kind);
void inv_header_is_pointer_shape_any(InvHeaderShape *s);
int inv_header_is_pointer_shape_holds(const InvHeaderShape *s, InvType *header);
int inv_header_is_pointer_shapes_hold(const InvHeaderShape *s, int n, int complement, InvType *header);
int inv_header_is_pointer(int value, InvHeaderShape *shapes, int *complement);
int inv_header_is_function(int value, InvHeaderShape *shapes, int *complement);
int inv_header_is_arithmetic(int value, InvHeaderShape *shapes, int *complement);
int inv_header_is_scalar(int value, InvHeaderShape *shapes, int *complement);
int inv_header_is_byte_pointer(int value, InvHeaderShape *shapes, int *complement);
int inv_isfcncd(int value, InvHeaderShape *shapes, int *complement);
int inv_type_base_code(int code, InvHeaderShape *shapes);   /* -1: code 256 (inv_type_base_code_256) */
int inv_type_base_code_256(int kind);
int inv_bit_field_kind_code(int code, InvFieldWidths *pairs);
int inv_integer_promotion_code(int raw_base_code, int code, int *unsigned_bit, unsigned int *field_codes);
int inv_fits_kind(int width, int kind, unsigned int *mask, int *low, int *high);
int inv_leading_zeros64(int zeros, unsigned int *high_low, unsigned int *high_high, unsigned int *low_low, unsigned int *low_high, int *both_zero);
int inv_normalize64(unsigned int high_after, unsigned int low_after, int zeros, unsigned int *high, unsigned int *low);
int inv_struct_descriptor(InvType *header, const void *result);

/* batch 8: the template expansion's helpers */
typedef struct
{
  int own, numbered, stmt_numbered;
  unsigned int number, stmt_number;
} InvSymbolText;
int inv_ccm_lowest_set_bit(int index, unsigned int *care, unsigned int *bits);
int inv_ccm_skip_fragment(const char *base, const char *result, int wanted, const char **earliest, const char **latest);
int inv_ccm_register_text(const char *text, InvValueSet *registers);
int inv_ccm_adjust_constant_bits(unsigned int value, int size, unsigned int *care, unsigned int *bits);
int inv_gensym_stmt(const char *text, unsigned int *number);
int inv_put_stmt_label(const char *text, unsigned int *number);
int inv_put_stmt_label_line(const char *text, unsigned int *number);
int inv_ccm_edit_displacement(int displacement, char *fragment, int length);
int inv_ccm_edit_address_fragment(const char *source, int count, char *fragment, int length);
int inv_ccm_symbol_text(const char *name, InvSymbolText *ways);

/* batch 9: sds_replace's parse of an output by its template */
#define INV_TEMPLATE_PARTS 48
typedef struct
{
  char directive;   /* the '$' directive */
  char form;        /* constants: 'i' integer, 'p' with '%', 'f' float part, 'F' float operand text (value: its digits), 's' symbol; C/I: 'k' skipped to $Z;
                       J: 'a' stack text; fragments: 'z' */
  short at, length; /* its output segment */
  int value;        /* numbers, ids, offsets, displacements, stack counts */
  int extra;        /* constants: bit 0 signed, bit 1 adjust text, bit 2 ":s"; symbols: the name's length; fragments: the region; J: the digit */
} InvTemplatePart;
typedef struct
{
  int count;
  InvTemplatePart part[INV_TEMPLATE_PARTS];
} InvTemplateParse;
double inv_sds_replace(const char *template, int target_region, int skip_quoted, const char *output, int length, InvTemplateParse *parses, int max);
extern int inv_sds_replace_rputs;   /* the output as rputs wrote it (braces dropped, "$(" "$)" as '{' '}') */
double inv_sds_replace_known(const char *template, int target_region, int skip_quoted, const char *output, int length, InvTemplateParse *parses, int max,
                             int (*filter)(void *ctx, const InvTemplatePart *part, const char *output), void *filter_ctx);

/* batch 10: type codes, qualifiers, descriptor counts */
typedef struct
{
  int any_second;              /* every second header */
  int arithmetic;              /* the second header arithmetic (1), not (0) */
  InvValueSet base_codes;      /* its type_base_code */
  InvValueSet promotions;      /* its integer_promotion_code (for integer codes) */
  int use_promotions;
} InvConversionSecond;
typedef struct
{
  int not_integer;             /* 0: a header that is not an integer */
  int enumerated;              /* base kind 9: the descriptor sizes */
  InvValueSet enum_sizes;
  int bit_field, bit_field_pairs;   /* base kind 0xB: the width pairs */
  InvFieldWidths widths[2];
  int other;                   /* another integer kind: its qualifiers & 0x2F the code */
} InvIntegerKindCode;
typedef struct
{
  unsigned int care, bits;     /* the descriptor word before (& care == bits) */
  int diagnostic;              /* a count mismatch reported */
} InvDescriptorCountWay;
int inv_ccm_qualifier_test(unsigned int qualifier_mask, unsigned int kind_mask, int value, InvHeaderShape *shapes, int *complement);
int inv_ispvol(int value, InvHeaderShape *shapes, int *complement);
void inv_tree_has_opcode19(int value, int *opcode, int *present);
unsigned int inv_ccm_release_tree_registers(InvNode *tree);   /* the busy bits freed */
int inv_complete_struct_descriptor(InvType *header, const void *result);
void inv_enum_kind_code(int code, InvValueSet *sizes);
int inv_integer_kind_code(int code, InvIntegerKindCode *ways);
void inv_argument_promotion_code(int code, InvValueSet *conversions);
int inv_arithmetic_conversion_code(int first_arithmetic, int first_base, int first_promotion, int code, InvConversionSecond *second);
int inv_ccm_set_descriptor_count(unsigned int word_after, int requested_count, InvDescriptorCountWay *ways);

/* choose_temporaries: the states (blocked X, busy B) giving an output (0042122f_ccm_choose_temporaries.inv.c) */
#define INV_TEMPORARY_PATHS 4096
#define INV_TEMPORARY_RULES 128
typedef struct
{
  void ***slots_base;
  void **output;
  int slots, value, failed;
  unsigned int chosen[9], prefix[10], used;
  int chosen_index[9];
  int rules, rule_slot[INV_TEMPORARY_RULES], rule_index[INV_TEMPORARY_RULES], rule_first_path[INV_TEMPORARY_RULES], rule_paths[INV_TEMPORARY_RULES];
  unsigned int rule_mask[INV_TEMPORARY_RULES];
  int npaths;
  unsigned int path_masks[INV_TEMPORARY_PATHS];
} InvTemporaries;
int inv_ccm_choose_temporaries(void ***slots, void **output, int value, InvTemporaries *t);
int inv_ccm_choose_temporaries_hold(const InvTemporaries *t, unsigned int blocked, unsigned int busy);

/* batch 11 */
#define INV_TEMPORARY_HITS 128
typedef struct
{
  unsigned int free;                      /* the called nodes' masks: taken misses them */
  int hits;
  unsigned int hit[INV_TEMPORARY_HITS];   /* each candidate not called: taken meets it */
  int root_flag;                          /* -1 any */
} InvTemporaryWalk;
typedef struct
{
  int size, function, array, pointer, pointer_to_function, bit_field, described;
  unsigned int base_kinds;
} InvSizeofUnits;
int inv_ccm_walk_temporary_register_nodes(InvNode *tree, InvNode *const *called, const int *called_flags, int count, InvTemporaryWalk *w);
int inv_ccm_walk_temporary_register_nodes_holds(const InvTemporaryWalk *w, unsigned int taken, int root_flag);
void inv_ccm_rule_list_accepts_register(unsigned char **list, unsigned int type_mask, int selector, int value, InvValueSet *registers);
int inv_backend_count_required_temporaries(int selector, int value, InvTemporaries *descriptions, int max);
int inv_backend_invalidate_register_mask(unsigned int invalidated_mask);
void inv_backend_invalidate_register_mask_apply(int k);
int inv_invalidate_dependency_mask(unsigned int invalidated_mask);
void inv_invalidate_dependency_mask_apply(int k);
int inv_invalidate_memory_class(int write_type_class);
void inv_invalidate_memory_class_apply(int k);
int inv_invalidate_flagged_expressions(short node_flags);
void inv_invalidate_flagged_expressions_apply(int k);
int inv_operand_reusable(InvNode *right, InvValueSet *registers, int *indirect_ok);
void inv_sizeof_units(int size, InvSizeofUnits *ways);
void inv_backend_type_size_bytes(int size, InvValueSet *units);
int inv_backend_type_size_bytes_units(const InvType *type);   /* sizeof_units without the reporting paths: 0 for a function, an incomplete tag */
int inv_backend_type_size_bytes_quiet(const InvType *type);   /* backend_type_size_bytes's value (1 for a zero size) without its message */
int inv_integer_type_like(const void *result, int *signed_requested, int *low, int *high);

/* batch 12: pointer types, node constructors */
typedef struct
{
  unsigned char kind_qualifiers, derivation_count;
  int form;              /* 0 the destination's own table, 1 an inline index, 2 a table of the entries */
  void *table;           /* form 0 */
  int index_any;         /* form 0: any index (no derivations, no aggregate), else 0 */
  short index;           /* form 1 */
  int entries;           /* forms 1, 2: the entries (8 bytes each) from first */
  const int *first;
  int both;              /* form 1 read also as form 2 (a table source) */
  const int *destination_entries;
} InvPointerTypeSource;
int inv_make_pointer_type(const InvType *destination, InvPointerTypeSource *source);
int inv_make_pointer_type_source_holds(const InvPointerTypeSource *source, const InvType *header);
int inv_make_node(const InvNode *node, int *opcode, unsigned int *left, unsigned int *right, InvType *type);
int inv_make_unary_node(const InvNode *node, int *opcode, unsigned int *left, InvType *type);
int inv_make_register_node(const InvNode *node, int *register_id, InvType *type);
int inv_make_int_constant(const InvNode *node, int *value);
int inv_backend_copy_expression_node(const InvNode *copy, InvNode *source);
int inv_make_symbol_node(const InvNode *node, unsigned int *entry, InvPointerTypeSource *source);
int inv_make_variable_node(const InvNode *node, unsigned int *entry, InvPointerTypeSource *source);
int inv_make_address_node(const InvNode *node, unsigned int *header, InvPointerTypeSource *source);
int inv_backend_save_operand_text(const char *copy, const char **text, int *slot);
int inv_ccm1q_convert_scalar_to_pair(const unsigned int *words, unsigned int *floats);

/* backend_type_class: the ways to a class (00486135_backend_type_class.inv.c) */
typedef struct
{
  int base_code;          /* type_base_code */
  int unsigned_bit;       /* the qualifiers' 0x20 (-1 any) */
  int measure;            /* 0 none, 1 the type width of the base, 2 backend_type_size_bytes, 3 the mode word's low byte */
  int size_rule;          /* 4, 2, 0 (neither), 1 (not 4), -1 any */
  int kind16;             /* derivation kind bit 0x10 (-1 any) */
  int function_pointer;   /* depth-1 kind 2 (-1 any) */
} InvTypeClassWay;
int inv_backend_type_class(int type_class, InvTypeClassWay *ways);

/* batch 13: constant tests, reuse clearing */
typedef struct
{
  int interval;
  unsigned int care, bits;
  long long low, high;
} InvConstantPiece;
typedef struct
{
  int count, complement;
  InvConstantPiece piece[48];
} InvConstantSet;
int inv_chkcon(int kind, int class_size, int value, InvConstantSet *s);
int inv_chkcon_constant_set_has(const InvConstantSet *s, int constant);
int inv_ccm_note_call_clobbers(void);
int inv_reuse_entries_clear(int reset);
void inv_reuse_entries_clear_apply(int k);

/* batch 14 */
typedef struct
{
  int type_class, possible, complement;
  void *descriptor;
} InvSameTypeClass;
typedef struct
{
  int type_class, size, integer, pointer, complement;
} InvTypesCompatible;
unsigned int inv_allocate_rule_register_classes(int chosen, int wanted, unsigned int used);
int inv_make_ternary_node(const InvNode *node, int *opcode, unsigned int *left, unsigned int *right, unsigned int *third, InvType *type);
unsigned int inv_class_register_free(int register_id);
int inv_new_closed_spill(const InvSpillRecord *record, int *stack_offset, int *stack_delta);
int inv_new_open_spill(const InvSpillRecord *record);
int inv_reuse_entry_allocate(void *entry);
int inv_copy_type_derivations(const InvType *destination, InvType *source, int *positive_any, int *entries);
int inv_ccm_make_register_load(const InvNode *node, unsigned int *expression, int *register_id);
int inv_ccm_make_register_store(const InvNode *node, unsigned int *expression, int *register_id);
int inv_copy_expression_tree(const InvNode *copy, int *nodes);
int inv_clear_and_jump(const char *text, int section_before, int *condition, char *label, int *splits, int max, int *reuse_ways);
int inv_same_type_class(void *first, int value, InvSameTypeClass *second);
int inv_same_type_class_holds(const InvSameTypeClass *s, void *second);
void inv_types_compatible(void *first, int value, InvTypesCompatible *second);
int inv_types_compatible_holds(const InvTypesCompatible *s, void *second);
int inv_constant_is_nonzero(InvNode *node, int value);
extern int __cdecl derivation_entry_count_inverse(const InvType *header) __asm__("FUN_00487afe");

/* batch 15: narrowing to float */
typedef struct
{
  int interval;                        /* 1: signed order keys [low, high] (inv_ccm_compare_fp_order_key); 2: exponent fields [exponent_low, exponent_high] and the care */
  unsigned int care[2], bits[2];       /* 0: the words under care as bits */
  long long low, high;
  int exponent_low, exponent_high;
} InvDoublePiece;
int inv_normalize32(int value, const InvRecord16 *record);
unsigned int inv_normalize32_after(int value, const InvRecord16 *record);
int inv_round_to_float(unsigned int word, InvEncodeFamily *out, int max);
int inv_ccm_narrow_float_encoding(unsigned int word, InvDoublePiece *out, int max);
int inv_ccm_narrow_float_encoding_pieces_hold(const InvDoublePiece *p, int n, const unsigned int *words);

typedef struct
{
  int form;                      /* 0 the node as it is, 1 an integer's low bits, 2 a float's doubles */
  unsigned int care, bits;
  int pieces;
  InvDoublePiece piece[256];
} InvNormalizedConstant;
int inv_normalize_constant(InvNode *node, InvNormalizedConstant *before);
int inv_normalize_constant_holds(const InvNormalizedConstant *before, const unsigned int *words);
int inv_make_typed_constant(InvNode *node, InvType *type, InvNormalizedConstant *value);
int inv_make_member_offset_constant(InvNode *node, InvPointerTypeSource *source, InvNormalizedConstant *offset);

/* batch 16 */
int inv_take_address(InvNode *result, unsigned int *operand);
int inv_constant_condition(InvNode *node, int value, int nonzero);
int inv_expressions_equal_holds(const InvNode *first, int mode, int value, const InvNode *second);
int inv_ccm_same_expression_holds(const InvNode *first, int value, const InvNode *second);
int inv_ccm_source_lookup_holds(unsigned char *variable, int require_register_lookup, int force_policy, int value);
int inv_clear_qualifiers(InvType *header, unsigned int qualifier_mask, unsigned int kind_mask, int *indices, int *index_count, unsigned int *free_bits);   /* indices: room for the depths + 1 */
int inv_chkfcon(int kind, int value, InvDoublePiece *pieces, int *complement);
int inv_emit_float_constant(const char *text, int section_before, int *section, int *size, unsigned int *words);
int inv_ccm_slot_type_matches_holds(int register_id, InvNode *slot, int value);
int inv_strip_operators(const InvNode *tree, const InvNode **negated_adds, int max, int *noside);   /* -1: not an image */
int inv_spill_record_close(const InvSpillRecord *record, const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max);

/* batch 17 */
int inv_expressions_equal_marks(const InvNode *first, int mode, const InvNode *second);   /* DAT_004bb8ac set by the call */
int inv_ccm_same_expression_marks(const InvNode *first, const InvNode *second);
int inv_close_call_spills(const InvNode *tree, int *max_closed);
int inv_count_same_expression(const InvNode *node, int *count, int *first, int *first_any, int *flag_any);
int inv_reuse_register_matches_holds(InvNode *node, int wanted, int value, int *flag_before, int *calls);
int inv_decay_operand_node(InvNode *result, unsigned int *operand, InvPointerTypeSource *element);
int inv_has_side_effects_holds(const InvNode *tree, int value);
int inv_reads_volatile_holds(const InvNode *tree, int value, unsigned int *visits);
typedef struct { int count; unsigned int values[3]; int polled[3]; int range; unsigned int range_low, range_high; } InvPollCounter;
int inv_reads_volatile_poll_counter(unsigned int after, unsigned int visits, InvPollCounter *before);
int inv_reads_volatile_poll_hook(int polled);
int inv_allocate_set_buffers(const unsigned char *set, int slot, const unsigned int *result);
typedef struct
{
  unsigned int header, type_class, slot_word;
  int flagged, qualifier_40, qualifier_80, line_length, pad;
  int name_present, name_low, name_high, name_end;   /* the name starts at any of name_low..name_high, ends at name_end */
} InvTypeLine;
int inv_dump_type_line(const char *text, int value, InvTypeLine *lines);   /* lines: room for 2 */
int inv_dump_type_line_indents(int m, int *indents);
typedef struct
{
  int symbol_class, hashed, bucket, tail_none, tail_off_list;
  const char *name;
  unsigned int bucket_head;
  const unsigned int *predecessor;
} InvInternalSymbol;
int inv_ccm_create_internal_symbol(const unsigned int *const *out, InvInternalSymbol *before);
int inv_ccm_multiply_mantissas(unsigned int high_hi, unsigned int high_lo, unsigned int x_hi, unsigned int x_lo, int value, unsigned long long *y_low,
                               unsigned long long *y_high);
/* batch 18 */
int inv_count_expression_occurrences(const InvNode *tree, const InvNode *target, int value, int *flag_any);
int inv_new_valued_label_symbol(unsigned int *symbol, int *value, int *symbol_class, int *named, InvInternalSymbol *created);
int inv_make_indirection_node(const InvNode *result, unsigned int *decayed);
int inv_make_logical_not_node(const InvNode *result, unsigned int *decayed);
typedef struct
{
  int count, moved, tail_none, tail_off_list, type_ways, index_count;
  InvType type;
  int indices[258];
  unsigned int free_bits, first_link;
  const unsigned int *predecessor, *first;
} InvMkinter;
int inv_mkinter(unsigned int *symbol, InvMkinter *before);
int inv_narrow_comparison_type(unsigned char after, int a2, int a3, int a4, int value, unsigned int *nibbles, int *unchanged, int *warnings);
int inv_leaf_operand_class_holds(const InvNode *node, int has_payload, unsigned int payload, int value, int *mark_any);
/* batch 19 */
int inv_leaf_operand_class_value(const InvNode *node, int *mark_any);
int inv_emit_label_symbol(const char *text, int section_before, unsigned int *value, unsigned int *label, int *symbol_class, int *named, int *max_removed);
int inv_emit_aligned_label(const char *text, int section_before, unsigned int *symbol, int *section, unsigned int *id, int *alignment, int *counter_before);
int inv_simple_address_operand_holds(const InvNode *node, int value, int *mark_any);
int inv_negate_in_place(const InvNode *node, unsigned int *copy);
int inv_make_temporary(const InvNode *result, InvMkinter *before, unsigned int *entry);
int inv_invalidate_reuse_of(const InvNode *expression, int *ks, int max);
typedef struct { int set; unsigned int care, bits; int diagnostic; } InvConversionWay;
int inv_function_pointer_conversion_check_level(const InvType *type_in, const InvType *source_in, unsigned int **dt, unsigned int **ds, int *v15);
int inv_function_pointer_conversion_check(const InvType *type, const InvType *source, int value, unsigned int message_after, InvConversionWay *ways, int max);
typedef struct { unsigned int care, bits; int count_nonzero, code, report, pointed_bit_any; } InvMergeWay;   /* report: 1 template error, 2 count mismatch */
int inv_fcnargmrg(const InvType *first, const InvType *second, InvMergeWay *ways, int max, int *unmodelled);
/* batch 20 */
typedef struct
{
  unsigned int flags_care, flags_bits;
  int path;                                  /* 0 no mantissa, 1 N interval, 2 N >> (-1022 - e) interval, 3 any, 4 any N, 5 N care/bits */
  unsigned long long n_low, n_high, n_care, n_bits;
  int e_low, e_high;                         /* the normalized exponent (a short) */
} InvEncodeFpPiece;
int inv_ccm_encode_fp(const unsigned int *words, InvEncodeFpPiece *pieces, int max);
int inv_ccm_encode_fp_piece_holds(const InvEncodeFpPiece *piece, const InvRecord16 *record);
int inv_rputs(const char *text, int section_before, char *input, int max, int *section);
/* batch 21: soft-float operations: the other operand's doubles as boxes */
typedef struct { int sign; int field_low, field_high; unsigned long long k_low, k_high; } InvFpBox;   /* sign -1: any */
int inv_ccm_multiply_fp_box_holds(const InvFpBox *box, const unsigned int *words);
int inv_ccm_multiply_fp(const unsigned int *result, const unsigned int *first, InvFpBox *boxes, int max);
int inv_divide64(const unsigned int *remainder_after, const unsigned int *quotient_after, const unsigned int *divisor, unsigned int *remainder_before,
                 unsigned int *quotient_before);
int inv_ccm_divide_fp(const unsigned int *result, const unsigned int *numerator, InvFpBox *boxes, int max, int *overflow_any);
int inv_ccm_add_fp(const unsigned int *result, const unsigned int *first, InvFpBox *boxes, int max);
/* batch 22 */
typedef struct
{
  InvTypeLine line;                       /* the node's dump_type_line fields (header address, class, ...) */
  int opcode;                             /* -1: 96 or 97 */
  int shape;                              /* 0 another, 1 unary, 2 binary, 3 96/97 */
  int left, right, third, pending;        /* indices in the tree, -1 none */
} InvSideNode;
int inv_side_expression(const char *text, int indent, InvSideNode *tree, int max, int *count);
/* batch 23 */
int inv_only_effects_effect_node(const InvNode *node);
int inv_only_effects_node(const InvNode *result, int depth);
int inv_effects_of_node(const InvNode *result, int depth);
int inv_ccm1q_construct_49_50_node(const InvNode *result);
int inv_next_member_record_starts(const void *head, const void *result, int member, const void **starts, int max);   /* -1: a chain too long */
int inv_next_parameter_record_starts(const void *head, const void *result, const void **starts, int max);
int inv_type_alignment_value(const InvType *header, int depth);
int inv_type_alignment_holds(const InvType *header, int alignment);
int inv_type_alignment_ways(int alignment, int *raw_low, int *raw_high, unsigned int *base_kinds, unsigned int *enum_codes, unsigned int *field_codes);
typedef struct { int unaligned, exact, modulus, residue, low, high, excluded[4], excluded_count; } InvSelectorSizes;
int inv_backend_query_type_selector(int value, InvSelectorSizes *sizes);
int inv_backend_query_type_selector_sizes_hold(const InvSelectorSizes *sizes, int size, int alignment);
int inv_allocate_frame_slot(int frame_after, int size, int alignment, int *before_low, int *before_high);
int inv_allocate_frame_slot_shift(const char *got, const char *want);   /* two lines alike but one frame offset: its difference */
void inv_allocate_frame_slot_move(int shift);   /* allocation_size moved by it */
int inv_low_part_offset_holds(const InvType *source, const InvType *target, int value);
int inv_types_assignable_holds(const InvType *first, const InvType *second, int mode, int value, InvMergeWay *ways, int max, int *merges);
int inv_parameters_assignable_holds(unsigned char *cursor, unsigned char *start, int mode, int value);
int inv_invalidate_reuse_through(const InvNode *expression, int *ks, int max);
int inv_float_constant_label(int size, int label, const char *text, int section_before, unsigned int *words, unsigned int **predecessor);
/* batch 24: genblk */
int inv_mark_label_awaiting_code(const unsigned int *symbol);
int inv_switch_rules(const void *value);
int inv_compare_case_values(unsigned int first, int value, unsigned int *low, unsigned int *high);
int inv_block_count_expected_holds(const unsigned int *block, int value);
int inv_put_export_line(const char *text, char *name);
int inv_put_data_line(const char *line, int *size, char *text, int max);
int inv_debug_line_wanted_holds(const unsigned char *symbol, int value);
int inv_trailing_zeros(int value, unsigned int *care, unsigned int *bits, int *zero_too);
int inv_pop_diagnostic_position(int value);
int inv_put_stk_directive(const char *text);
int inv_emit_pending_label(const char *text, int section_before, int value, int *statement);
int inv_set_diagnostic_position(int value, int *zero_too);
int inv_push_diagnostic_position(int value, int *position_before, int *argument, int *either);
int inv_get_ian_asn(int minimum, unsigned int flags, unsigned int *indices, int max);
int inv_set_ian_asn(int entry_minimum, unsigned int entry_flags, unsigned int index, int minimum, unsigned int flags, unsigned int value, unsigned int *flags_free);
int inv_copy_reuse_list(void **head, const unsigned int *list);
int inv_emit_data_word(const char *text, int section_before, int *section, int *size, unsigned int *number, unsigned int *care);
int inv_constant_text(const char *text, unsigned int *words, int *address, int *value, int *plain_value);
int inv_constant_text_unsigned_line(const char *line, char *out, int size);   /* (a signed immediate's unsigned spelling) */
int inv_emit_bit_field_fill(const char *text, int *count);
int inv_emit_labelled_block(const char *text, char *name, int *alignment, unsigned int *size);
int inv_genasm_put_raw(const char *written, int raw, char *text, int max, int *line_begun);
int inv_get_local_data(const unsigned int *const *records, signed char location_class, unsigned int location_value, unsigned int *lows, unsigned int *highs, int max);
int inv_copy_source_lines(const char *text, int *counter_before, int *wanted_low, int *wanted_high);
int inv_operator_name(const char *text, int *opcodes, int *thirds, int max);
int inv_rule_kind_name(const char *text, int *kinds, int max);
/* batch 25: opt_freq */
int inv_ccm_identity_bucket(int value, unsigned int *residues, int max);
int inv_test_and_mark_binding(const unsigned char *binding, int value, int *bit_before);
int inv_allocate_binding(const unsigned int *block);
int inv_allocate_index_chunk(const unsigned int *block);
int inv_alloc_action(const unsigned char *block);
int inv_allocate_location_symbol(const unsigned char *block);
int inv_append_allocation(const unsigned char *binding, const unsigned char **predecessor, int *tail_none);
int inv_get_handle(const unsigned char *const *table, const void *handle, unsigned int *indices, int max);
int inv_cost_order_unlink(const unsigned int *binding);
int inv_bv_test_holds(const unsigned int *vector, unsigned int bit, int value);
int inv_bv_test_count(const unsigned int *vector, int value);
int inv_bv_cpy(const unsigned int *destination, const unsigned int *source);
int inv_bv_or(const unsigned int *destination, const unsigned int *source);
int inv_bv_or_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before);
int inv_bv_cmp_holds(const unsigned int *first, const unsigned int *second, int value);
int inv_bv_is_and_null_holds(const unsigned int *first, const unsigned int *second, int value);
int inv_ccm1q_cost_prepend(const unsigned int *link, unsigned int **slot);
int inv_is_variable_address_holds(const InvNode *node, int value, unsigned int entry, int *mark_any);
int inv_weighted_cost_factor(unsigned int c, unsigned int v, unsigned int *f0, unsigned int *step);
int inv_weighted_cost_holds(const int *scales, const int *coefficients, int value);
int inv_ccm_expression_identity_holds(const InvNode *tree, int value);
int inv_avail_asn(const unsigned int *selection, int reset_event_flags, int minimum, unsigned int flags);
int inv_avail_asn_masked(const unsigned int *selection, int reset_event_flags, int minimum, unsigned int flags, unsigned int ignore);
int inv_avail_asn_read(const unsigned int *selection, unsigned int ignore, int *minimum, unsigned int *flags);
int inv_ins_action2(const unsigned char *owner, const unsigned char *handle, const void *action, unsigned int owner_flags);
int inv_ins_action2_before(const unsigned char *owner, const unsigned char *handle, const void *action, unsigned int owner_flags, const void *absent);
int inv_free_bitmap(unsigned int *addresses);
/* batch 26: opt_freq, genblk */
int inv_cost_threshold(int value, int *indices, int max);
int inv_get_act_handle(const void *handle, unsigned int *indices, int max);
int inv_append_index_entry(const unsigned int *list, unsigned int value, const unsigned char **predecessor);
int inv_add_home_reg_at_action(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, int subtype, unsigned int *argument, const char **name);
int inv_add_home_reg_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, unsigned int *register_id, const char **name);
int inv_add_home_frame_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, unsigned int *offset, const char **name);
int inv_add_home_dead_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, const char **name);
int inv_cost_order_lower(const unsigned int *binding, const unsigned int *value);
int inv_new_rewrite_use(const unsigned char *record);
int inv_record_allocation(const unsigned char *binding, int *location_class, int *value, const unsigned char **predecessor, int *tail_none);
int inv_record_allocation_text(const char *text, unsigned int *binding, int *register_class, const char **register_text, int *value);
int inv_bv_new(const unsigned int *vector, unsigned int *fill_extent, unsigned int *low, unsigned int *high);
int inv_repl_local_holds(const unsigned char *action, const void *value, const unsigned char *variable, unsigned int *variable_high);
int inv_sym_to_objn_holds(const unsigned char *symbol, const unsigned char *value);
int inv_sym_to_objn(const unsigned char *value, const unsigned char **symbols);
int inv_enqueue_owner_bindings(const unsigned int **head_before, int *marked);
int inv_record_statement_allocation(long long value, const unsigned int *context, unsigned int committed, int *low_low, int *low_high, unsigned int *high_free,
                                    unsigned int *entry_flags_free);
int inv_set_statement_position_holds(const unsigned char *symbol, int value);
int inv_set_statement_position(const unsigned char **symbol);
int inv_open_source_listing(long *offset_before, const char **name, int *length);
int inv_save_reuse_list(const unsigned int *snapshot);
int inv_copy_block_list(const unsigned int *list, const unsigned char *source);
int inv_restore_reuse_list(const unsigned int *snapshot, int *k_high, int *k_extra, const unsigned int **positions, int max, int *count);
typedef struct
{
  int shape;                  /* 0 leaf, 1 unary, 2 binary, 3 the 96/97 node */
  int left, right, third;     /* children (-1: none) */
  int form;                   /* a leaf's: 4, 14, 5, 9, 10 (unchosen), 12, 13, 0 (a constant, register or hex text) */
  int value;                  /* 5: the condition index; 12/13: the offset */
  const char *text;           /* the rule's or operator's name, the leaf's text */
  int length;
} InvDumpNode;
int inv_print_expression_tree(const char *text, InvDumpNode *tree, int max, int *count);
int inv_genasm(const char *written, const unsigned char *list, unsigned int *lows, unsigned int *highs, int max);
/* batch 28: genblk, opt_freq */
int inv_push_source_listing(const unsigned int *value, const unsigned int **stack_before, long *position, int *counter_before);
int inv_pop_source_listing(unsigned int *words);
int inv_lifetime_ordinal(const unsigned int *binding, unsigned int value, int *list_ways);
int inv_find_rewrite_use(const unsigned char *handle, const void *identity, const unsigned int *value, int *record_ways);
const unsigned char *inv_bb_acexp_event_handle(unsigned int event_index);
int inv_bb_acexp(const unsigned char *action, const void **expression, unsigned int *sequence);
int inv_bb_acexp_holds(const unsigned char *action, unsigned int event_index);
int inv_add_lifetime_label_holds(const unsigned char *label, unsigned int event_index, const unsigned char *symbol, int *value, const unsigned char **home);
typedef struct { const unsigned int *binding; } InvRunFamily;
int inv_cost_order_raise(const unsigned int *binding, const unsigned int *value, int *recomputed);
int inv_consume_parent_cost(const unsigned int *binding, int first, int second, InvRunFamily *levels, int max);
int inv_consume_parent_cost_member(const InvRunFamily *levels, int n, const unsigned int *const *places, const int *surpluses_before);
int inv_make_lifetimes(const unsigned char *first_block);
int inv_make_lifetimes_raise(const unsigned int *binding, int *first, int *second);
typedef struct
{
  int kind;                       /* the kind's 3 bits */
  unsigned int low28;             /* the value's 28 bits */
  int flag_ways;                  /* inserted: 1 the action flag 0, 2 nonzero */
  unsigned int event_inserted, event_rewritten;
  int rewritten_end_too, kind_zero;
  int class_inserted, class_rewritten;   /* 1 class 102 before, 2 class 96 */
  const unsigned int *predecessor;
} InvSclife;
int inv_add_sclife(const unsigned char *variable, const unsigned int *value, InvSclife *s);
int inv_add_sclife_masked(const unsigned char *variable, const unsigned int *value, InvSclife *s, unsigned int extra);
int inv_add_sclife_kept(const unsigned char *variable, unsigned int event_index);
int inv_build_case_table(const unsigned char *switch_record, const unsigned char *case_set);
/* batch 29: opt_freq (the allocator) */
int inv_alloc_reg_scope(const unsigned char *variable, int value);
int inv_alloc_reg_scope_generate(int type_class, int reg, const unsigned int *taken, int statements, int order, int *first, int *last);   /* (an unreferenced local's block from its register: the order-th run) */
int inv_alloc_register_binding(const unsigned char *variable, const unsigned int *binding, int value, int *register_id);
int inv_add_location_life(const unsigned char *variable, const unsigned char *value, unsigned int event_index, InvSclife *s, int *label_ways, int *home_value, const unsigned char **home);
int inv_new_group_binding(const unsigned int *binding, int *list_ways);
int inv_mark_register_lives_scan(const unsigned char *variable, int kind, unsigned int *and_flags, int *minimum_high, int *value, int *starts);
int inv_mark_register_lives(const unsigned char *variable, int *registers, int max, unsigned int *free_bits);
int inv_mark_frame_lives(const unsigned char *variable, int *low, int *high);
int inv_alloc_param(const unsigned int *binding, const unsigned char *variable, int value, int marker_after, int *register_id);
int inv_alloc_locvar(const unsigned int *binding, const unsigned char *variable, int value, int marker_after, int *register_id);
int inv_group_disjoint_bindings_member(const unsigned int *const *order, int count, const unsigned char *flags_before, const int *surplus50_before);
/* batch 31: analyze_flow leaves */
int inv_return_third(unsigned int value, unsigned int *third);
int inv_same_word_0c_holds(const unsigned int *first, const unsigned int *second, int value);
void inv_block_ends_in_jump(int value, InvValueSet *kinds);
void inv_block_is_empty(int value, unsigned int *care, unsigned int *bits);
int inv_is_empty_fall_block_holds(const unsigned char *block, int value);
int inv_falls_into_holds(const unsigned int *block, const void *other, int value);
int inv_block_in_relation_holds(const unsigned int *first, const unsigned int *second, int value);
void inv_is_code_action(int value, InvValueSet *kinds);
int inv_set_expression_use(const unsigned int *expression, unsigned int *use);
int inv_type_base_code_is_768_holds(const void *header, int value);
int inv_add_predecessors(const unsigned int *block, int number, int value, int *count_before);
int inv_push_worklist_block(const unsigned int *block, const void **head);
int inv_clear_pair(const unsigned int *record);
int inv_clear_quad(const unsigned int *record);
int inv_clear_quad_block(const unsigned int *record);
int inv_clear_globals_70b8(void);
int inv_is_reference_expression_holds(const InvNode *node, int value);
int inv_ccm1q_record_existing(const unsigned char *block);
int inv_ccm_insert_identity_owner(const unsigned int *owner, const void **head_before, unsigned int *residues, int max);
int inv_free_pred_chunk(const unsigned int *chunk, const unsigned int **head_before);
int inv_type_base_code_scalar_holds(const void *header, int value);
int inv_copy_ian_asn(const unsigned int *input, const unsigned int *context, unsigned int value, unsigned int *flags_free);
int inv_allocate_related_record(const unsigned int *record);
int inv_first_live_use_holds(const unsigned int *record, const unsigned int *value);
int inv_type_fits_register_holds(const void *header, int value);
int inv_bv_clear(const unsigned int *vector);
int inv_actions_between_have_kind2_holds(const unsigned char *first, const unsigned char *second, int value);
int inv_padded_size_a(unsigned int value, unsigned int *q, unsigned long long *low, unsigned long long *high);
int inv_padded_size_a_member(unsigned int n, unsigned int q, unsigned long long low, unsigned long long high);
int inv_padded_size_b(unsigned int value, unsigned int *q, unsigned long long *low, unsigned long long *high);
int inv_padded_size_b_member(unsigned int n, unsigned int q, unsigned long long low, unsigned long long high);
int inv_padded_size_c(unsigned int value, unsigned int *q, unsigned long long *low, unsigned long long *high);
int inv_padded_size_c_member(unsigned int n, unsigned int q, unsigned long long low, unsigned long long high);
int inv_list_contains_holds(const void *record, const unsigned int *owner, int value);
int inv_append_block_list(const unsigned int *list, const unsigned int *block, const unsigned int **tail_before);
int inv_reset_counter_once(int value);
int inv_decrement_tree_counts(const unsigned int *node, int depth);
unsigned int inv_decrement_tree_counts_before(const unsigned int *node);
int inv_insert_action_at_head(const unsigned char *owner, const unsigned int *action, unsigned int value);
int inv_insert_action_before(const unsigned char *owner, const unsigned int *action, unsigned int value, const unsigned int **previous_before);
int inv_find_first_same_expression_holds(const InvNode *node, const InvNode *value);
/* batch 32: analyze_flow */
int inv_is_empty_jump_block_holds(const unsigned char *block, int value);
int inv_current_or_listed_86c0_holds(const unsigned int *block, int value);
int inv_current_or_listed_8c20_holds(const unsigned int *block, int value);
int inv_no_code_after_holds(const unsigned int *action, int value);
int inv_set_jump_target(const unsigned int *block, const unsigned int **target, int *count_before);
int inv_first_statement_with_use_holds(const unsigned char *block, const void *identity, const unsigned char *value);
int inv_last_statement_with_use_holds(const unsigned char *block, const void *identity, const unsigned char *value);
int inv_block_ordinal(const unsigned int *record, unsigned int value, int *list_ways);
int inv_action_event_index(const unsigned int *record, unsigned int value, int *list_ways);
int inv_definition_index(const unsigned int *record, unsigned int value, int *list_ways);
int inv_ccm_assign_owner_membership(const unsigned int *record, unsigned int value, int *list_ways);
int inv_is_flagged_variable_indirection_holds(const InvNode *node, int value);
int inv_mark_items_one(const unsigned int *record);
int inv_free_objdef(const unsigned int *owner, const unsigned int *value, unsigned int *event);
int inv_add_label_action_at_head(const unsigned char *owner, const unsigned int *action, unsigned int *payload);
int inv_keep_deepest_block(const unsigned int *block, const unsigned int *given, const unsigned int *value);
int inv_has_unmarked_member_holds(const unsigned int *record, int value);
int inv_unlink_block_list(const unsigned int *list, const unsigned int *block);
int inv_tree_has_either_opcode_holds(const InvNode *node, char first, char second, int value);
int inv_find_single_occurrence_holds(const InvNode *node, const InvNode *value);
int inv_ccm_allocate_owner(const unsigned int *owner);
int inv_ccm_assign_owner_ordinal(const unsigned int *owner, int value, const unsigned int **head_before);
int inv_get_def_handle(const void *handle, unsigned int *indices, int max);
int inv_get_def_handle_holds(unsigned int event_index, const void *value);
int inv_unlink_action(const unsigned char *owner, const unsigned int *action);
int inv_all_members_listed_holds(const void *block, const unsigned int *record, int value);
const unsigned char *inv_note_use_routing(const unsigned int *expression, const void *identity, int *use_ways);
int inv_note_use_routing_member(const unsigned char *use, const unsigned int *expression, int flag, const unsigned char *before);
const unsigned char *inv_note_use_multiplicity(const unsigned int *expression, const void *identity, int *use_ways);
int inv_note_use_multiplicity_member(const unsigned char *use, const unsigned int *expression, int flag, const unsigned char *before);
const unsigned char *inv_note_use_routing_both(const unsigned int *expression, const void *identity, int *use_ways);
int inv_note_use_routing_both_member(const unsigned char *use, const unsigned int *expression, int flag, const unsigned char *before);
int inv_insert_tail_match(const unsigned char *group, const unsigned int *match, const unsigned int **predecessor);
int inv_item_tree_holds(const unsigned int *item, unsigned int value);
int inv_allocate_item(const unsigned int *record);
int inv_common_relation_ancestor_holds(const unsigned int *first, const unsigned int *second, const unsigned int *value);
int inv_statements_alias_holds(const unsigned char *first, const unsigned char *second, int value);
void inv_is_small_scale(int value, InvValueSet *values);
int inv_clear_tree_flag_80(const InvNode *node, int depth);
int inv_take_pending_flag2(const unsigned int *record, const unsigned int *value);
int inv_append_chain_24(const unsigned int *record, const unsigned int **predecessor);
int inv_new_pred_chunk(const unsigned int *chunk);
/* batch 33: analyze_flow */
int inv_tree_has_75_or_80_holds(const InvNode *node, int value);
int inv_contains_conditional_holds(const InvNode *node, int value);
int inv_new_item(const unsigned int *item, const void **block, const void **action, unsigned int *position);
int inv_assign_indexed_action_indexes(const unsigned int *first_block);
int inv_bv_and_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before);
int inv_bv_sub_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before);
int inv_bv_and_any_holds(const unsigned int *destination, int value);
int inv_insert_action_before_tail(const unsigned int *owner, const unsigned int *action, unsigned int flags, const unsigned int **previous_before);
int inv_free_rewrite_use(const unsigned int *use, const unsigned int **head_before);
int inv_free_rewrite_use_member(const unsigned int *use, const unsigned char *marks_before, int count);
int inv_add_alias_class_use(const unsigned char *context, unsigned int alias_class, const unsigned int *value, InvValueSet *classes);
int inv_allocate_flow_block(const unsigned int *block);
int inv_relation_covers_holds(const unsigned int *block, int value);
int inv_ccm1q_flow_append(const unsigned int *link, const unsigned int **tail_before, unsigned int *counter_before);
int inv_fold_constant_node_holds(const InvNode *node, int value);
int inv_add_related_index(const unsigned int *use, const unsigned int *chunk, unsigned int index);
int inv_find_binding_at_holds(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value);
int inv_bb_aire(const unsigned char *owner, const unsigned char *block, const void *value, int *most);
int inv_set_objref_life(const unsigned char *context, const void *identity, const unsigned int *binding, const unsigned int *value);
int inv_sub_pred_member(const unsigned char *block, const unsigned int *chunk, unsigned int j, unsigned int predecessor);
int inv_rpl_pred_member(const unsigned char *block, const unsigned int *chunk, unsigned int j, unsigned int old, unsigned int replacement);
int inv_drop_label_actions_member(const unsigned char *owner, const unsigned int *const *before, int count);
/* batch 34: analyze_flow */
const unsigned int *inv_count_alias_use_25(unsigned int alias_class, const unsigned int *expression, int value, int *use_ways, InvValueSet *classes);
const unsigned int *inv_count_alias_use_26(unsigned int alias_class, const unsigned int *expression, int value, int *use_ways, InvValueSet *classes);
const unsigned int *inv_count_alias_use_27(unsigned int alias_class, const unsigned int *expression, int value, int *use_ways, InvValueSet *classes);
int inv_add_label_action(const unsigned int *owner, const unsigned int *action, unsigned int *payload, const unsigned int **previous_before);
int inv_clear_use_list_member(const unsigned char *context, const unsigned int *const *before, int count);
int inv_new_owner_binding(const unsigned int *binding, const unsigned char **owner, int *list_ways);
int inv_is_simple_address_holds(const InvNode *node, int value);
int inv_bv_set_holds(const unsigned int *vector, unsigned int bit, int nonzero, unsigned int value);
int inv_uses_covered_holds(const unsigned int *record, int value);
int inv_mark_label_flag2_holds(const unsigned int *block, const unsigned char *handle, const void *value);
int inv_related_record_index(const unsigned char *owner, unsigned int value, const unsigned int **record);
int inv_bb_iexp(const unsigned int *block, const unsigned int *action, unsigned int *expression, const unsigned int **previous_before);
int inv_is_foldable_leaf_holds(const InvNode *node, int value);
int inv_block_tests_symbol_holds(const unsigned char *block, unsigned int symbol, const unsigned int *item, int value);
int inv_add_predecessor(const unsigned char *block, unsigned int predecessor);
int inv_init_block_tail(const unsigned int *block, const unsigned int **action);
/* batch 35: analyze_flow */
int inv_mark_tree_bit(const unsigned int *node, unsigned int bit, int depth);
int inv_count_type_class_use(const unsigned int *node, int value, int *counter_before);
int inv_new_block(const unsigned int *block);
int inv_note_use_related_member(const unsigned char *use, const unsigned int *expression, const unsigned char *owner, int mode, const unsigned char *before);
int inv_note_use_related_both_member(const unsigned char *use, const unsigned int *expression, const unsigned char *owner, int mode, const unsigned char *before);
int inv_bit_exclusive_holds(const unsigned int *record, unsigned int bit, const unsigned int *other, int value);
int inv_alias_class_owners(unsigned int alias_class, const unsigned int *value);
int inv_foldable_constant_definition_holds(const unsigned int *item, const unsigned int *use, int value);
int inv_add_member(const unsigned int *record, const unsigned int *chunk, unsigned int member, unsigned char flag);
int inv_ccm_header_grouping_key(unsigned int value, InvValueSet *classes);
int inv_live_out_backward(const unsigned int *block);
int inv_records_forward(const unsigned int *block);
int inv_rebuild_block_items(const unsigned int *block);
int inv_sole_definition_reference_holds(const unsigned int *item, const unsigned int *value);
int inv_replace_in_successor_preds_calls(const unsigned int *block, const unsigned char ***calls);
int inv_replace_in_successor_preds_member(const unsigned int *old, const unsigned int *block, const unsigned char *const *distinct, const unsigned int *const *before, const int *counts,
                                          int distinct_count);
int inv_bv_next_set(const unsigned int *vector, int value, int *low, int *high);
int inv_tail_match_group(const unsigned char *block, const unsigned int *value);
/* batch 36: analyze_flow */
int inv_add_member_marked(const unsigned int *record, const unsigned int *chunk, const unsigned int *member, unsigned char flag);
int inv_record_tail_match(const unsigned int *match, const unsigned int *extent, const unsigned int **group);
int inv_rebuild_items_holds(const unsigned int *block);
int inv_is_only_def_holds(const unsigned int *record, int value);
int inv_bb_beg_member(const unsigned int *old_current, const unsigned int *value, const unsigned int *old_next);
int inv_bb_iexp_an(const unsigned char *block, const unsigned int *action, unsigned int *expression, const unsigned int **previous_before);
int inv_flow_order_dfs_member(const unsigned int *block, const unsigned int *old_tail);
int inv_assigns_memory_result_holds(const InvNode *node, int value);
int inv_mark_reachable_member(const unsigned int *block, const unsigned int *const *blocks, const unsigned char *marks_before, int count);
int inv_fold_last_holds(const unsigned int *item, const unsigned int *other, int value);
int inv_adjust_ppnodes_holds(const unsigned char *context);
int inv_is_mem_exit_holds(const unsigned char *block, int value);
int inv_rd_repair_block(const unsigned int *block);
int inv_can_fold_complex_holds(const unsigned char *block, const unsigned char *statement, const InvNode *node, int value, const void *out);
void inv_alias_access_kind(int value, int *symbol_bits, InvValueSet *classes);
/* batch 37: analyze_flow */
int inv_take_and_add_member(const unsigned int *record, const unsigned int *block, unsigned char flag, const unsigned int *node, const void *value, int *popped_too);
int inv_add_member_listed(const unsigned int *record, const unsigned int *block, unsigned char flag);
int inv_number_blocks(const unsigned int *first);
int inv_find_dfst(const unsigned int *first);
int inv_lv_repair_block(const unsigned int *block);
int inv_bbc_hascode_holds(const unsigned char *block, int value);
int inv_find_indirect_of_holds(const InvNode *node, unsigned int symbol, int size, int value, const void *out);
int inv_statement_record_masks(const unsigned int *statement);
int inv_find_block_predecessors(const unsigned int *first);
int inv_is_fold_inter_holds(const unsigned char *block, const unsigned char *statement, const InvNode *node, int value, const void *out);
/* batch 38: analyze_flow */
int inv_successor_has_bit_holds(const unsigned int *block, unsigned int bit, int value);
int inv_an_exp_holds(const unsigned int *action, const unsigned int *value);
int inv_an_merge_holds(const unsigned int *action, const unsigned int *value);
int inv_statement_owner_masks(const unsigned int *statement);
int inv_scan_defs_holds(const unsigned int *first, const unsigned int *second, int value);
int inv_indexed_address_scale_holds(const InvNode *node, unsigned int value, int sign, int scale, int sign_before, int scale_before);
/* batch 39: analyze_flow */
int inv_move_labels_member(const unsigned char *dest, const unsigned char *source, const unsigned int *from_action, int drop_user,
                           const unsigned int *const *before, int count, int pending, const unsigned int *dest_head_before);
int inv_move_labels(const unsigned char *dest, int drop_user, int *most);
int inv_find_dominators(const unsigned int *blocks, int *fresh);
int inv_lv_repair_action(const unsigned int *statement);
int inv_lv_repair_action_note(const char *text, unsigned int *word);
int inv_rd_solve(void);
int inv_lv_solve(void);
int inv_rpl_succ(const unsigned int *block, unsigned int from, unsigned int to, int value, int *ways, int max);
int inv_rpl_succ_member(const unsigned int *block, unsigned int from, unsigned int to, int value, const unsigned int *before, int count);
int inv_is_opc(int value, unsigned int *opcodes);
int inv_is_opc_holds(unsigned int opcode, int value);
int inv_ccm_get_expression_owner(const InvNode *expression, int flags, const void *source_record, const unsigned int *value);
/* batch 40: analyze_flow */
typedef struct { const unsigned int *head, *tail, *before_merge, *next; int marker; } InvSplitTail;
int inv_rd_propagate(const unsigned int *first_block, unsigned int value);
int inv_rd_solve_loop(unsigned int record, unsigned int block, int value);
int inv_lv_propagate(const unsigned int *first_block, int value);
int inv_lv_solve_loop(unsigned int record, unsigned int block, int value);
int inv_lv_solve_loop_note(const char *text, long *word);
int inv_variable_owner(int flags, const unsigned int *source_record, const unsigned int *value);
int inv_set_owner_access(const unsigned char *owner, int kind, const unsigned int *pair, const InvNode *expression, const unsigned int *second_pair);
int inv_live_at_exit_holds(const unsigned int *record, int value);
int inv_uses_def_class_holds(const unsigned int *record, const unsigned int *uses, int value);
int inv_split_tail(const unsigned int *block, const unsigned int *merge, const unsigned int *value, InvSplitTail *before);
int inv_rd_block_masks(const unsigned int *block, const unsigned int *accumulated, const unsigned int *work_mask);
int inv_lv_block_masks(const unsigned int *block, const unsigned int *first_mask, const unsigned int *second_mask, const unsigned int *work_mask);
int inv_operand_cost_holds(const InvNode *node, int has_payload, unsigned int payload, const int *cost_pair, int value);
int inv_remove_code_member(const unsigned char *block, const unsigned int *from_action, int had_code, const unsigned int *const *before, int count,
                           const unsigned int *const *uses, const int *use_counts, int value);
/* batch 41: analyze_flow */
typedef struct
{
  const unsigned int *last_child, *next, *predecessor, *current;   /* the last child, the loop's sibling, its predecessor, DAT_004b867c before */
  const unsigned int *const *lists;                                /* the walked blocks' loop lists (+0x88) before */
  const unsigned char *unflagged;                                  /* the walked blocks without flag 0x400 before */
  int walked;
  const unsigned int *levels;                                      /* the children's levels (+0x14) before, depth first */
  int level_count;
} InvDissolveLoop;
int inv_dissolve_loop(const unsigned int *loop, InvDissolveLoop *derived);
int inv_dissolve_loop_member(const unsigned int *record, const unsigned int *loop, const InvDissolveLoop *before);
typedef struct
{
  int steps;                                /* the chain's blocks chain[0..steps], chain[steps] the end */
  const unsigned int *const *chain;
  const int *jumps;                         /* each step a jump (1) or a fall (0) */
  const unsigned int *const *lists;         /* each source's actions before, one after another */
  const int *list_counts, *pending;         /* their numbers, bb_aire's pending labels */
  const unsigned int *head_before;          /* the end's head before */
  const unsigned int *counts_before;        /* the chain's predecessor counts (+8) before */
} InvEmptyChain;
int inv_merge_empty_chain_member(const unsigned int *block, const unsigned int *value, const InvEmptyChain *before);
/* batch 42: analyze_flow */
int inv_note_variable_use(const void *context, const unsigned int *source_record, const unsigned int **use_out, unsigned char *count_before);
int inv_queue_by_def_class_holds(const unsigned int *record, int value, const unsigned int **tail_before);
int inv_lv_local_sets(const unsigned int *first_block, unsigned int value);
int inv_rd_local_sets(const unsigned int *first_block, unsigned int value);
typedef struct
{
  int marker;                                   /* the block's end kind before */
  const unsigned int *target;                   /* its target (+0x28) before */
  int target_count, branch_count;               /* the target's and the branch's predecessor counts (+8) before */
  const unsigned int *pred_chunk;               /* sub_pred's place in the successor's chunks */
  unsigned int pred_slot;
  int had_code;                                 /* the code flag (0x10) before */
  const unsigned int *const *actions;           /* the actions from the merge action before */
  int count;
  const unsigned int *const *uses;              /* the removed records' uses, in order */
  const int *use_counts;
  const unsigned int *branch_head;              /* the branch's head before */
} InvRedirectTail;
int inv_redirect_tail_member(const unsigned int *block, const unsigned int *merge, const unsigned int *branch, const unsigned int *value, const InvRedirectTail *before);
typedef struct
{
  const unsigned int *const *uses;              /* the context's uses before, in order */
  int use_count;
  const unsigned int *const *free;              /* the free list's first entries before */
  int free_count, free_complete;
} InvAsmOperands;
int inv_note_asm_operands_member(const void *context, const unsigned int *operands, int value, const InvAsmOperands *before);
/* batch 43: analyze_flow */
int inv_requeue_def_class_one_member(const unsigned int *block, int value, const unsigned char *classes_before, int count);
int inv_move_invariant(const unsigned int *block, const unsigned int *item, unsigned int value);
/* batch 44: analyze_flow */
typedef struct
{
  int blocks;                               /* the function's blocks (the flow chain) */
  const unsigned int *const *block;
  const unsigned int *flags, *lists, *links;   /* their +4, +0x88, +0x84 words before */
  int loops;                                /* the loop records (the tree's, the lists') */
  const unsigned int *const *loop;
  const unsigned int *words;                /* per loop its words 0, 1, 2, 5 before */
  const unsigned int *roots, *current;      /* DAT_004bd610, DAT_004b867c before */
} InvNaturalLoop;
int inv_add_natural_loop_member(const unsigned int *header, const unsigned int *back, const unsigned int *made, unsigned int value, const InvNaturalLoop *before);
/* batch 45: analyze_flow */
int inv_operand_cost_value(const InvNode *node, int has_payload, unsigned int *payload, int *cost_pair);
int inv_object_owner(const InvNode *node, const unsigned int *value);
int inv_find_back_edges(const unsigned int *first, const unsigned int **pairs, int max);
int inv_find_extent_holds(const unsigned int *result, const unsigned char *first_block, const unsigned char *second_block);
int inv_find_loops(const unsigned int *first, const unsigned int **calls, int max, int *count);
/* batch 48: analyze_flow */
enum
{
  INV_RFIND_OWNER = 1, INV_RFIND_MULTIPLICITY, INV_RFIND_RELATED, INV_RFIND_ROUTING_BOTH, INV_RFIND_ROUTING, INV_RFIND_RELATED_BOTH,
  INV_RFIND_COUNT_TYPE, INV_RFIND_COUNT_25, INV_RFIND_COUNT_26, INV_RFIND_COUNT_27
};
typedef struct { int kind; unsigned int a, b, c; } InvRfindCall;          /* a call rfind_objects makes, its arguments (an owner's value in b) */
typedef struct { int present; unsigned int alias_class; int counter26; } InvRfindUse;   /* the handle's class use before */
int inv_rfind_objects(const InvNode *node, int a2, int a3, const InvNode *a4, int a5, int a6, const InvRfindUse *use_before, const unsigned int *owners, int owner_count,
                      InvRfindCall *out, int max, int *count);
/* batch 49: analyze_flow */
enum { INV_PREHEADER_SUB = 1, INV_PREHEADER_ADD_PRED, INV_PREHEADER_RPL, INV_PREHEADER_ADDS, INV_PREHEADER_ORDINAL, INV_PREHEADER_MARK, INV_PREHEADER_ADD_MEMBER };
typedef struct { int kind; unsigned int a, b, c, value; } InvPreheaderCall;   /* a call add_preheader makes, its arguments and value */
typedef struct
{
  const unsigned int *chain_predecessor;              /* the header's chain predecessor (by word 0) */
  int pred_count, chunk_count;                        /* the header's predecessors before, in chunk order */
  const unsigned int *const *preds;
  const int *chunk_sizes;
  const unsigned char *pred_markers;                  /* their end kinds (+0x24) and next words before */
  const unsigned int *const *pred_nexts;
  unsigned int reverse_next, parent, sibling, tree_previous, depth;   /* the header's +0x44, +0x4c, +0x54, its tree predecessor, +0x58 before */
  int loop_count;                                     /* the loops from the loop's parent up: headers and flags before */
  const unsigned int *loop_headers;
  const unsigned char *loop_flags;
} InvPreheader;
int inv_add_preheader_member(const unsigned int *first, const unsigned int *loop, const unsigned int *value, const InvPreheader *before, const InvPreheaderCall *calls, int count);
typedef struct { int kind; const void *item; const InvNode *tree; int a2, a3; const InvNode *a4; int a5, a6, value; } InvRefindCall;   /* refind_item_objects' calls */
int inv_refind_item_objects(const void *item, const InvNode *tree, int value, const InvRefindCall *calls, int count);
int inv_find_fold_use_holds(const unsigned int *item, const unsigned int *use, const unsigned int *found, int a4, int value);
enum { INV_OBJ_AN_REFIND = 1, INV_OBJ_AN_ASM, INV_OBJ_AN_CLEAR, INV_OBJ_AN_NOTE_VARIABLE };
typedef struct { int kind; const void *handle; unsigned int argument; int value; } InvObjAnCall;   /* find_obj_an's calls */
int inv_find_obj_an(const unsigned char *block, const unsigned int *action, InvObjAnCall *calls, int max, int *count);
enum { INV_DEAD_EFFECTS = 1, INV_DEAD_REFIND, INV_DEAD_BBC, INV_DEAD_LV_ACTION, INV_DEAD_LV_BLOCK };
typedef struct { int kind; unsigned int a, b, value; } InvDeadCall;                      /* deadcode_removal's calls */
typedef struct { const unsigned int *item, *uses; int kind; unsigned int tree; } InvDeadItem;   /* an item before: its uses head, action kind and tree */
int inv_deadcode_removal_member(const unsigned int *first, const unsigned int *emptied, int value, const InvDeadItem *items, int item_count, const InvDeadCall *calls, int count);
enum { INV_DRIVER_OBJ_AN = 1, INV_DRIVER_ADJUST, INV_DRIVER_LV_ACTION, INV_DRIVER_FIND_INDIRECT, INV_DRIVER_APPEND, INV_DRIVER_INDEXED, INV_DRIVER_ABSORB, INV_DRIVER_LV_BLOCK,
       INV_DRIVER_ACTS, INV_DRIVER_MERGE_RECORD, INV_DRIVER_STATEMENT_BINDING, INV_DRIVER_OBJREF, INV_DRIVER_BIND_USE_LIFE,
       INV_DRIVER_DESCRIPTOR, INV_DRIVER_NEXT_PARAMETER, INV_DRIVER_JUMP_TARGET, INV_DRIVER_IAN_ENTRY, INV_DRIVER_SIZEOF, INV_DRIVER_NEXT_MEMBER,
       INV_DRIVER_UNGET_WORDS, INV_DRIVER_LABEL_SYMBOL, INV_DRIVER_LABEL_ACTION, INV_DRIVER_BB_BEG, INV_DRIVER_SUBTRACT, INV_DRIVER_HASH,
       INV_DRIVER_ALIAS, INV_DRIVER_CREATE_SYMBOL, INV_DRIVER_INSTALL, INV_DRIVER_FIND_MEMBER, INV_DRIVER_MARK_ALIASING, INV_DRIVER_MARK_USING,
       INV_DRIVER_LISTING, INV_DRIVER_RESTORE_TEXT, INV_DRIVER_ACT_HANDLE, INV_DRIVER_FIND_BINDING, INV_DRIVER_UNLINK,
       INV_DRIVER_DERIVATION_KIND, INV_DRIVER_COPY_DERIVATIONS, INV_DRIVER_SET_DERIVATION, INV_DRIVER_SET_DERIVATION_AT, INV_DRIVER_BINDING_OR_LOOKUP,
       INV_DRIVER_FIND_SYMBOL, INV_DRIVER_DERIVATION_KIND0, INV_DRIVER_MAKE_POINTER, INV_DRIVER_BBL_BEG, INV_DRIVER_REBUILD_ITEMS,
       INV_DRIVER_HASCODE, INV_DRIVER_ARGUMENT_SEQUENCE, INV_DRIVER_PUSHES_FLAGGED, INV_DRIVER_TYPE_CLASS, INV_DRIVER_FLOAT_ALLOWED,
       INV_DRIVER_GETC, INV_DRIVER_SPILL_TEXT, INV_DRIVER_SRC_PUSH, INV_DRIVER_FINISH_TEXT, INV_DRIVER_IDENTITY,
       INV_DRIVER_SAME_EXPRESSION, INV_DRIVER_ADD_OREFS, INV_DRIVER_VFREE, INV_DRIVER_INIT_TAIL, INV_DRIVER_NEW_BLOCK, INV_DRIVER_CLEAR_GLOBALS,
       INV_DRIVER_REUSE_CLEAR, INV_DRIVER_GET_LIFE, INV_DRIVER_SCRATCH, INV_DRIVER_SHIFT, INV_DRIVER_BINDING_AT_OR_NEW,
       INV_DRIVER_ORDER_DOMINATORS, INV_DRIVER_FIND_LOOPS, INV_DRIVER_BV_OR, INV_DRIVER_BV_NEW, INV_DRIVER_BV_SET, INV_DRIVER_BV_COUNT,
       INV_DRIVER_OUTER_SCOPE, INV_DRIVER_COPY_LINKS, INV_DRIVER_ISPVOL, INV_DRIVER_QUALIFIER, INV_DRIVER_IS_FUNCTION, INV_DRIVER_NOTE_SUBEXPRESSION,
       INV_DRIVER_HOME_UNUSED, INV_DRIVER_COMMON_BINDING, INV_DRIVER_REMOVE_LIFE, INV_DRIVER_BV_SUB, INV_DRIVER_FREE_BITMAP,
       INV_DRIVER_ITEM_TREE, INV_DRIVER_CONTAINS_CONDITIONAL, INV_DRIVER_SINGLE_USE, INV_DRIVER_SCAN_EXP, INV_DRIVER_MARK_ITEM,
       INV_DRIVER_TYPE_SIZE, INV_DRIVER_TYPE_ALIGNMENT, INV_DRIVER_PROMOTION, INV_DRIVER_BASE_CODE, INV_DRIVER_ENUM_KIND, INV_DRIVER_LOW_PART,
       INV_DRIVER_PARAM_DECL, INV_DRIVER_STRUCT_DESCRIPTOR, INV_DRIVER_NOMINAL_UNFLAGGED, INV_DRIVER_PLAIN_TAGGED, INV_DRIVER_NEW_SCOPED,
       INV_DRIVER_REPLACE_DESCRIPTOR, INV_DRIVER_STACK_TOP_MODE, INV_DRIVER_PUSH_NUMBERED, INV_DRIVER_MODE_WORD, INV_DRIVER_ALLOCATE_OFFSET,
       INV_DRIVER_FLUSH_BITS, INV_DRIVER_ADD_MEMBER, INV_DRIVER_LINE_COMMENTS, INV_DRIVER_CHAR_LINE, INV_DRIVER_HEX_DIGIT,
       INV_DRIVER_OCTAL_DIGIT, INV_DRIVER_DECODE_CHAR, INV_DRIVER_TOK_BEGIN, INV_DRIVER_TOK_CHR,
       INV_DRIVER_SUCCESSOR, INV_DRIVER_HOME_FITS, INV_DRIVER_SET_IAN_KIND, INV_DRIVER_SLIDE, INV_DRIVER_RECORD_EVENT, INV_DRIVER_TAGGED,
       INV_DRIVER_SCLIFE, INV_DRIVER_START_TOKEN, INV_DRIVER_SKIP_WHITE, INV_DRIVER_SCAN_QUOTED, INV_DRIVER_SCAN_NUMBER, INV_DRIVER_DIALECT,
       INV_DRIVER_SCAN_TOKEN, INV_DRIVER_EXPECT_OPEN, INV_DRIVER_EXPECT_CLOSE, INV_DRIVER_ALIGN_CEILING, INV_DRIVER_COPY_STRING, INV_DRIVER_DECIMAL, INV_DRIVER_SET_LINE,
       INV_DRIVER_PRAGMA_HANDLER, INV_DRIVER_LINE_DIRECTIVE, INV_DRIVER_DUPLICATE, INV_DRIVER_MAKE_INDIRECTION, INV_DRIVER_PUSH_SAME, INV_DRIVER_SELECT_TABLE, INV_DRIVER_BASENAME, INV_DRIVER_RECORD_EXISTING,
       INV_DRIVER_NEXT_TOKEN, INV_DRIVER_UNGET_TOKEN, INV_DRIVER_CLOSE_LABELLED, INV_DRIVER_DECAY,
       INV_DRIVER_PREPARE_RECORD, INV_DRIVER_INVALIDATE_MASK,
       INV_DRIVER_NARROW_WIDTH, INV_DRIVER_PAIR_WIDTH, INV_DRIVER_MIN5,
       INV_DRIVER_CHOOSE_NARROW, INV_DRIVER_CHOOSE_OFFSET, INV_DRIVER_ENCODED_COUNT,
       INV_DRIVER_FIND_TARGET, INV_DRIVER_TRGT_INIT, INV_DRIVER_ENCODED_RECORD,
       INV_DRIVER_SET_COUNT, INV_DRIVER_UNMARK,
       INV_DRIVER_FP_MULTIPLY, INV_DRIVER_FP_DIVIDE, INV_DRIVER_FILE_ACCESS,
       INV_DRIVER_MESSAGE12, INV_DRIVER_FIND_FLAGGED,
       INV_DRIVER_APPEND_RECORD, INV_DRIVER_FIND_PATH, INV_DRIVER_PROCESS_PRAGMA, INV_DRIVER_HASHED_NAME,
       INV_DRIVER_CONVERT, INV_DRIVER_SYMBOL_REF, INV_DRIVER_WALK_TEMPS, INV_DRIVER_MATERIALIZE, INV_DRIVER_TRACK_EXPR, INV_DRIVER_CRUNCH,
       INV_DRIVER_ARITH_CODE, INV_DRIVER_BINARY_FOLDED, INV_DRIVER_CLAIM, INV_DRIVER_IS_SCALAR,
       INV_DRIVER_IS_FLOATING, INV_DRIVER_SPILL_ALL, INV_DRIVER_TEST_CONDITION, INV_DRIVER_CLEAR_JUMP, INV_DRIVER_LABEL_LINE, INV_DRIVER_FIND_REUSED,
       INV_DRIVER_CLAIM_TREE, INV_DRIVER_TMPREG, INV_DRIVER_RELEASE_TREE, INV_DRIVER_IS_INTEGER, INV_DRIVER_BINARY_CONVERTED, INV_DRIVER_REG_CONVERSION,
       INV_DRIVER_MATCH_RULES, INV_DRIVER_CONSTRUCT, INV_DRIVER_COPY_NODE, INV_DRIVER_MEMBER_OFFSET,
       INV_DRIVER_SYMBOL_NODE, INV_DRIVER_NORMALIZE, INV_DRIVER_MAKE_UNARY, INV_DRIVER_TYPES_COMPATIBLE, INV_DRIVER_CLONE, INV_DRIVER_NEGATE_FP,
       INV_DRIVER_FIND_REGISTER, INV_DRIVER_ALLOCATE_ENTRY, INV_DRIVER_PUSH_ENTRY,
       INV_DRIVER_CRUNCH_STATE, INV_DRIVER_IS_BIT_FIELD, INV_DRIVER_IS_ARITHMETIC, INV_DRIVER_IS_POINTER, INV_DRIVER_BIT_FIELD_KIND, INV_DRIVER_TYPED_CONSTANT,
       INV_DRIVER_LOGICAL_NOT, INV_DRIVER_NODE_CONSTRUCT,
       INV_DRIVER_INT_CONSTANT, INV_DRIVER_MAKE_NODE, INV_DRIVER_POWER_OF_TWO, INV_DRIVER_NONZERO, INV_DRIVER_TYPES_ASSIGNABLE, INV_DRIVER_INTEGER_TYPE_LIKE,
       INV_DRIVER_CONVERT_FOR_ADDRESS, INV_DRIVER_MAKE_NEGATE, INV_DRIVER_SELECT_SECTION, INV_DRIVER_BEGIN_DROP, INV_DRIVER_END_DROP, INV_DRIVER_BEGIN_SAVED,
       INV_DRIVER_MAKE_ASSIGNMENT,
       INV_DRIVER_READS_VOLATILE, INV_DRIVER_TRKREG, INV_DRIVER_ALIAS_MERGE, INV_DRIVER_TREE_USES,
       INV_DRIVER_TEMP_LISTS, INV_DRIVER_SLOT_MATCHES, INV_DRIVER_CHOOSE, INV_DRIVER_EXPAND, INV_DRIVER_BIND_SPECIAL,
       INV_DRIVER_INTEGER_KIND, INV_DRIVER_NARROW_COMPARE, INV_DRIVER_FORMAT12, INV_DRIVER_FP_COMPARE,
       INV_DRIVER_SOURCE_STREAM, INV_DRIVER_PRESUMED, INV_DRIVER_KEYWORD_BUCKETS, INV_DRIVER_GET_TOKEN, INV_DRIVER_IS_ABSOLUTE, INV_DRIVER_BASENAME_OFFSET,
       INV_DRIVER_STEM_END, INV_DRIVER_FIND_EXECUTABLE, INV_DRIVER_ENV_VALUE,
       INV_DRIVER_MAKE_TEMPORARY, INV_DRIVER_COPY_TREE, INV_DRIVER_INSERT_EXPRESSION, INV_DRIVER_REFIND_OBJECTS,
       INV_DRIVER_ENCODE_CLASS,
       INV_DRIVER_OPEN_FILE, INV_DRIVER_STREAM_SIZE, INV_DRIVER_ALLOCATE, INV_DRIVER_READ_FULLY, INV_DRIVER_CLOSE_STREAM, INV_DRIVER_NEXT_OPTION,
       INV_DRIVER_PARSE_TARGET, INV_DRIVER_RESERVE_OPTION, INV_DRIVER_SET_WORD,
       INV_DRIVER_TARGET_NAME, INV_DRIVER_INIT_CLASS_MASKS,
       INV_DRIVER_ALLOCATE36, INV_DRIVER_SCAN_BLOCK, INV_DRIVER_PROMOTE, INV_DRIVER_CSE_REPLACE, INV_DRIVER_LISTING_LINE,
       INV_DRIVER_PEEK_TOKEN, INV_DRIVER_EXPECT_TOKEN, INV_DRIVER_ACCEPT_BRACE, INV_DRIVER_CLOSE_BRACES, INV_DRIVER_ERROR_RESYNC,
       INV_DRIVER_SET_PROGRAM_PATH, INV_DRIVER_REPORT_CONTEXT, INV_DRIVER_CONDITION_CODE, INV_DRIVER_EMIT_JUMP, INV_DRIVER_STATEMENT_POSITION, INV_DRIVER_PENDING_LABEL,
       INV_DRIVER_INIT_OPCODE_CLASSES, INV_DRIVER_INIT_INTEGER_KINDS, INV_DRIVER_INIT_PARENT_RULES, INV_DRIVER_INTEGER_TYPE_OF_SIZE, INV_DRIVER_INIT_TARGET,
       INV_DRIVER_SET_RULE_MODE,
       INV_DRIVER_ZERO_DOUBLE, INV_DRIVER_SCALE, INV_DRIVER_FP_ADD,
       INV_DRIVER_NEW_DATA_STRING, INV_DRIVER_BEGIN_CHAR, INV_DRIVER_NEXT_CHAR, INV_DRIVER_FOLD_WIDTH, INV_DRIVER_INSERT_TAIL,
       INV_DRIVER_NEW_ASM, INV_DRIVER_APPEND_ASM, INV_DRIVER_SAVE_TEXT, INV_DRIVER_SPLIT_ASM, INV_DRIVER_TERMINATE_TEXT, INV_DRIVER_ADD_ASM,
       INV_DRIVER_FIND_SYMBOL_OF_TYPE, INV_DRIVER_ISFCNCD, INV_DRIVER_FCNARGTYP, INV_DRIVER_NEW_NAME_ID,
       INV_DRIVER_IS_BYTE_POINTER, INV_DRIVER_MUL_CONSTANT, INV_DRIVER_FITS_KIND, INV_DRIVER_EFFECTS_OF, INV_DRIVER_HAS_SIDE_EFFECTS,
       INV_DRIVER_KIND8, INV_DRIVER_DIAG_CONTEXT, INV_DRIVER_CONSTANT_FITS, INV_DRIVER_ASSIGNMENT_CONVERSION,
       INV_DRIVER_COMPLEMENT, INV_DRIVER_SINGLE_BIT,
       INV_DRIVER_KIND16, INV_DRIVER_FP_CONVERSION_CHECK, INV_DRIVER_REGISTER_FITS, INV_DRIVER_NARROW_FLOAT, INV_DRIVER_SCALAR_PAIR,
       INV_DRIVER_POINTER_CLASS_FOLD, INV_DRIVER_POINTER_FOLD, INV_DRIVER_UNARY_PLUS, INV_DRIVER_INCREMENT,
       INV_DRIVER_IS_VOID, INV_DRIVER_MAKE_TERNARY, INV_DRIVER_CONDITIONAL_NODE, INV_DRIVER_CALL_ARGUMENT,
       INV_DRIVER_FORMAT1B, INV_DRIVER_TYPED_NODE, INV_DRIVER_BCALL, INV_DRIVER_LOCAL_DATA, INV_DRIVER_MAKE_REGISTER, INV_DRIVER_FRAME_OFF,
       INV_DRIVER_REPL_PARAM, INV_DRIVER_VARIABLE_ADDRESS, INV_DRIVER_REWRITE_USE, INV_DRIVER_SOURCE_LOOKUP, INV_DRIVER_REPL_AUTO,
       INV_DRIVER_REPL_TREE, INV_DRIVER_REPL_LOCAL, INV_DRIVER_FOLD_CONSTANT_NODE, INV_DRIVER_IS_REFERENCE, INV_DRIVER_EVAL_EN,
       INV_DRIVER_MARK_FLAG2, INV_DRIVER_FIND_SINGLE, INV_DRIVER_SAME_CLASS, INV_DRIVER_FOLD_INTERMEDIATE, INV_DRIVER_FOLD_EXP, INV_DRIVER_FOLD_COMPLEX,
       INV_DRIVER_FOLDABLE_LEAF, INV_DRIVER_FIRST_SAME, INV_DRIVER_FOLD_CONSTANTS, INV_DRIVER_SOLE_DEF, INV_DRIVER_FOLDABLE_DEF, INV_DRIVER_FIND_FOLD_USE,
       INV_DRIVER_FOLD_LAST, INV_DRIVER_COPY_IAN, INV_DRIVER_REFRESH_MOVED, INV_DRIVER_CAN_FOLD_COMPLEX, INV_DRIVER_IS_FOLD_INTER, INV_DRIVER_FOLD_EXPRESSIONS,
       INV_DRIVER_SYMBOL_VALUE, INV_DRIVER_OPT_RECUR, INV_DRIVER_TAIL_RECURSION, INV_DRIVER_QUERY_SELECTOR, INV_DRIVER_COUNT_NODES, INV_DRIVER_CHKCON,
       INV_DRIVER_CHKFCON, INV_DRIVER_FRAME_FIT, INV_DRIVER_RELEASE_TEXT, INV_DRIVER_RULE_EXPAND, INV_DRIVER_RESET_ONCE, INV_DRIVER_FOLD_EXPRESSIONS_ALL,
       INV_DRIVER_COPY48, INV_DRIVER_COPY8, INV_DRIVER_SIMPLE_ADDRESS, INV_DRIVER_FITS_REGISTER, INV_DRIVER_SELECT_RESULT, INV_DRIVER_REMOVE_SIDES,
       INV_DRIVER_BASE_STEP, INV_DRIVER_PUSH_MODE, INV_DRIVER_POP_MODE, INV_DRIVER_TYPE_REF, INV_DRIVER_ADD_DERIVATION, INV_DRIVER_ADD_BASE, INV_DRIVER_ADD_NAME,
       INV_DRIVER_ADD_REGISTERS, INV_DRIVER_ENTRY_COUNT, INV_DRIVER_MASK_COST, INV_DRIVER_ARGUMENT_COUNT, INV_DRIVER_ENCODE_ARGUMENTS, INV_DRIVER_TOOBJ,
       INV_DRIVER_EMIT_SOURCE, INV_DRIVER_TARGET_OPTIONS, INV_DRIVER_OPEN_OUTPUT, INV_DRIVER_UNIT_STEP, INV_DRIVER_BEGIN_UNIT,
       INV_DRIVER_SIGNED_DECIMAL, INV_DRIVER_CLOSE_UNIT, INV_DRIVER_BB_AEN_BLK, INV_DRIVER_BB_EBCC, INV_DRIVER_HOIST, INV_DRIVER_COND_VALUE,
       INV_DRIVER_ADD_STMT, INV_DRIVER_APPEND_EXPRESSION, INV_DRIVER_BB_IEXP, INV_DRIVER_COUNT_OCC, INV_DRIVER_CONSTANT_CONDITION, INV_DRIVER_SVSTK_PUSH,
       INV_DRIVER_SVSTK_POP, INV_DRIVER_BBL_SPLIT, INV_DRIVER_BBL_EBCC, INV_DRIVER_BBL_AEXP, INV_DRIVER_SPLIT_TREE, INV_DRIVER_SPLIT_SEQUENCE, INV_DRIVER_MAKE_ADDRESS,
       INV_DRIVER_SPLIT_CONDITIONAL, INV_DRIVER_GENSYM, INV_DRIVER_ADD_DATA_SPACE, INV_DRIVER_FOLD_STEP, INV_DRIVER_OPT_FOLD,
       INV_DRIVER_FOLD_BRANCHES, INV_DRIVER_ANALYZE_FLOW, INV_DRIVER_FRAME_SLOT, INV_DRIVER_CLOSED_SPILL, INV_DRIVER_OPEN_SPILL, INV_DRIVER_SPILL_SET,
       INV_DRIVER_RELEASE_REGISTER, INV_DRIVER_ASSIGN_BIT_FIELD, INV_DRIVER_REUSE_MATCHES, INV_DRIVER_REUSE_VALUE, INV_DRIVER_INVALIDATE_DEPENDENCY,
       INV_DRIVER_ACCEPTS_REGISTER, INV_DRIVER_COUNT_REQUIRED, INV_DRIVER_MAKE_REGISTER_LOAD, INV_DRIVER_INST, INV_DRIVER_MATCH_PUBLISHED, INV_DRIVER_WALK_CONFLICT,
       INV_DRIVER_LOAD, INV_DRIVER_SIMPLE_OPERAND, INV_DRIVER_CLOSE_CALL_SPILLS, INV_DRIVER_SAVE_REGISTERS, INV_DRIVER_RESTORE_REGISTERS, INV_DRIVER_RPUTS,
       INV_DRIVER_CHECK_OUTPUT, INV_DRIVER_INVALIDATE_REUSE, INV_DRIVER_INVALIDATE_MEMORY, INV_DRIVER_TRKADD, INV_DRIVER_INVALIDATE_FLAGGED,
       INV_DRIVER_STRIP_OPERATORS, INV_DRIVER_TREE_HAS_19, INV_DRIVER_SPLIT_COMPOUND, INV_DRIVER_TEST_BIT_FIELD, INV_DRIVER_DIRECT_OPERAND,
       INV_DRIVER_TEMPORARY_REGISTER, INV_DRIVER_MAKE_REGISTER_STORE, INV_DRIVER_MATCH_AUXILIARY, INV_DRIVER_ANY_RULE_FREE, INV_DRIVER_RULE_SUPPORTS,
       INV_DRIVER_GET_STATE, INV_DRIVER_JUMP_PAIR_FIRST, INV_DRIVER_JUMP_PAIR_SECOND, INV_DRIVER_BINARY_FLOAT, INV_DRIVER_UNARY_NONE, INV_DRIVER_UNARY_FLOAT,
       INV_DRIVER_LOWER_SELECTOR, INV_DRIVER_CONDITION_RULES, INV_DRIVER_ALTERNATE_RULES, INV_DRIVER_CONDITION_PREP_RULES, INV_DRIVER_ARM_RESULT_RULE,
       INV_DRIVER_IS_ADDRESS_REGISTER, INV_DRIVER_END_SAVED, INV_DRIVER_INTEGER_CLASS, INV_DRIVER_FORMAT_NUMBER, INV_DRIVER_PRAGMA_WARNING,
       INV_DRIVER_OPERAND_REUSABLE, INV_DRIVER_CRUNCH_OPERANDS, INV_DRIVER_FLOAT_LABEL, INV_DRIVER_JUMP_ON_CONDITION, INV_DRIVER_NEGATE_IN_PLACE,
       INV_DRIVER_EMIT_LABEL, INV_DRIVER_STACK_POP, INV_DRIVER_CALL_CLOBBERS, INV_DRIVER_COST_THRESHOLD, INV_DRIVER_WEIGHTED_COST, INV_DRIVER_AVAIL_ASN,
       INV_DRIVER_ALLOCATE_RULE_REGISTER, INV_DRIVER_CONSUME_PARENT_COST, INV_DRIVER_RECORD_ALLOCATION, INV_DRIVER_BB_ACEXP, INV_DRIVER_MARK_REGISTER_LIVES,
       INV_DRIVER_ALLOC_EXPRESSION, INV_DRIVER_ALLOC_PARAM, INV_DRIVER_ALLOC_LOCVAR, INV_DRIVER_COST_ORDER_LOWER, INV_DRIVER_COST_ORDER_RAISE,
       INV_DRIVER_MAKE_LIFETIMES, INV_DRIVER_GROUP_DISJOINT, INV_DRIVER_ALLOCFREQ, INV_DRIVER_SYM_TO_OBJN, INV_DRIVER_ALLOC_REG_SCOPE, INV_DRIVER_MARK_FRAME_LIVES,
       INV_DRIVER_BV_CMP, INV_DRIVER_ALLOC_REGISTER_BINDING, INV_DRIVER_BV_CPY, INV_DRIVER_REPL_ACTIONS, INV_DRIVER_GET_IAN_ASN, INV_DRIVER_OPT_FREQ,
       INV_DRIVER_CODEXP, INV_DRIVER_SWITCH_RANGE, INV_DRIVER_SWITCH_PREPARE, INV_DRIVER_SWITCH_LINEAR, INV_DRIVER_SWITCH_DIRECT, INV_DRIVER_EMIT_SWITCH,
       INV_DRIVER_SWITCH_SCORE, INV_DRIVER_EMIT_COND_BRANCH, INV_DRIVER_T_GDIRECT, INV_DRIVER_EMIT_DEFAULT, INV_DRIVER_EMIT_CASE, INV_DRIVER_BUILD_CASE_TABLE,
       INV_DRIVER_TRAILING_ZEROS, INV_DRIVER_PUT_STMT_LABEL, INV_DRIVER_SWITCH_RULES, INV_DRIVER_GENASM, INV_DRIVER_BLOCK_COUNT_EXPECTED,
       INV_DRIVER_COPY_SOURCE_LINES, INV_DRIVER_OPEN_LISTING, INV_DRIVER_PUSH_LISTING, INV_DRIVER_POP_LISTING, INV_DRIVER_PUT_DATA_LINE, INV_DRIVER_PUT_STK,
       INV_DRIVER_ALLOC_BLOCK16, INV_DRIVER_PUT_DATA_DIRECTIVE, INV_DRIVER_MARK_AWAITING, INV_DRIVER_RECORD_STATEMENT_ALLOCATION, INV_DRIVER_EMIT_DATA_WORD,
       INV_DRIVER_EMIT_FLOAT, INV_DRIVER_EMIT_FOLDED_EXIT, INV_DRIVER_PUT_EXPORT, INV_DRIVER_PUT_INTERNAL_LABEL, INV_DRIVER_EMIT_LABELLED_BLOCK,
       INV_DRIVER_EMIT_BIT_FILL, INV_DRIVER_REGISTER_TEXT, INV_DRIVER_PRINT_TREE, INV_DRIVER_DEBUG_LINE_WANTED, INV_DRIVER_SAVE_REUSE, INV_DRIVER_RESTORE_REUSE,
       INV_DRIVER_GENBLK, INV_DRIVER_FLUSH_UNIT, INV_DRIVER_INIT_GENERATION, INV_DRIVER_SET_REGION, INV_DRIVER_SET_MODE,
       INV_DRIVER_PARSE_NESTED, INV_DRIVER_PARSE_OPERATOR, INV_DRIVER_PARSE_POSTFIX, INV_DRIVER_PARSE_UNARY, INV_DRIVER_PARSE_EXPRESSION, INV_DRIVER_PARSE_COMMA,
       INV_DRIVER_PARSE_POSTFIX_VALUE, INV_DRIVER_PARSE_UNARY_VALUE, INV_DRIVER_PARSE_CONDITION, INV_DRIVER_CHECK_CONST, INV_DRIVER_EXTERNAL_DECLARATIONS,
       INV_DRIVER_DECLARATION_STATEMENT, INV_DRIVER_PARSE_DECLARED_TYPE, INV_DRIVER_PARSE_PARAMETER_TYPE,
       INV_DRIVER_APPLY_PENDING, INV_DRIVER_FILTER_OPERATOR, INV_DRIVER_ADDRESS_OF, INV_DRIVER_ADDRESS_OF_FUNCTION, INV_DRIVER_PARSE_TYPE_SPECIFIERS,
       INV_DRIVER_IS_768, INV_DRIVER_STRING_DATA, INV_DRIVER_ADD_DATA_PAD, INV_DRIVER_ADD_DATA_INT, INV_DRIVER_ADD_DATA_ADDRESS, INV_DRIVER_SYMBOL_TEXT,
       INV_DRIVER_COMPLETE_DESCRIPTOR, INV_DRIVER_NODE_ALLOCATE, INV_DRIVER_PARSE_INITIALIZER_ELEMENT, INV_DRIVER_INITIALIZE_SCALAR, INV_DRIVER_INITIALIZE_ARRAY,
       INV_DRIVER_INITIALIZE_STRUCT, INV_DRIVER_LAYOUT_INITIALIZER, INV_DRIVER_ADJUST_PARAMETER, INV_DRIVER_CLASS_REGISTER_FREE,
       INV_DRIVER_PARSE_PARAMETER_DECLARATIONS, INV_DRIVER_MAKE_TAGGED, INV_DRIVER_COPY_TOKEN_NAME, INV_DRIVER_FITS_SIGNED, INV_DRIVER_PARSE_ENUM_BODY, INV_DRIVER_COMPOUND_STATEMENT, INV_DRIVER_COMPILE_UNIT,
       INV_DRIVER_COMPILE_PASS, INV_DRIVER_PARSE_PARAMETER_LIST, INV_DRIVER_PARSE_DECLARATOR, INV_DRIVER_DECLARATOR_ROW, INV_DRIVER_SLOT_FLAG,
       INV_DRIVER_ALLOCATE_TABLE, INV_DRIVER_SAVE_NAME, INV_DRIVER_RESTORE_NAME, INV_DRIVER_BEGIN_PARAMETER_SCOPE, INV_DRIVER_ADVANCE_COUNTER,
       INV_DRIVER_DECLARE_BIT, INV_DRIVER_PARSE_MEMBER_DECLARATIONS, INV_DRIVER_FIND_TYPEDEF, INV_DRIVER_FIND_DECLARED, INV_DRIVER_PUSH_NEW_SCOPE,
       INV_DRIVER_ADVANCE_SCOPE_STACK, INV_DRIVER_ADD_QUALIFIER, INV_DRIVER_FINISH_INITIALIZER, INV_DRIVER_ADD_DATA_LABEL, INV_DRIVER_ADD_OR_NOTE,
       INV_DRIVER_PARSE_DECLARATION_INITIALIZER, INV_DRIVER_PARSE_ASM, INV_DRIVER_DOFUNC, INV_DRIVER_MARK_PARAMETERS, INV_DRIVER_INITIALIZER_FOLLOWS,
       INV_DRIVER_DECLARE_IMPLICIT, INV_DRIVER_TYPEDEF_TAG, INV_DRIVER_ADD_LOCAL_DECL, INV_DRIVER_WARNING_ENABLED, INV_DRIVER_MAKE_VARIABLE_NODE,
       INV_DRIVER_NEW_VALUED_LABEL, INV_DRIVER_FITS_UNSIGNED, INV_DRIVER_COPY_NUMBER_TEXT, INV_DRIVER_DECIMAL_DOUBLE, INV_DRIVER_DOUBLE_IS_INFINITE,
       INV_DRIVER_DOUBLE_IS_DENORMAL,
       INV_DRIVER_SWITCH_SDIRECT, INV_DRIVER_T_GSDIRECT, INV_DRIVER_GEN_TABENTRY, INV_DRIVER_EMIT_VALUE_ENTRY, INV_DRIVER_SWITCH_LINEARS,
       INV_DRIVER_ADD_DATA_FLOAT, INV_DRIVER_DESCRIBE_TYPE, INV_DRIVER_WARNING2, INV_DRIVER_WARNING1, INV_DRIVER_WARNING_VALUES,
       INV_DRIVER_INTEGER_TO_DOUBLE, INV_DRIVER_DOUBLE_TO_INTEGER, INV_DRIVER_IMPLICIT_DERIVATIONS, INV_DRIVER_COPY_TOKEN_TEXT, INV_DRIVER_ADD_LISTED_NAME,
       INV_DRIVER_PUSH_BACK_TOKEN, INV_DRIVER_PUSH_FUNCTION_MODE, INV_DRIVER_POP_FUNCTION_MODE, INV_DRIVER_PARAMETER_BYTES,
       INV_DRIVER_APPLY_SWITCH_PRAGMA, INV_DRIVER_SET_DROP_LIMIT, INV_DRIVER_SET_ASM_DELIMITERS,
       INV_DRIVER_CONVERT_ARGUMENT, INV_DRIVER_SWITCH_BINARY, INV_DRIVER_WARNING_VALUE, INV_DRIVER_GLOBAL_REGISTER,
       INV_DRIVER_REGION_OPTION, INV_DRIVER_T_GROR, INV_DRIVER_HEADER_OPTION,
       INV_DRIVER_DERIVE_OUTPUT_NAME, INV_DRIVER_MEMORY_OPTION };
typedef struct { int kind; unsigned int a, b, c, d, e, value, out; } InvDriverCall;   /* a small driver's top calls (arguments, value, an out word) */
int inv_refresh_moved_objects(const unsigned char *block, const unsigned int *old_item, const unsigned int *new_item, const InvDriverCall *calls, int count);
int inv_find_block_objects(const unsigned char *block, int value, const InvDriverCall *calls, int count);
typedef struct { const unsigned int *use; unsigned int alias_class, owner; unsigned char b32, b33, b36; } InvAbsorbUse;   /* a walked item's use before */
typedef struct { const unsigned int *item; int first_use, use_count; } InvAbsorbItem;                                  /* a walked item: its uses in uses[] */
int inv_absorb_increment_member(const unsigned int *block, const unsigned int *item, const unsigned int *owner, int size, int backward, const InvNode *step,
                                int value, const InvAbsorbItem *items, int item_count, const InvAbsorbUse *uses, const InvDriverCall *calls, int count);
int inv_scrub_expressions_member(const unsigned int *first, int value, const unsigned char *kinds_before, int action_count, const InvDriverCall *calls, int count);
enum { INV_TAIL_FIND = 1, INV_TAIL_RECORD, INV_TAIL_SPLIT, INV_TAIL_REDIRECT };
typedef struct { int kind; unsigned int a, b, value; unsigned int extent[8]; } InvTailCall;   /* opt_tail's calls: find_extent (its extent), record_tail_match (the extent), split_tail, redirect_tail (the branch in extent[0]) */
typedef struct { const unsigned int *block; unsigned char exit_kind, flag6; unsigned int number; } InvTailPred;   /* a join's predecessor when its pool mark was taken */
typedef struct { int group_start; unsigned int words[8]; } InvTailMatch;   /* a group's match when the pool was freed */
typedef struct { const unsigned int *join; int first_pred, pred_count, first_match, match_count, groups, svstk; } InvTailJoin;
int inv_opt_tail_member(const unsigned int *first, int value, const InvTailJoin *joins, int join_count, const InvTailPred *preds, const InvTailMatch *matches,
                        const InvTailCall *calls, int count);
enum { INV_MIT_TEMP = 1, INV_MIT_COPY, INV_MIT_NODE, INV_MIT_CLEAR80, INV_MIT_IEXP, INV_MIT_REBUILD, INV_MIT_REFIND, INV_MIT_LV_BLOCK, INV_MIT_RD_BLOCK, INV_MIT_MOVE };
typedef struct { int kind; unsigned int a, b, c, d, value; } InvMitCall;   /* move_invar_temp's top calls */
typedef struct { const InvNode *tree; unsigned int right; char closed; const unsigned int *sets38; } InvMoveInvarTemp;   /* before: the tree, its right side, the flag, the item's +0x38 words */
int inv_move_invar_temp_member(const unsigned int *preheader, const unsigned int *item, unsigned int value, const InvMoveInvarTemp *before, const InvMitCall *calls, int count);
/* batch 59: analyze_flow */
enum { INV_LOOP_SIMPLE = 1, INV_LOOP_HAS7580, INV_LOOP_TREE, INV_LOOP_APPEND, INV_LOOP_UNLINK, INV_LOOP_CLEAR, INV_LOOP_QUEUE, INV_LOOP_REQUEUE, INV_LOOP_MARK,
       INV_LOOP_RELATION, INV_LOOP_ONLY_DEF, INV_LOOP_COVERED, INV_LOOP_LIVE_EXIT, INV_LOOP_LV_LOOP, INV_LOOP_MOVE, INV_LOOP_MOVE_TEMP, INV_LOOP_PREHEADER, INV_LOOP_RD_LOOP };
typedef struct { int kind, depth; unsigned int a, b, value, c; } InvLoopCall;   /* a call, its depth (0: the driver's own), its arguments, value, a queued item's class after */
int inv_loop_invariants_member(const unsigned int *loop, const InvLoopCall *calls, int count);
int inv_invariants_over_loops(const unsigned int *loop, const unsigned int **order, int max);
int inv_find_loop_invariants(const unsigned int *first, int value, const unsigned int *const *calls, int count);
int inv_binding_at_or_new(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value);
int inv_new_binding_at(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value);
int inv_new_binding_at_rewritten(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value);
/* a binding before (an owner list's, in order): its words and its bitmaps' words (in the pool) */
typedef struct
{
  const unsigned int *binding;
  unsigned int redirect, tie, flags;
  int related_at, related_words, statement_at, statement_words;   /* -1: no bitmap */
} InvBindingBefore;
int inv_statement_binding_member(const unsigned char *owner, unsigned int index, const unsigned int *value, const InvBindingBefore *before, int count, const unsigned int *pool);
int inv_merge_record_binding_member(const unsigned char *owner, unsigned int index, const unsigned int *incoming, const unsigned int *value, const InvBindingBefore *before, int count,
                                    const unsigned int *pool);
int inv_add_acts_member(const unsigned char *owner, const unsigned int *first, const unsigned int *last, const InvBindingBefore *head_before, const unsigned int *pool,
                        const unsigned int *const *use_slots_before, int use_count);
int inv_find_inv_lives_member(const unsigned int *first_block, const InvDriverCall *calls, int count);
int inv_bind_use_life_member(const unsigned int *statement, const unsigned char *owner, const unsigned int *value, const InvDriverCall *calls, int count);
int inv_find_vars_member(const unsigned int *first, const InvDriverCall *calls, int count, const unsigned int *words);
int inv_extend_lives_member(int value, const InvDriverCall *calls, int count, const unsigned int *window_words);   /* window_words: each slide's 15 words before, then after, at its record's e */
enum { INV_DOM_PLACE = 1, INV_DOM_BUILD };
typedef struct { int kind, depth; const unsigned int *a, *b; unsigned int value, before[4], after[4], tail, tail_next, link; int chain_at, chain_count; } InvDomCall;
/* (the dominator tree's calls in call order with their nesting depth: attach_dom_block: a the first, b the second, the
   second's +0x4c..+0x58 at entry and exit, the tail DAT_004b81c8, the first's ancestor chain in a pool (block, +0x4c,
   +0x50, +0x58 each); build_dom_branch: a the block, its +0x4c..+0x58 and the tail at entry, its parent's +0x50 (link)
   and, called by an attach, that attach's tail's +0x54 (tail_next)) */
int inv_attach_dom_block_member(const InvDomCall *calls, int count, int at, const unsigned int *chain);
int inv_build_dom_branch_member(const InvDomCall *calls, int count, int at);
int inv_order_dominator_tree_member(const unsigned int *first, const unsigned int *value, const unsigned int *depths_before, int block_count,
                                    const InvDomCall *calls, int count, const unsigned int *tail_before);
unsigned int inv_advance_counter_before(unsigned int now);
unsigned int inv_advance_scope_stack_before(unsigned int now);
int inv_slot_flag_or_empty_holds(const unsigned char *slot, int value);
int inv_dialect_option_holds(int value);
int inv_source_char_line_holds(int value);
int inv_nominal_record_unflagged_holds(int value);
int inv_stack_top_mode_holds(int value);
int inv_float_classes_allowed_holds(int second, int third, int value);
int inv_line_comments_allowed_holds(int value);
int inv_clear_word_pair_holds(const unsigned int *pair, const unsigned int *value);
int inv_binding_or_lookup_holds(const unsigned int *use, const unsigned char *owner, const unsigned int *binding, const unsigned int *value);
int inv_ascii_lower(int value, int preimages[2]);
int inv_set_source_line_holds(int line, int value);
int inv_ccm_restore_diagnostic_text_holds(const char *destination, const char *saved_before);
int inv_set_tagged_word(const unsigned int *record, unsigned int value, unsigned int *tag, unsigned int *low);
int inv_outer_of_function_scope_holds(const unsigned int *scope, const unsigned int *value);
int inv_copy_first_child_links_holds(const unsigned int *node);
int inv_string_hash16_holds(const unsigned char *string, int value);
int inv_set_ian_asn_by_kind_member(unsigned int record, int kind, int index, unsigned int value, unsigned int call_record, int call_minimum, unsigned int call_flags, unsigned int call_value);
int inv_exchange_unit_flag(signed char argument, int value, signed char *before);
int inv_pushes_flagged_40_holds(const InvNode *node, int value);
int inv_hex_digit_value_holds(int c, int value);
int inv_add_svstk_push_holds(const unsigned char *block, const unsigned int *position, const unsigned int *value);
int inv_add_svstk_pop_holds(const unsigned char *block, const unsigned int *position, const unsigned int *value);
int inv_add_param_convert_holds(const unsigned int *value);
int inv_add_nop_holds(const unsigned int *value);
int inv_src_push(int character, int value, int *count_before);
int inv_tok_begin_holds(int position, int end, char quote, char value);
int inv_put_function_label(const char *text, char *name);
int inv_make_register_pointer_node_holds(const InvNode *node, unsigned int entry, const InvType *type_before);
int inv_push_scope_entry(short first, short second, short value, unsigned int *top_before);
int inv_push_scope_same(short half, unsigned int value, unsigned int *top_before);
int inv_push_new_scope(unsigned int value, unsigned int *top_before, short *number_before);
int inv_octal_digit_value_holds(int c, int value);
int inv_find_hashed_name_holds(const char *string, short value);
int inv_plain_tagged_type_holds(const unsigned char *header, int value);
int inv_get_ian_asn_entry_holds(const unsigned int *record, unsigned long long value);
int inv_add_entry_action_holds(const unsigned int *block, int value);
int inv_push_oref_pair(const unsigned int *record, unsigned int word, const unsigned int *value, const unsigned int **head_before);
int inv_leave_block_scope_holds(const unsigned int *scope_before);
int inv_add_param_decl_holds(const unsigned int *symbol, unsigned int word, const unsigned int *value);
int inv_push_numbered_scope(unsigned int value, unsigned int *top_before, short *number_before);
int inv_begin_function_scope_holds(const unsigned int *value);
int inv_copy_orefs(const unsigned int *record, const unsigned int *source, int value, const unsigned int **head_before);
int inv_unget_token_words(int value, int *first_before, int *second_before);
int inv_drive_letter_number_holds(const char *path, int whole, int value);
int inv_define_label_here_member(const unsigned int *label, unsigned int flags, const unsigned int *value, const unsigned int *jumps_before, int jump_count,
                                 const InvDriverCall *calls, int count);
int inv_mark_parameters_member(int set, unsigned int value, const InvDriverCall *calls, int count);
int inv_unmark_parameters_member(unsigned int value, const InvDriverCall *calls, int count);
int inv_new_label_symbol(unsigned int *symbol, int *symbol_class, int *named, InvInternalSymbol *created);
int inv_remove_life(const unsigned int *list, const unsigned int *life, const unsigned int *value, const unsigned int **predecessor);
int inv_home_fits_entry_member(const unsigned int *symbol, const unsigned char *home, const unsigned int *record, int kind, int place, int value,
                               const InvDriverCall *calls, int count);
int inv_place_new_label_holds(int symbol_class, unsigned int *value);
int inv_start_token_holds(const unsigned char *record, int line, const unsigned char *value);
int inv_frame_low_offset_holds(const unsigned int *record, int bound, int value);
int inv_bv_count_bits_holds(const unsigned int *bitmap, int value);
int inv_unget_token_member(int value, const InvDriverCall *calls, int count);
int inv_make_tagged_type_holds(const InvType *header, const unsigned char *record, unsigned char kind_before, int value);
int inv_mark_objects_using_member(const void *owner, const unsigned char *flags_before, int object_count, int value);
typedef struct { const unsigned int *address; int visits, before; } InvCountBefore;   /* a count lowered by subtract_tree_counts: its visits, its value before */
int inv_subtract_tree_counts(const InvNode *tree, int amount, InvCountBefore *counts, int max);
int inv_find_member_record_member(const unsigned int *value, const InvDriverCall *calls, int count);
int inv_find_objects_member(const unsigned int *first, int value, const InvDriverCall *calls, int count);
int inv_single_use_reference_holds(const unsigned int *item, int value);
int inv_copy_definition_ranges_holds(const unsigned int *first, int value);
int inv_bbl_beg_member(const unsigned int *block, const unsigned int *value, const unsigned int *current_before, const InvDriverCall *calls, int count);
int inv_bv_is_sub_null_holds(const unsigned int *first, const unsigned int *second, int value);
int inv_promote_costly_objects_member(const int *counts_before, const unsigned char *flags_before, int object_count, int value, const InvDriverCall *calls, int count);
int inv_copy_token_name_holds(const char *value);
int inv_ccm_install_internal_symbol_member(const unsigned int *symbol, int level, const unsigned int *value, const InvDriverCall *calls, int count);
int inv_mark_objects_aliasing_member(int alias_class, const unsigned char *flags_before, int object_count, int value, const InvDriverCall *calls, int count);
int inv_enter_block_scope(const unsigned int *value, const unsigned int **scope_before);
int inv_add_listing_line_member(unsigned int line, const unsigned int *value, int kind_before, unsigned int last_before);
int inv_new_scoped_symbol_member(const unsigned int *const *out, const char *name, char symbol_class, const unsigned int *const *value,
                                 const InvDriverCall *calls, int count);
int inv_listing_source_line_member(unsigned int line, unsigned int value, const InvDriverCall *calls, int count);
int inv_mark_objects_of_item_member(const unsigned int *item, unsigned int value, const InvDriverCall *calls, int count);
int inv_spill_token_text_member(char c, char value, int held_before, const unsigned int *last_before);
int inv_finish_token_text_member(short code, const char *value, const unsigned int *last_before);
int inv_add_member_symbol_member(const unsigned int *record, const unsigned int *type, unsigned int flags, const unsigned int *value,
                                 const InvDriverCall *calls, int count);
int inv_save_function_name_holds(const unsigned int *record, int value);
int inv_restore_function_name_member(const unsigned int *record, int value, const InvDriverCall *calls, int count);
int inv_set_record_event_member(const unsigned int *record, unsigned int index, const unsigned int *value, unsigned int flags_before,
                                const InvDriverCall *calls, int count);
int inv_common_binding_of_sources_member(const unsigned int *item, const unsigned int *use, const unsigned char *owner, const unsigned int *value,
                                         const InvDriverCall *calls, int count);
int inv_add_orefs(const unsigned int *record, const InvNode *tree, const unsigned int **head_before);
int inv_token_decimal_value_holds(const unsigned char *token, unsigned int limit, unsigned int value);
int inv_init_index_chunks_holds(unsigned int count, int flags_word, int minimum_word, const unsigned char *value);
int inv_absorb_open_spills_member(int offset, int bound, int value, const InvSpillRecord *const *open_before, int open_count, const InvDriverCall *calls, int count);
int inv_add_type_qualifier_member(const InvType *header, char qualifier, int flag, int value, const InvType *before, const InvDriverCall *calls, int count);
int inv_home_unused_by_sources_member(const unsigned int *item, const unsigned int *use, const unsigned char *owner, int kind, unsigned int place, int value,
                                      const InvDriverCall *calls, int count);
int inv_ccm_find_internal_symbol_member(char flags, const unsigned int *value, const InvDriverCall *calls, int count);
int inv_successor_binding_member(const unsigned int *block, const unsigned int *edge, const unsigned char *owner, unsigned int value,
                                 const InvDriverCall *calls, int count);
int inv_find_typedef_symbol_member(const unsigned int *value, const InvDriverCall *calls, int count);
int inv_find_symbol_of_type_member(unsigned int flags, const unsigned int *value, const InvDriverCall *calls, int count);
int inv_replace_descriptor_member(const unsigned int *symbols, unsigned int new_descriptor, unsigned int old_descriptor, int value,
                                  const InvDriverCall *calls, int count);
int inv_adjust_parameter_type_member(const InvType *header, const InvType *before, int value, const InvDriverCall *calls, int count);
int inv_find_declared_symbol_member(const unsigned int *value, const InvDriverCall *calls, int count);
typedef struct { const unsigned int *head, *tail, *previous; unsigned char kind; unsigned int words[4]; } InvSplitBefore;   /* bbl_split's block before: head, tail, the item's previous, branch kind, +0x28..+0x34 */
int inv_bbl_split_member(const unsigned int *block, const unsigned int *item, const unsigned int *value, const InvSplitBefore *before, const InvDriverCall *calls, int count);
int inv_find_argument_sequence_member(const InvNode *tree, unsigned char out, const InvNode *value, const InvDriverCall *calls, int count);
typedef struct { int pushed, line, char_line, newline; const unsigned char *ptr; int cnt; } InvSourceBefore;   /* source_getc's state before */
int inv_source_getc_member(int value, const InvSourceBefore *before);
typedef struct { unsigned short length; int room; unsigned char *text_end; } InvTokenBefore;   /* the token text state before (+2 halfword, DAT_004bd130, DAT_004bd12c) */
int inv_scan_number_token_member(char first, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count);
int inv_scan_quoted_literal_member(int quote, int wide, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count);
int inv_skip_white_and_comments_member(int c, int stop, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count);
int inv_select_table_4aa0dc_holds(void);
int inv_select_table_4b023c_holds(void);
int inv_select_table_4b105c_holds(void);
int inv_select_table_4b11c4_holds(void);
int inv_select_table_4b1d8c_holds(void);
int inv_select_table_4b23a0_holds(void);
int inv_select_table_4b2458_holds(void);
int inv_set_mode_holds(void);
int inv_reset_internal_labels_holds(void);
int inv_clear_source_name_hook_holds(void);
int inv_set_word_4b59c4_holds(void);
int inv_is_empty_void_return_block_holds(const unsigned char *block, int value);
int inv_clear_flag_40(unsigned int value, unsigned int *preimages);
int inv_chunk_entry_first_holds(const unsigned int *iterator, int value);
int inv_chunk_entry_second_holds(const unsigned int *iterator, int value);
int inv_double_is_infinite_holds(const unsigned int *words, int value);
int inv_double_is_denormal_holds(const unsigned int *words, int value);
int inv_terminate_counted_text_holds(const unsigned char *record, const unsigned char *value);
int inv_zero_double_words_holds(const unsigned int *words, const unsigned int *value);
int inv_clear_record_halfword_10_holds(const unsigned char *record, const unsigned char *value);
int inv_set_alignment_ceiling(int *requests);
int inv_expect_pragma_open_member(int value, const InvDriverCall *calls, int count);
int inv_expect_pragma_close_member(int value, const InvDriverCall *calls, int count);
int inv_pragma_maxalign_member(int value, const InvDriverCall *calls, int count);
int inv_parse_pragma_interrupt_member(int value, const InvDriverCall *calls, int count);
int inv_pragma_srcpath_member(int value, const InvDriverCall *calls, int count);
int inv_line_directive_member(unsigned int value, const InvDriverCall *calls, int count);
int inv_reset_name_list_holds(void);
int inv_set_alignment_floor(int *requests);
int inv_clear_float_constants_holds(int value);
int inv_select_tables_4b0ef8_holds(void);
int inv_block_has_label_action_holds(const unsigned char *block, int value);
int inv_make_address_of_function_node(InvNode *result, unsigned int *operand);
int inv_duplicate_string_holds(const char *source, const char *value);
int inv_set_region_name_member(const char *text, const char *value, const InvDriverCall *calls, int count);
int inv_apply_pending_indirection_member(const void *node, const unsigned char *pending, const void *value, const InvDriverCall *calls, int count);
int inv_take_pending_mode_flag_holds(int value);
int inv_select_tables_4b1058_holds(void);
int inv_select_tables_4b3998_holds(void);
int inv_select_tables_4b42ec_holds(void);
int inv_select_tables_4b42cc_holds(void);
int inv_restore_jump_list_holds(const unsigned int *list, const unsigned int *saved, unsigned int value);
int inv_save_jump_list(const unsigned int *list, const unsigned int *saved, const unsigned int *value, unsigned int *before);
int inv_reset_current_mode_holds(int value);
int inv_reset_scope_stack_member(int value, const InvDriverCall *calls, int count);
int inv_copy_register_name_holds(const char *name, unsigned int length, const char *buffer, int size, const char *value);
int inv_push_object_mode(signed char value, signed char *before, int *known);
int inv_pop_object_mode(void);
int inv_init_operand_record_holds(const unsigned char *record, int value);
int inv_first_minimum_of_five_holds(const int *values, int value);
int inv_is_absolute_path_holds(const char *path, int value);
int inv_make_symbol_101_member(int value, const InvDriverCall *calls, int count);
typedef struct { char directive[64], base[256]; unsigned int label, value; const char *tail; } InvSwitchEntry;   /* a switch table line's parts */
int inv_init_base_register_node_holds(int value);
int inv_init_frame_register_nodes_holds(int value);
int inv_clear_derivation_cache_holds(int value);
int inv_new_asm_text_record(const unsigned char *record, signed char *kind);
int inv_next_option_string(const char *value, const char **before);
int inv_init_unit_modes_holds(int value);
int inv_scope_bytes_above(int value, int *low, int *high);
int inv_set_source_stream_holds(const void *stream, int value);
int inv_select_tables_4b11c0_holds(void);
int inv_select_cpu_tables_481220_member(const InvDriverCall *calls, int count);
int inv_emit_case_entry(const char *text, InvSwitchEntry *entry);
typedef struct { char directive[64]; unsigned int entry_value, case_value; } InvValueEntry;   /* a switch value table line's parts */
typedef struct
{
  unsigned int values_label, search_label, loop_label, default_label, offsets_label, last_index;
  int width, jump_register, jump_size;
  char size_letter, index_register[8], count_register[8], selector_register[8];
} InvSdirectSearch;   /* t_gsdirect's search and jump */
int inv_emit_value_table_entry(const char *text, InvValueEntry *entry);
int inv_gen_tabentry(const char *text, InvSwitchEntry *entry);
int inv_gen_tabentry_index(const void *case_table, const InvSwitchEntry *entry);
int inv_t_gsdirect(const char *text, const char *value, InvSdirectSearch *search);
int inv_switch_sdirect_member(const void *table, const void *action, const void *range, const InvDriverCall *calls, int count);
int inv_spill_temporary_register_member(const unsigned char *rule, unsigned int value, const InvDriverCall *calls, int count);
int inv_emit_default_entry(const char *text, InvSwitchEntry *entry);
int inv_add_listing_suspend_holds(const unsigned int *value);
int inv_add_listing_resume_holds(const unsigned int *value);
int inv_add_scope_begin_holds(const unsigned int *value);
int inv_add_scope_end_holds(const unsigned int *value);
int inv_add_local_decl(const unsigned int *value, unsigned int *declaration);
int inv_add_asm_action(const unsigned int *value, unsigned int *out);
int inv_new_data_string_action(const unsigned int *value, unsigned int *out);
int inv_add_data_pad(const unsigned int *value, unsigned int *out);
int inv_add_data_int(const unsigned int *value, unsigned int *out);
int inv_add_data_float(const unsigned int *value, unsigned int *out);
typedef struct { int derived; unsigned int bits, base_codes; } InvTypeText;   /* describe_type_for_message's family: derived (bits 4|1|2 a pointer, 0 another) or base (qualifier bits, the codes named) */
int inv_describe_type_for_message(const char *text, const char *value, InvTypeText *family);
int inv_describe_type_for_message_holds(const InvTypeText *family, const unsigned char *type_header, int derivation_bits);
typedef struct { int integer_low, integer_high; int signed_value; } InvIntegerToDouble;   /* integer_to_double's family: the integers and signed_value (-1 any, 0 zero, 1 nonzero) */
int inv_integer_to_double(const unsigned int *words, InvIntegerToDouble *out, int max);
int inv_integer_to_double_holds(const InvIntegerToDouble *f, int integer, int signed_value);
int inv_double_to_integer(unsigned int word, InvFpBox *boxes, int max);   /* the doubles stored as the word (up to 4 boxes) */
int inv_double_to_integer_holds(const InvFpBox *box, const unsigned int *words);
int inv_implicit_function_derivations_member(unsigned int cache_before, unsigned int cache_after, const unsigned int *value, const InvDriverCall *calls, int count);
typedef struct { const char *text; int exact; } InvTokenText;   /* copy_token_text's family: the token's text exactly (exact 1) or beginning with it */
int inv_copy_token_text(const char *out_text, int copied, int capacity, InvTokenText *family);
int inv_copy_token_text_holds(const InvTokenText *family, const unsigned char *token);
int inv_push_back_token(const unsigned char *pushed, int flag_after, int position_after, int previous_line, int value, unsigned char *token);
typedef struct { const char *name; unsigned int head; } InvNameAdded;   /* add_name_to_list before: the name (0 any) and the list head */
int inv_add_name_to_list(int kept, unsigned int head_after, unsigned int value, InvNameAdded *before);
int inv_parse_pragma_noreturn_member(int value, const InvDriverCall *calls, int count);
typedef struct { int code; const char *word; } InvModeName;   /* function_mode_code's family: the names folding to the word (0: neither "called" nor "calling") */
int inv_function_mode_code(int value, InvModeName *family);
int inv_function_mode_code_holds(const InvModeName *family, const char *name);
typedef struct { unsigned int top; int mode; } InvModePush;   /* push_stack_mode before: the stack top and the mode pushed (-1 none) */
int inv_push_stack_mode(int value, unsigned int top_after, unsigned int top_before_given, InvModePush *before);
int inv_pop_stack_mode_holds(unsigned int top_after, int value, unsigned int top_before);
int inv_parse_pragma_function_member(int value, const InvDriverCall *calls, int count);
int inv_parameter_bytes_member(unsigned int descriptor, int value, const InvDriverCall *calls, int count);
typedef struct { int unit, current, pending; } InvSwitchModes;   /* unit_mode, current_mode, pending_mode_flag */
typedef struct { const char *scope; int setting, strategy; } InvSwitchPragma;   /* apply_switch_pragma's pairs: the scope word (0: the rejected pairs), the setting 1 freq, 2 nofreq, 3 force_<strategy> */
int inv_apply_switch_pragma(int value, const InvSwitchModes *before, const InvSwitchModes *after, InvSwitchPragma *out, int max);
int inv_apply_switch_pragma_holds(const InvSwitchPragma *family, const char *scope, const char *setting);
int inv_parse_pragma_switch_member(int value, const InvDriverCall *calls, int count);
int inv_set_stack_pop_drop_limit(int limit_after, int value, int *limit);
int inv_parse_pragma_stack_cleanup_member(int value, const InvDriverCall *calls, int count);
typedef struct { char open, close, escape; } InvAsmDelimiters;   /* asm_symbol_open, asm_symbol_close, asm_symbol_escape */
typedef struct { int longer; char text[4]; } InvAsmDelimiterText;   /* set_asm_symbol_delimiters' texts: exactly text, or (longer) any longer than 3 */
int inv_set_asm_symbol_delimiters(int value, const InvAsmDelimiters *before, const InvAsmDelimiters *after, InvAsmDelimiterText *out, int max);
int inv_set_asm_symbol_delimiters_holds(const InvAsmDelimiterText *family, const char *text);
int inv_parse_pragma_asm_symbols_member(int value, const InvDriverCall *calls, int count);
typedef struct { unsigned int care, bits; } InvShiftedWord;   /* a word before a shift: its bits under care */
int inv_shift_word_right(unsigned int after, int count, int fill_top, int value, InvShiftedWord *before);
int inv_shift_word_left(unsigned int after, int count, unsigned int fill, int value, InvShiftedWord *before);
int inv_convert_argument_to_formal(const InvType *formal, const InvNode *value, const InvNode *result);
int inv_patch_jumps_member(const unsigned int *list, const unsigned int *target, const void *value, const InvDriverCall *calls, int count);
int inv_clear_operand_text_slots_holds(const unsigned char *value);
int inv_name_in_list_holds(const char *name, int value);
int inv_init_mode_stack_holds(const unsigned int *value);
int inv_set_report_context_holds(const void *name, const void *handler, int value);
int inv_make_chunk_iterator(const unsigned int *iterator, const unsigned int *value, unsigned int *out);
int inv_narrow_shifted_width_holds(unsigned int number, int width, int shift, int value);
int inv_path_basename_holds(const char *path, const char *value);
int inv_offset_pair_width_holds(int first, int second, int base, int shift, int value);
int inv_copy_region_names_holds(char **value);
int inv_make_typed_node(const InvNode *node, const unsigned int *type, unsigned int *out);
int inv_next_path_element_holds(char *const *cursor, const char *element, unsigned int length, const void *value);
int inv_append_asm_text_char(const unsigned char *given, const unsigned char *value, signed char *character);
int inv_register_mask_cost_holds(unsigned int mask, int flag, int value);
int inv_basename_offset_member(const char *path, int value, const InvDriverCall *calls, int count);
int inv_stem_end_offset_member(const char *path, int value, const InvDriverCall *calls, int count);
int inv_next_chunk_iterator_holds(const unsigned int *next, const unsigned int *iterator, const unsigned int *value);
int inv_decay_parameter_type(const unsigned char *symbol, int value, const InvDriverCall *calls, int count, InvPointerTypeSource *source);
int inv_close_with_labelled_jump_member(const unsigned char *block, int value, const InvDriverCall *calls, int count, int *label);
int inv_init_integer_kinds_holds(int value);
int inv_split_asm_text_record(const unsigned char *record, const unsigned char *value, unsigned int *word);
typedef struct { int pushed, line, flag; } InvScanBefore;   /* the scanner's state before: a token pushed back (DAT_004acae4), the last line (DAT_004acaec), the flag DAT_004acae0 */
int inv_ccm_scan_token_member(const unsigned char *token, int mode, int value, const InvScanBefore *before, const InvDriverCall *calls, int count);
typedef struct { int state, value; const char *escape; char numeric, overflow; } InvDecodeBefore;   /* decode_string_char's globals before */
int inv_decode_string_char_member(const char *cursor_before, const char *const *cursor, const char *end_flag, int value, const InvDecodeBefore *before,
                                  const InvDriverCall *calls, int count);
int inv_tok_chr_member(const char *end_flag, const char *overflow, const unsigned int *cells_before, char overflow_before, int value, const InvDriverCall *calls, int count);
int inv_copy_string_token_member(const unsigned char *token, const char *out, int size, int value, const InvDriverCall *calls, int count);
int inv_note_subexpression_member(const unsigned int *expression, int weight, const unsigned int *value, const InvDriverCall *calls, int count);
int inv_scratch_substitute_holds(int reg, unsigned int mask, int value);
int inv_get_life_info_member(const unsigned int *out, const unsigned int *const *list, unsigned int position, const unsigned char *owner, const unsigned int *start,
                             const unsigned int *value, const InvDriverCall *calls, int count);
typedef struct { const unsigned int *first, *first_next, *predecessor; } InvInitgenBefore;   /* init_generation's block list before */
int inv_init_generation_member(const unsigned int *block, int value, const InvInitgenBefore *before, const InvDriverCall *calls, int count);
int inv_slide_life_window_member(const unsigned int *window, unsigned int position, const unsigned int *before, int value, const InvDriverCall *calls, int count);
int inv_shift_register_member(int reg, int value, int map_before, unsigned int used_before, unsigned int taken_before, const InvDriverCall *calls, int count);
int inv_shift_record_registers_member(const unsigned int *record, int value, const InvDriverCall *calls, int count);
int inv_refresh_loop_analysis_member(int value, const InvDriverCall *calls, int count);
int inv_find_scopes_member(const unsigned int *first, int value, const InvDriverCall *calls, int count);
int inv_scan_exp_member(const InvNode *tree, int value, const InvDriverCall *calls, int count);
typedef struct { const unsigned int *cell, *next; unsigned int word, flags, index; unsigned char kind, flag10; } InvLifeCell;   /* a life cell before */
typedef struct { const unsigned int *owner, *payload, *head; unsigned int count, word; unsigned char kind; int first_cell, cell_count; } InvLifeList;   /* an owner's life list before */
int inv_remove_lives_member(const InvLifeList *lists, int list_count, const InvLifeCell *cells, const InvDriverCall *calls, int count);
int inv_scan_block_subexpressions_member(const unsigned int *block, int value, const InvDriverCall *calls, int count);
int inv_allocate_member_offset_member(int before, int after, const InvType *header, int mode, void **context, int value, const InvDriverCall *calls, int count);
int inv_typedef_tag_type_member(const unsigned int *typedef_symbol, const InvType *header, unsigned int slot_before, int value, const InvDriverCall *calls, int count);
int inv_flush_bit_fields_member(const unsigned int *const *pending, const int *count, const unsigned char *bits, int mode, const unsigned int *head_before, int bits_before,
                                const unsigned char *value, const InvDriverCall *calls, int n);
int inv_begin_parameter_scope_member(const unsigned int *record, const unsigned int *value, const InvDriverCall *calls, int count);
typedef struct { const unsigned int *pending; int count, bits; unsigned char kind; } InvBitFieldBefore;   /* declare_bit_field's state before */
int inv_declare_bit_field_member(unsigned int **pending, const int *count, const unsigned char *bits, int mode, const unsigned int *record, const InvType *header,
                                 int width, unsigned int flags, int value, const InvBitFieldBefore *before, const InvDriverCall *calls, int n);
/* batch 107 */
int inv_tree_has_opcode_32_holds(InvNode *tree, int value);
int inv_filter_operator_token_member(unsigned int value, const InvDriverCall *calls, int count);
int inv_put_signed_number(const char *text, unsigned int *number);
int inv_ccm1q_set_node_record_holds(const unsigned char *record, InvNode *node, const void *value);
int inv_begin_char_constant_holds(void);
int inv_clear_flag_40_warned(unsigned int value, int warned, InvValueSet *words);
int inv_add_data_label(const unsigned int *value, unsigned int *out, const char **text);
int inv_add_data_address(const unsigned int *value, unsigned int *out, const char **text);
int inv_add_data_space(const unsigned int *value, unsigned int *out, const char **text);
int inv_bb_aopen(const unsigned int *value, const char **text);
int inv_find_label_record(const char *name, const unsigned int *value, const unsigned int **lists, int *count);
int inv_ccm1q_prepare_record_member(const unsigned int *pair, unsigned int value, const InvDriverCall *calls, int count, int *label, unsigned int *list_before);
/* batch 108 */
int inv_init_digit_values_holds(int value);
int inv_select_tables_4aa190_holds(void);
int inv_build_keyword_buckets(const unsigned int *value, InvValueSet *modes);
int inv_copy_number_token_text_holds(void);
int inv_scan_signed_decimal_member(short value, const InvDriverCall *calls, int count, int *written, unsigned int *word);
int inv_close_unit_symbol(const unsigned int *tail_before);
int inv_put_type_record_reference(const char *text, const unsigned int *record, int value, int *kept, int *assigned);
int inv_select_cpu_tables_480b70_member(short value, const InvDriverCall *calls, int count);
/* batch 109 */
typedef struct { int has_file, has_function; const char *file, *function; int file_length, function_length; long line; int column; } InvSourcePosition;
int inv_format_source_position(const char *text, int value, InvSourcePosition *out);
int inv_make_address_of_node_member(const InvNode *operand, const InvNode *value, const InvDriverCall *calls, int count);
int inv_find_target_entry_holds(const char *name, int value);
int inv_encoded_word_count_holds(const unsigned char *header, const unsigned int *words, int value);
int inv_symbol_debug_flags_holds(const unsigned char *symbol, int kind, int checked, int value);
int inv_find_flagged_symbol_holds(const unsigned char *node, unsigned int mask, int value, int written, const unsigned int *symbol);
typedef struct { unsigned short flags_word; int count; } InvDerivationWordBefore;
int inv_add_type_derivation_word(const unsigned char *header, const unsigned int *words, int kind, unsigned int word, int value, InvDerivationWordBefore *out);
int inv_target_name_text_holds(const char *value, unsigned short magic);
int inv_install_poll_hook_holds(const void *hook);
/* batch 110 */
int inv_select_target_tables_4bd3f6_member(short value, const InvDriverCall *calls, int count);
int inv_ccm1q_set_node_record_copied_from(const InvNode *copy, const InvNode *node);
int inv_ccm1q_prepare_node_record_member(const unsigned int *pair, InvNode *node, unsigned int value, const InvDriverCall *calls, int count);
int inv_zapreg_member(const char *text, const InvDriverCall *calls, int count, int *index);
int inv_note_source_directory_member(const char *source, const InvDriverCall *calls, int count);
int inv_init_register_class_masks_holds(int value);
int inv_init_register_placeholders_holds(int value);
int inv_add_type_base_word(const unsigned char *header, const unsigned int *words, unsigned short bits, unsigned int word, int value, int *counts,
                           unsigned short *care, unsigned short *flag_bits);
int inv_emit_switch_jump(const char *text, const char *value, unsigned int *label, int *reg, int *index_size);
/* batch 111 */
int inv_init_parent_rule_tables_holds(int value);
int inv_init_opcode_classes_holds(int value);
int inv_trgt_init_holds(unsigned short magic, int index, int value);
int inv_choose_narrow_shift(const unsigned char *operand, const unsigned int *first_sum, const unsigned int *second_sum, const unsigned char *row, int second,
                            const int *out, int value, const InvDriverCall *calls, int count, unsigned int *before);
int inv_choose_offset_shift(const unsigned char *operand, const unsigned int *first_sum, const unsigned int *second_sum, const unsigned char *const *row,
                            int second, int fixed, const int *out, int value, const InvDriverCall *calls, int count, unsigned int *before);
/* batch 112 */
int inv_jump_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum, unsigned int value,
                              const InvDriverCall *calls, int count);
int inv_range_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum, unsigned int value,
                               const InvDriverCall *calls, int count);
int inv_offset_table_cost_holds(const unsigned int *table, const unsigned char *operand, const unsigned int *out, unsigned int first_sum, unsigned int second_sum,
                                unsigned int value, const InvDriverCall *calls, int count);
int inv_encoded_record_words_holds(const unsigned char *header, const unsigned int *words, int value, const InvDriverCall *calls, int count);
int inv_format_current_position_holds(int value);
/* batch 113 */
int inv_add_encoded_name_words(const unsigned char *header, const unsigned int *words, int value, const unsigned char *name, int length, int count_before,
                               const InvDriverCall *calls, int count);
int inv_emit_target_options_holds(const char *text, const char *target_name);
int inv_t_gdirect_holds(const char *text, const unsigned char *node, unsigned int label, int range, const char *value, const InvDriverCall *calls, int count);
/* batch 114 */
int inv_packed_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum,
                                const InvDriverCall *calls, int count);
int inv_run_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum,
                             const InvDriverCall *calls, int count);
int inv_parse_target_spec_member(const char *text, int value, const InvDriverCall *calls, int count);
int inv_encode_class_name_holds(const unsigned char *symbol, const char *buffer, int at, int size, int value);
/* batch 115 */
int inv_append_record_words(const unsigned char *header, const unsigned int *words, const unsigned int *extra, int extra_count, int value,
                            const InvDriverCall *calls, int count, int *low, int *high);
int inv_set_presumed_source_holds(const char *name);
int inv_ccm_process_pragma_member(int value, const InvDriverCall *calls, int count);
/* batch 116 */
int inv_fcnargtyp_member(const InvType *first, const InvType *second, const InvType *value, const InvDriverCall *calls, int count);
int inv_tosssym_member(const unsigned char *flags8_before, int symbols, const char *text, const InvDriverCall *calls, int count);
/* batch 117 */
int inv_scale_by_power_of_ten_member(const unsigned int *value_words, int exponent, int divide, int value, const InvDriverCall *calls, int count,
                                     unsigned int *before);
int inv_find_on_path_member(int mode, const char *name, const char *paths, const char *out, int size, int value, const InvDriverCall *calls, int count);
/* batch 118 */
int inv_check_const_assignments_member(const unsigned char *tree, const void *value, int allowed_before, unsigned int counter_before,
                                       const InvDriverCall *calls, int count);
/* batch 119 */
int inv_add_register_words_member(const unsigned char *header, const unsigned int *words, int value, const InvDriverCall *calls, int count, unsigned int *out);
int inv_find_executable_member(const char *name, const char *paths, const char *out, int size, int value, const InvDriverCall *calls, int count);
int inv_reserve_register_option_holds(const char *text, unsigned int mask_before);
int inv_get_token_member(const unsigned char *scanned_before, short value, const InvDriverCall *calls, int count);
/* batch 120 */
int inv_convert_for_address_member(const void *node, const void *type, const void *value, const InvDriverCall *calls, int count);
int inv_make_symbol_value_member(unsigned int symbol, unsigned int reference_type, unsigned int reference_offset, const void *value, const InvDriverCall *calls,
                                 int count);
int inv_ccm_spill_all_temporaries_member(const void *root_before, const InvDriverCall *calls, int count);
int inv_ccm_spill_if_conflicting_member(const unsigned char *node, int mode, int value, const InvDriverCall *calls, int count);
int inv_ccm_bind_special_temporary_member(int special_register, unsigned int bound_expression, unsigned int value, const InvDriverCall *calls, int count);
int inv_test_condition_member(const InvNode *node, unsigned int jump_pair, int value, const InvDriverCall *calls, int count);
int inv_make_binary_converted_member(int opcode, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count);
int inv_make_binary_converted_explicit(const InvTree *t, int operand);   /* (0040c8a4: an operand's conversion below the operator's the source's cast) */
int inv_reuse_register_value_member(const unsigned char *node, signed char opcode_before, const InvDriverCall *calls, int count);
/* batch 121 */
int inv_trkadd_member(int tracked_register, unsigned int tracked_expression, unsigned int value, const InvDriverCall *calls, int count);
int inv_jump_on_condition_member(unsigned int condition_node, unsigned int jump_label, unsigned int annotation, const InvDriverCall *calls, int count);
int inv_claim_reused_registers_in_tree_member(const unsigned char *subtree, int skip_search, int parent_opcode, int operand_in_place,
                                               const InvDriverCall *calls, int count);
int inv_claim_reused_register_member(const unsigned char *claimed_node, short claimed_register, int keep_registers, int value,
                                     unsigned int taken_before, const InvDriverCall *calls, int count);
typedef struct { unsigned int busy, scratch_base, scratch_free; } InvTmpregBefore;   /* (the scratch masks before: the base with any of the free bits) */
int inv_tmpreg_member(const unsigned char *record, int allow_busy_special, int value, unsigned int busy_after, unsigned int scratch_after,
                      const InvDriverCall *calls, int count, InvTmpregBefore *before);
int inv_ccm1q_construct_83_85_member(int opcode, const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count);
int inv_register_class_fits_member(unsigned int target_type, const unsigned char *register_node, int value, const InvDriverCall *calls, int count);
int inv_ccm1q_node_construct_member(int opcode, unsigned int first, unsigned int second, unsigned int value, const InvDriverCall *calls, int count);
int inv_frame_off_member(unsigned int member_offset, unsigned int offset_type, unsigned int value, const InvDriverCall *calls, int count);
/* batch 122 */
int inv_make_symbol_reference_member(unsigned int symbol, const unsigned char *type_header, int clear_const, const unsigned char *value,
                                     const InvDriverCall *calls, int count);
int inv_trkreg_member(int tracked_register, unsigned int tracked_expression, int duplicate, char entry_memory_class, int entry_dependency_mask,
                      unsigned int value, const InvDriverCall *calls, int count);
int inv_trkenr_value_member(const unsigned char *register_node, const unsigned char *value, const InvDriverCall *calls, int count);
int inv_make_complement_member(const void *node, const void *value, const InvDriverCall *calls, int count);
int inv_make_negate_member(const void *operand, const void *value, const InvDriverCall *calls, int count);
/* batch 123 */
int inv_split_compound_assignment_member(const unsigned char *assign_node, int value, const InvDriverCall *calls, int count, int *opcode_before,
                                         unsigned int *right_before);
int inv_split_compound_assignment_merge(InvTree *trees, int *ids, int count);   /* (a mixed op-assignment's spill, split and
                                                                                store read back as OP=(L, R)) */
int inv_crunch_node_operands_member(const unsigned char *node, int opcode_before, const unsigned char *right_before, const unsigned char *negated_before,
                                    const InvDriverCall *calls, int count);
int inv_test_bit_field_member(const unsigned char *test_node, int crunch_flags, int value, const InvDriverCall *calls, int count);
/* batch 124 */
int inv_ccm1q_construct_81_82_member(int shift_opcode, const void *value_operand, const void *count_operand, const void *value, const InvDriverCall *calls,
                                     int count);
int inv_ccm1q_construct_80_member(const void *dividend_operand, const void *divisor_operand, const void *value, const InvDriverCall *calls, int count);
int inv_ccm1q_construct_75_member(const void *dividend_operand, const void *divisor_operand, int exact_division, const void *value, const InvDriverCall *calls,
                                  int count);
int inv_ccm1q_construct_73_member(const void *first, const void *second, const void *value, const InvDriverCall *calls, int count);
typedef struct { unsigned int requested, pending, emitted, region_begin, region_end; } InvStackPopCounts;   /* (the stack pop counts and the drop region) */
int inv_emit_stack_pop_member(int pop_bytes, const InvStackPopCounts *after, const InvDriverCall *calls, int count, InvStackPopCounts *before);
/* batch 125 */
int inv_track_register_expression_member(int tracked_register, const unsigned char *tracked_expression, const unsigned int *entries_at_entry,
                                         unsigned int value, const InvDriverCall *calls, int count);
typedef struct { unsigned int entry, expression; int register_id; } InvReuseEntrySnapshot;   /* (a reuse entry at a call's entry, in list order) */
int inv_find_reused_register_member(const unsigned char *expression_before, unsigned int searched_expression, int skip_search, int lookup_mode,
                                    int context_opcode, int operand_in_place, const InvReuseEntrySnapshot *entries, int entry_count, unsigned int busy_before,
                                    int value, const InvDriverCall *calls, int count);
/* batch 126 */
int inv_backend_expand_rule_template_member(const unsigned char *record, const unsigned char *node, unsigned int excluded_mask, unsigned int value,
                                            const InvDriverCall *calls, int count);
/* batch 127 */
int inv_ccm1q_construct_86_91_member(int opcode, const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count);
/* batch 128 */
int inv_begin_source_file_member(unsigned int source_stream, const char *presumed_source, int keyword_mode, unsigned int value, const InvDriverCall *calls,
                                 int count);
int inv_set_program_path_member(const char *program_name, const char *value, const InvDriverCall *calls, int count);
/* batch 129 */
int inv_replace_common_subexpression_member(int value, const InvDriverCall *calls, int count);
/* batch 130 */
int inv_encode_argument_types_member(const unsigned char *function_record, const unsigned char *buffer, int at, int size, int mode, int value,
                                     const InvDriverCall *calls, int count);
/* batch 131 */
typedef struct { const unsigned char *block, *rest; unsigned int rest_size; } InvOptionsFileImage;   /* (the options file: the 0x80-byte block, then the rest) */
int inv_read_options_file_member(const char *file_name, short value, const InvDriverCall *calls, int count, InvOptionsFileImage *image);
/* batch 132 */
int inv_init_target_description_holds(int value, const InvDriverCall *calls, int count);
/* batch 133 */
int inv_condition_code_member(unsigned int node, unsigned int jump_pair, int value, const InvDriverCall *calls, int count);
int inv_local_subexpressions_member(const unsigned int *blocks, int value, const InvDriverCall *calls, int count);
int inv_next_token_member(unsigned int counter_before, unsigned int position_before, char position_saved_before, int value, const InvDriverCall *calls,
                          int count);
/* batch 134 */
int inv_peek_token_member(int value, const InvDriverCall *calls, int count);
int inv_expect_token_member(int expected, int value, const InvDriverCall *calls, int count);
int inv_accept_left_brace_member(int value, const InvDriverCall *calls, int count);
int inv_close_initializer_braces_member(int open_brace, const InvDriverCall *calls, int count);
int inv_error_resync_member(short resync_flags, int value, const InvDriverCall *calls, int count);
/* batch 135 */
int inv_initializer_follows_member(int value, const InvDriverCall *calls, int count);
int inv_emit_conditional_branch_member(unsigned int expression, unsigned int label, unsigned int text, const InvDriverCall *calls, int count);
int inv_emit_folded_exit_member(const unsigned int *statement, unsigned int expression, unsigned int label, unsigned int text, const InvDriverCall *calls,
                                int count);
int inv_init_diagnostics_member(const char *program_name, int value, const InvDriverCall *calls, int count);
int inv_next_char_constant_char_member(const unsigned char *end_flag, unsigned int next_cell_before, int value, const InvDriverCall *calls, int count);
/* batch 136 */
int inv_init_backend_tables_holds(unsigned int value, const InvDriverCall *calls, int count, int *char_kind_before);
/* batch 137 */
int inv_convert_decimal_double_member(const unsigned int *result_double, const char *text, int characters_left, const char *cursor_after, int value,
                                      const InvDriverCall *calls, int count);
/* batch 138 */
int inv_emit_string_data_member(int section, int second_word, int third_word, unsigned int limit, unsigned int value, const InvDriverCall *calls, int count);
/* batch 139 */
int inv_parse_asm_statement_member(char kind, int no_action, int value, const InvDriverCall *calls, int count);
/* batch 140 */
int inv_declare_implicit_symbol_member(unsigned int type, int forced, int static_local, unsigned int value, const InvDriverCall *calls, int count);
/* batch 141 */
typedef struct { unsigned int node, by; } InvOffsetMove;   /* (a symbol reference's offset moved by a constant) */
int inv_ccm1q_construct_72_member(const void *first, const void *second, const void *value, const InvDriverCall *calls, int count, InvOffsetMove *moved);
/* batch 142 */
int inv_ccm1q_construct_74_member(const void *left_operand, const void *right_operand, const void *value, const InvDriverCall *calls, int count);
/* batch 143 */
int inv_multiply_by_constant_member(const unsigned int *constant_node, unsigned int operand, unsigned int value, const InvDriverCall *calls, int count);
/* batch 144 */
int inv_convert_for_assignment_member(const void *first, const void *node, int argument_index, const void *value, const InvDriverCall *calls, int count);
int inv_convert_for_assignment_temporary_class(InvTree *t);   /* an integer constant a data temporary holds stored to a pointer: the source's cast */
/* batch 145 */
typedef struct { unsigned int node, care, bits; int high_known; unsigned int high; } InvFoldedWord;   /* (a word a call changed: before, (word & care) == bits) */
int inv_make_binary_folded_member(int opcode, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count,
                                  InvFoldedWord *changed, int *changes, int max);
/* batch 146 */
typedef struct { int saved, branches; unsigned int then_before, else_before; } InvConvertEntry;   /* (address_conversion at the entry: 0, 1, -1 free; a conditional's branches) */
int inv_backend_convert_expression_type_member(const void *node, const void *target, const void *value, const InvDriverCall *calls, int count,
                                               InvConvertEntry *entry);
/* batch 147 */
int inv_make_assignment_member(int opcode, const void *left, const void *right, const void *value, const InvDriverCall *calls, int count);
/* batch 148 */
int inv_make_unary_plus_member(const void *node, const void *value, const InvDriverCall *calls, int count);
int inv_make_increment_member(const void *operand, int increment_up, int postfix, const void *value, const InvDriverCall *calls, int count,
                              unsigned int *pending_before);
/* batch 149 */
int inv_make_conditional_member(const void *condition, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count);
/* batch 150 */
typedef struct
{
  int list;                       /* (a list: its operands before the call) */
  unsigned int first_before, rest_before;
  unsigned int first_formal;      /* (the first argument's formal: a start of the cursor before scans to it) */
  int first_formal_known;         /* (0: the cursor was 0) */
  int bytes_before, ordinal_before;
} InvArgumentEntry;
int inv_convert_call_argument_explicit(const InvTree *t, int operand);   /* a pushed argument's conversion the source's cast */
int inv_convert_call_argument_member(const void *tree, const int *argument_bytes, void *const *formal_cursor, const int *argument_ordinal, const void *value,
                                     const InvDriverCall *calls, int count, InvArgumentEntry *entry);
/* batch 151 */
int inv_bcall_member(const void *argument_tree, const void *callee_node, const void *value, const InvDriverCall *calls, int count, int *warned);
/* batch 152 */
typedef struct { int offset_before, kind_before; } InvParameterEntry;   /* (the analysis's offset and the next action's kind before: -1 free) */
int inv_repl_param_member(const void *parameter_context, const InvDriverCall *calls, int count, InvParameterEntry *entry);
/* batch 153 */
typedef struct
{
  int opcode;                         /* (the address node before: its record) */
  unsigned int left, right, object;
  unsigned int parent_care, parent_bits;   /* (the load parent's flags before: (flags & care) == bits) */
} InvAutoEntry;
int inv_repl_auto_member(unsigned int event_index, const void *load_parent, const void *address_node, int allow_direct, const InvDriverCall *calls, int count,
                         InvAutoEntry *entry);
/* batch 154 */
int inv_repl_tree_member(unsigned int event_index, const void *load_parent, int allow_direct, const InvDriverCall *calls, int count, unsigned int *visits);
/* batch 155 */
int inv_repl_actions_member(const void *blocks, const InvDriverCall *calls, int count, unsigned int *visits, int *exits_made_4);
/* batch 156 */
typedef struct { unsigned int pointer; InvNode node; } InvNodeBefore;   /* (a node before a call that rewrites it in place; sorted by pointer) */
int inv_eval_en_member(const void *node, const InvNodeBefore *before, int before_count, int value, const InvDriverCall *calls, int count);
/* batch 157 */
int inv_fold_intermediate_member(const void *block, const void *item, const void *expression, const void *destination, const unsigned int *changed,
                                 const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits);
int inv_fold_exp_member(const void *item, const void *use_record, int value, const InvDriverCall *calls, int count);
int inv_fold_complex_member(const void *block, const void *item, const void *expression, const void *destination, const unsigned int *changed, int value,
                            const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits);
/* batch 158 */
int inv_fold_constants_generate(char (*lines)[INV_LINE], int n, const int *first, const int *successors, int statements,
                                unsigned int registers, int *reg, int *load, int *copy, int *destination, int *last, int max);
int inv_fold_constants_dead_constants(const InvOwnerInput *in, const InvOwnerResult *res, const char *const *numeric, const char *framed,
                                      int *variable, unsigned int *value, int max);   /* (004436fc: a dead constant assignment the temporaries' load order shows) */   /* a
                                                                   substituted local's webs */
extern int inv_fold_constants_dead_forced[8], inv_fold_constants_dead_candidates[8][16], inv_fold_constants_dead_candidate_count[8];   /* the reading P12_DEAD_CHOICE; each found one's candidates */
int inv_fold_constants_member(const void *block, const void *fold_item, const void *assignment, const unsigned int *changed, int value,
                              const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits);
/* batch 159 */
int inv_fold_expressions_member(const void *block_list, int fold_mode, int allow_uses, int value, const InvDriverCall *calls, int count);
int inv_fold_expressions_all_member(const void *block_list, int fold_mode, const void *changed_word, int value, const InvDriverCall *calls, int count);
/* batch 160 */
int inv_opt_recur_member(const void *flow_block, const void *flow_statement, const void *call_node, int value, const InvDriverCall *calls, int count);
/* batch 161 */
typedef struct { unsigned int block; int kind_before; unsigned int tree_before, action; } InvTailEntry;   /* (a block's exit before; an action made 20) */
int inv_remove_tail_recursion_member(const void *block_list, const void *exit_target, const InvDriverCall *calls, int count, InvTailEntry *entries, int max,
                                     int *entry_count, unsigned int *visits);
/* batch 162 */
typedef struct { unsigned int pending_node, pending_rule, pending_score, operand_mask, auxiliary_node; int auxiliary_written, matched; } InvMatchPublished;   /* (the matcher's state after) */
int inv_backend_match_operand_rule_list_member(const void *records, const void *node, unsigned int operand_mask, int wanted, unsigned int flags,
                                               unsigned int busy, int value, const InvDriverCall *calls, int count, InvMatchPublished *published);
/* batch 163 */
typedef struct { unsigned int increment, read, statement, words_from; int matched; } InvPostPreEntry;   /* (a pending increment; the read's words before in words_from) */
int inv_check_post_pre_member(const InvDriverCall *calls, int count, InvPostPreEntry *entries, int max, int *entry_count);
/* batch 164 */
typedef struct { unsigned int action; int kind; } InvActionKind;   /* (an action's kind before a call that folds actions; sorted by action) */
int inv_postflag_collapse_member(const void *block_list, const InvActionKind *kinds, int kind_count, int value, const InvDriverCall *calls, int count,
                                 unsigned int *folded_actions, int max, int *folded_count);
/* batch 165 */
typedef struct { int record; unsigned int pointer; InvNode node; } InvNodeAt;   /* (a node's words as a callee or a copy left them: before the trace's record `record`) */
int inv_remove_sides_member(const void *tree, unsigned int effects_before, unsigned int effects_after, int parent_opcode, const unsigned int *assigned_slot,
                            const InvNodeAt *journal, int journal_count, int value, const InvDriverCall *calls, int count, void *work, unsigned int work_size,
                            const InvNode *tree_after);
/* batch 166 */
typedef struct { int record; unsigned short flags; unsigned char count; unsigned int words[64]; } InvEncodedWords;   /* (an encoder's header and words after it: before the trace's record `record`) */
typedef struct { signed char object_mode; int scope_base, saved_bytes, name_length; } InvToobjState;   /* (object_mode, scope_stack_base, saved_register_bytes, encoded_name_length) */
int inv_toobj_member(const unsigned char *symbol, int second_pass, const char *text, int value, const InvDriverCall *calls, int count,
                     const InvEncodedWords *journal, int journal_count, const InvToobjState *before, const InvToobjState *after);
/* batch 167 */
int inv_emit_source_records_member(int value, const InvDriverCall *calls, int count);
/* batch 168 */
int inv_open_assembly_output_member(const char *text, int value, const InvDriverCall *calls, int count);
/* batch 169 */
int inv_begin_unit_member(const char *source, int include_mode, int value, const InvDriverCall *calls, int count);
/* batch 170 */
typedef struct { unsigned int include_stack, unit_symbol; char labels_used; int depth; char known, source_name, listing_open; unsigned int entry[3]; int final_output; } InvSrcfileState;   /* (the include stack, its top entry's words before) */
int inv_pragma_srcfile_member(int value, const InvDriverCall *calls, int count, const InvSrcfileState *before, const InvSrcfileState *after);
/* batch 171 */
int inv_add_statement_expression_member(const void *tree, unsigned int current_before, unsigned int value, const InvDriverCall *calls, int count);
int inv_append_expression_member(unsigned int block, const void *tree, unsigned int value, const InvDriverCall *calls, int count);
int inv_conditional_statement_value_member(const InvNode *conditional, unsigned int current_before, unsigned int current_after, const InvDriverCall *calls,
                                           int count);
int inv_hoist_comma_effects_member(const unsigned int *slot, unsigned int slot_block, const void *tree, int parent_opcode, unsigned int value,
                                   const InvNodeBefore *before, int before_count, unsigned int current_before, unsigned int current_after,
                                   const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* || and && from an if's tests (bb_ebcc 00408da0 on parse_operator's conditionals): the first test of the piece the tests
   first .. last reduce to at `last` (*to its branch target), -1 none; the condition its tests fall into the then part on */
int inv_bb_ebcc_chain(const int *successors, int first, int last, int *to);
int inv_bb_ebcc_chain_end(const int *successors, int first, int last, int to);   /* the last test the chain reduces at to `to` */
int inv_bb_ebcc_chain_tree(const InvTree *const *branch, const int *successors, int first, int last, InvTree *fall, InvTree *taken);
int inv_bb_ebcc_member(const void *condition, unsigned int value, const InvNodeBefore *before, int before_count, unsigned int current_before,
                       unsigned int current_after, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
int inv_bb_aen_blk_member(unsigned int block, const void *tree, int split, int opcode, unsigned int value, unsigned int current_before,
                          unsigned int current_after, const InvDriverCall *calls, int count);
/* batch 172 */
int inv_add_or_note_expression_member(const void *tree, const InvDriverCall *calls, int count);
int inv_bbl_ebcc_member(const unsigned char *block, int exit_kind, const void *condition, unsigned int block_after, unsigned int value, unsigned int current_before,
                        unsigned int current_after, const InvDriverCall *calls, int count);
int inv_bbl_aexp_member(const unsigned char *block, int exit_kind, const void *tree, unsigned int value, unsigned int current_before, unsigned int current_after,
                        const InvDriverCall *calls, int count);
int inv_bb_eret_member(const void *value, unsigned int result, const InvNodeBefore *before, int before_count, unsigned int current_before,
                       unsigned int current_after, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
int inv_bb_esw_member(const void *record, const void *selector, unsigned int value, const InvNodeBefore *before, int before_count, const InvNodeAt *fresh,
                      int fresh_count, unsigned int current_before, unsigned int current_after, const InvDriverCall *calls, int count, void *work,
                      unsigned int work_size);
int inv_bb_esw_conditional_operands(const InvNode *conditional, unsigned int *condition, unsigned int *first_assigned, unsigned int *second_assigned);
/* batch 173 */
int inv_split_calls_in_tree_member(unsigned int slot_before, unsigned int slot_after, const unsigned char *item, const void *tree, int value,
                                   const InvDriverCall *calls, int count);
int inv_split_argument_sequence_member(unsigned int block, const void *item, const void *argument, int in_sequence, unsigned int value,
                                       const InvNodeBefore *before, int before_count, const InvDriverCall *calls, int count, void *work,
                                       unsigned int work_size);
/* batch 174 */
int inv_split_conditional_values_member(unsigned int slot_before, unsigned int slot_after, const void *item, const void *tree, int parent_opcode,
                                        unsigned int changed_before, unsigned int changed_after, unsigned int value, const InvNodeBefore *before,
                                        int before_count, const InvNodeAt *fresh, int fresh_count, const InvDriverCall *calls, int count, void *work,
                                        unsigned int work_size);
/* batch 175 */
typedef struct { int record; unsigned int pointer, words[4]; } InvListWords;   /* (a block's next, first action, exit kind, exit tree; an action's next, +0x14 word, tree: after the trace's first `record` records) */
int inv_split_calls_member(const void *first_block, int value, const InvListWords *snapshots, int snapshot_count, const InvDriverCall *calls, int count,
                           void *work, unsigned int work_size);
/* batch 176 */
int inv_finish_initializer_member(const unsigned char *aggregate_before, int pending_count, int kinds_before, const InvDriverCall *calls, int count);
/* batch 177 */
typedef struct { unsigned int poll_counter, unreachable_first, unreachable_last; } InvFoldState;   /* (poll_break_counter, unreachable_first_line, unreachable_last_line) */
int inv_opt_fold_generate_kept_jump(const int *successors, const char (*labels)[64], int statements, int s, unsigned int live, const InvHomes *h, InvTree *out);   /* (00441ae0 at 147-163: an unfolded jump's block had a statement of no code) */
int inv_opt_fold_member(const void *first_block, int fold_flags, int fold_pass, int value, const unsigned int *journal, int journal_words,
                        const InvFoldState *before, const InvFoldState *after, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batch 178 */
int inv_fold_branches_member(const void *first_block, int fold_mode, int tail_pass, int value, const unsigned int *journal, int journal_words,
                             const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batch 179 */
int inv_analyze_flow_member(const void *first_block, int value, const InvDriverCall *calls, int count);
/* batch 180 */
typedef struct { unsigned char memory_class; unsigned int dependency_mask, registers_taken; } InvCloneState;   /* (clone's state: DAT_004bc461, 004bc45c, 004bdc24) */
int inv_backend_clone_expression_form_member(const void *node, int mode, unsigned int value, const InvNodeAt *journal, int journal_count, const InvCloneState *before,
                                             const InvCloneState *after, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batch 181 */
int inv_backend_materialize_expression_member(const void *node, int mode, unsigned int registers_taken, const InvNodeAt *journal, int journal_count,
                                              const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batch 182 */
int inv_assign_bit_field_member(const void *node, int value, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                                unsigned int work_size);
/* batch 183 */
typedef struct { unsigned int registers_taken, root; } InvLoadState;   /* (load's state: DAT_004bdc24, the expression root DAT_004bdca0) */
int inv_load_member(const void *rule, const void *node, int flags, int value, const InvLoadState *before, const InvLoadState *after, const InvNodeAt *journal,
                    int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batch 184 */
typedef struct { unsigned int registers_taken, stack_adjustment; } InvInstState;   /* (inst's state: DAT_004bdc24, DAT_004bc78c) */
int inv_inst_member(const void *rule_list, const void *node, const void *wanted_rule, unsigned int flags, int value, const InvInstState *before,
                    const InvInstState *after, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                    unsigned int work_size);
/* batch 185 */
typedef struct { unsigned int registers_taken, stack_adjustment, last_statement_symbol; } InvCrunchState;   /* (crunch's state: DAT_004bdc24, 004bc78c, 004bd608) */
int inv_crunch_member(const void *node, const void *rule, int flags, const void *jump_pair, const int *jump_before, const int *jump_after, int context_opcode,
                      const int *context_slot, int value,
                      const InvCrunchState *before, const InvCrunchState *after, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                      int count, void *work, unsigned int work_size);
/* batch 186 */
typedef struct { int record; unsigned int pointer, count, words[25]; } InvObjectAt;   /* (an object's words (count of them) as they were before the trace's record `record`) */
int inv_alloc_expression_member(const void *binding, const void *node, const void *placed, int placed_before, int placed_after, int value,
                                const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batches 187, 188 */
/* allocfreq 004030e1 generated back (004030e1_allocfreq.inv.c): a queue's binding with its statements (the +0x2c bitmap),
   owner (identity), type class (allocate_rule_register's) and the code's place (target: a register 0-15, -1 none, -2
   unknown); the precedences the code's places need that the queue's order breaks */
typedef struct { const void *bits, *owner; int type_class, target; } InvAllocBinding;
typedef struct { int first, second, reg; } InvAllocPrecedence;
int inv_allocfreq_generate_order(const InvAllocBinding *b, int n, InvAllocPrecedence *out, int max);
int inv_allocfreq_member(int placed_before, int value, const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                         unsigned int work_size);
int inv_opt_freq_member(const void *phase_graph, const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                        unsigned int work_size);
/* batch 189 */
int inv_codexp_member(const void *rule, const void *tree, unsigned int root_after, unsigned int busy_after, const InvNodeAt *journal, int journal_count,
                      const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batches 190-194: the switch emitters */
typedef struct { unsigned int registers_taken, out_first, out_second; } InvSwitchState;   /* (registers taken; a prepare's two outputs after) */
int inv_switch_range_member(const void *action, const void *range, int value, const InvSwitchState *before, const InvSwitchState *after, const InvNodeAt *journal,
                            int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
int inv_switch_prepare_member(const void *action, const void *first_out, const void *second_out, const void *range, int value, const InvSwitchState *after,
                              const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
int inv_switch_linear_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                             int count, void *work, unsigned int work_size);
int inv_switch_linears_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                              int count, void *work, unsigned int work_size);
int inv_switch_binary_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                              int count, void *work, unsigned int work_size);
typedef struct { unsigned int first, last, value_first, value_last, below_high, above_low; } InvBinaryRun;   /* emit_binary_tree's run and its narrowed bounds */
int inv_emit_binary_tree_run(const unsigned int *values, const unsigned int *records, unsigned int low, unsigned int high, unsigned int shift,
                             unsigned int low_bound, unsigned int high_bound, InvBinaryRun *run);
int inv_previous_chunk_iterator_holds(const unsigned int *previous, const unsigned int *iterator, const unsigned int *value);
int inv_switch_direct_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                             int count, void *work, unsigned int work_size);
int inv_emit_switch_member(const void *table, const void *action, const InvSwitchState *before, const InvSwitchState *after, const InvNodeAt *journal,
                           int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* the switch emitters inverted at the code (the generating chain, Phase 12 task 12): a compare emit_conditional_branch
   0045008c printed (condition_code 00421dc1 of make_node(opcode, the selector's register, a constant), the branch to
   the label) and the cases and default the strategies' inverses read off them */
#define INV_SWITCH_CASES 1024
typedef struct { int opcode, value; char label[64]; } InvSwitchCompare;   /* 86..91; the constant; the branch's label */
typedef struct { int value; char label[64]; } InvSwitchCase;              /* label "": the case goes where the switch falls */
typedef struct
{
  int statements;              /* the switch's statements: the head and the ones after it its compares fill */
  int selector_lines;          /* the head's lines before the compares (codexp of the selector, switch_rules' rule) */
  int compares, cases;
  InvSwitchCompare compare[INV_SWITCH_CASES];
  InvSwitchCase case_[INV_SWITCH_CASES];
  char default_label[64];      /* "": no default jump (the default falls) */
  int width;                   /* the compares' size (1, 2, 4; 0 none): the case values that width's */
  int forced;                  /* the strategy the source forced (#pragma switch(NEXT, force_<name>)): the strategy
                                  table's index + 1, 0 none */
} InvSwitchGen;
const void *inv_switch_rules_rule(void);   /* switch_rules 00470535's value: the switch rule list */
int inv_switch_range_generate(const InvSwitchCompare *compares, int n, InvSwitchGen *out);
int inv_switch_linear_generate(const InvSwitchCompare *compares, int n, InvSwitchGen *out);
int inv_switch_linears_generate(const InvSwitchCompare *compares, int n, InvSwitchGen *out);
int inv_emit_switch_generate(const InvOwnerInput *in, const char (*labels)[64], int s, InvSwitchGen *out);
int inv_switch_binary_generate(const InvSwitchCompare *items, int n, InvSwitchGen *out);   /* switch_binary 00476dd8: the items it takes */
int inv_emit_binary_tree_generate(const InvSwitchCompare *items, int n, int *k, unsigned int low_bound, unsigned int high_bound, const char *def,
                                  InvSwitchGen *out);   /* emit_binary_tree 00476ee4: a level's items back to its cases */
int inv_parse_operator_c_switch_case(int selector_kind, const InvSwitchGen *sw, int k, char *out, int size);   /* "case v:" */
int inv_parse_operator_c_switch(const char *selector, int selector_kind, const InvSwitchGen *sw, char *out, int size);   /* (the cases in the selector's type) */
int inv_parse_operator_c_switch_pragma(const InvSwitchGen *sw, char *out, int size);   /* the forced strategy's #pragma, -1 none */
/* the table strategies at the code: their lines' readers and the tables' cases (switch_direct 00477e54, switch_sdirect
   00479009; t_gdirect 004202de, t_gsdirect 0042068b, emit_switch_jump 004204c3, gen_tabentry 004796bb,
   emit_value_table_entry 004797a0) */
typedef struct { char values[64], count_register[16], selector[16], default_label[64]; int width, count; } InvSearch;
int inv_gen_tabentry_generate(const char *line, const char *table, char *label);
int inv_emit_value_table_entry_generate(const char *line, int width, unsigned int *value);
int inv_emit_switch_jump_generate(const char *move, const char *jump, char *table, char *reg);
int inv_t_gdirect_generate(const char *line, const char *reg);
int inv_t_gsdirect_generate(const InvOwnerInput *in, const char (*labels)[64], int t, InvSearch *out);
int inv_switch_direct_generate(const InvOwnerInput *in, const char (*labels)[64], int t, int high, int base, int shift, const char *selector,
                               const char *default_label, InvSwitchGen *out);
int inv_switch_sdirect_generate(const InvOwnerInput *in, const char (*labels)[64], int t, int base, const char *selector, const char *default_label,
                                InvSwitchGen *out);
int inv_switch_prepare_generate(const char *line, int reg, int *base);   /* switch_prepare 0047adb9's base subtracted */
/* opt_tail 0047d3a0 inverted at the lines: the labelled statement whose lines go back into each predecessor, -1 none */
int inv_opt_tail_generate(const InvOwnerInput *in, const char (*labels)[64], int *tail_of, int *tail_end);
int inv_opt_tail_generate_rows(char **rows, int count, int statements, const int *tail_of, const int *tail_end, char **out, char (*thread)[64]);
int inv_opt_tail_generate_jumps(const InvOwnerInput *in, const char (*labels)[64], int *tail_of, int *tail_end);
int inv_opt_tail_generate_conds(const InvOwnerInput *in, const char (*labels)[64], int *cond_of, int *tail_end, int *copy_to);
int inv_opt_tail_thread_flow(const InvOwnerInput *in, int *successors);
int inv_opt_tail_kept(int t);   /* a tail the jumps variant kept in place for its falling predecessor (opt_tail_goto_tails) */
int inv_opt_tail_reading(int t);   /* the reading that took tail t in the jumps variant's round (1 jump, 2 exit, 3 fall join, 4 join goto, 5 goto tail, 6 constructs' check, 7 group check), 0 none */
int inv_opt_tail_return_tails(const InvOwnerInput *in, int *tails);   /* (0047d3a0: the return statements branches reach, a lossy point) */
/* remove_sides 00457e30's temporaries taken back at the front trees: a call's value assigned to one (remove_sides'
   form: 1), the assignments merged into their readers (the trees' new count) */
int inv_remove_sides_value(const InvTree *t);
int inv_ccm_spill_all_temporaries_value(const InvTree *t);   /* a spill's temporary: ASSIGN(INDIRECT(VAR t), value holding a call) */
int inv_ccm_spill_all_temporaries_order(InvTree *reader, int at);   /* the spilled operand back on the left */
/* add_asm_action 004083a1 at a line: a jump to a symbol as asm(" JMP _name") (1), else 0 */
int inv_add_asm_action_generate(const char *line, char *text, int size);
extern unsigned int inv_add_asm_action_saves;   /* the function's prologue saves when known, ~0 none (add_asm_interrupt_unsaved) */
int inv_remove_sides_merge(InvTree *trees, int *ids, int count);
extern int inv_remove_sides_copy_chain_reading, inv_remove_sides_copy_chains;   /* a chain copied link to link: read as one (P12_COPY_CHAIN); the runs found */
#define INV_COPY_PAIRS 8
extern unsigned int inv_remove_sides_copy_pairs[INV_COPY_PAIRS][2];   /* each run's root pair: its last two links' variables */
int inv_remove_sides_nested_assignment(const InvTree *assign, const InvTree *cond, InvTree *out);   /* (a loop test's assignment back into its condition) */
/* statement 00411a57's while and for loops at the lines: loop_test[s] the test statement of the loop entered by
   statement s's jump (its body from s + 1), -1 none */
int inv_statement_while_generate(const InvOwnerInput *in, const char (*labels)[64], int *loop_test);
int inv_statement_while_test_last(const InvOwnerInput *in, int body, int t);   /* a while's test's last statement (a chain's), -1 none */
int inv_statement_do_test_first(const InvOwnerInput *in, int h, int s, const char *test_only);   /* a do's || / && test's first statement, s none */
typedef struct { int s, k, cases, default_statement, end, jump, body, default_jump, end_break, case_statement[INV_SWITCH_CASES], case_place[INV_SWITCH_CASES]; } InvStatementSwitch;   /* a switch's dispatch s .. s + k - 1, its cases' statements, its default label's (-1: the dispatch's jump decides; -2: a label no statement begins, the exit); out: the default's statement, the dispatch's default jump statement (-1 none), the body's first and end (-1 none), the default's target outside the body (-1 none: `default: goto` there); a case jumping out of the body: case_place the statement before whose block its `case v: goto` prints (end: at the body's end, end_break a `break;` before it), -1 a case of the body */
int inv_statement_switch_generate(const InvOwnerInput *in, const char (*labels)[64], InvStatementSwitch *sw, int switches);   /* statement's switches' bodies */
int inv_codexp_condition_negation(const InvTree *x, InvTree *c);   /* an if's condition from its branch's tree */
typedef struct { int place, lo, hi; } InvStatementJoin;   /* a construct's join: its place, the construct's statements whose jumps reach it */
int inv_statement_joins(const InvOwnerInput *in, const char (*labels)[64], InvStatementJoin **out);
int inv_statement_gotos(const InvOwnerInput *in, const char (*labels)[64]);   /* the jumps and branches no construct makes */
int inv_statement_jump_gotos(const InvOwnerInput *in, const char (*labels)[64]);   /* the jumps alone of those */
int inv_statement_if_choices(int *kind, int *statement, char *taken, int max);   /* the last structuring's lossy readings */
void inv_statement_if_choose(const char *refused, const char *named);   /* the readings the calls after take */
void inv_statement_places(const InvOwnerInput *in, int *place);
int inv_statement_for_generate(const InvOwnerInput *in, const char (*labels)[64], const int *loop_test, const int *do_head, const InvTree *const *last,
                               const InvTree *const *condition, const int *expressions, int *for_init, int *for_step, char *step_whole);   /* statement's for loops at the lines (the marks') */   /* each statement's place: an empty statement falling into the next has the next's */
int inv_statement_if_generate(const InvOwnerInput *in, const char (*labels)[64], const int *loop_test, const char *test_only, int *if_join,
                              int *else_join, int *do_head, int *if_last, int *ever_head);   /* statement's ifs (else) and do loops at the lines (if_join -2: a chain of tests whose then part is a jump, `if (a || b) goto L;`) */
/* backend_expand_rule_template 0046ddc0 at the lines: the statements a template's own label ($g) starts, joined to the one before */
int inv_backend_expand_rule_template_joins(const InvOwnerInput *in, const char (*labels)[64], int *joins);
/* emit_stack_pop 00474913 inverted at the lines: each line's edit putting genblk's drop regions back */
enum { INV_POP_KEEP, INV_POP_REGION, INV_POP_NESTED, INV_POP_DROPPED, INV_POP_MATERIALIZED };
typedef struct
{
  int edit;        /* INV_POP_KEEP; a release kept in its region (".++", ".+-"; INV_POP_NESTED ".N" after); a dropped
                      region's release after this call (text); a materialized release left out */
  char text[32];   /* INV_POP_DROPPED: the release's text */
} InvStackPopEdit;
int inv_emit_stack_pop_generate(const InvOwnerInput *in, const char (*labels)[64], InvStackPopEdit *edits);
extern const int *inv_emit_stack_pop_roles;   /* conditional expressions' arms: no restart (inv_crunch_conditional_arms) */
int inv_emit_stack_pop_release(const char *line);                               /* a release line's bytes, -1 none */
int inv_emit_stack_pop_release_text(int bytes, char *out, int size);           /* the release's text */
int inv_emit_stack_pop_nested(char (*lines)[INV_LINE], int q, int to);         /* a nested call's release bytes, 0 none */
void inv_emit_stack_pop_track(char (*lines)[INV_LINE], int from, int to, int *pending, int *pushed);
int inv_crunch_conditional_arms(const InvOwnerInput *in, const char (*labels)[64], int *role, int *test);   /* c ? a : b among a call's arguments */
int inv_remove_sides_assigned_conditionals(const InvOwnerInput *in, const char (*labels)[64], int *role, int *test, int *value);   /* if ((v = c ? a : b)) */
int inv_remove_sides_assigned_conditional_merge(const InvTree *test, const InvTree *then_arm, const InvTree *else_arm, const InvTree *join, int reg,
                                                InvTree *out);
extern int inv_crunch_unmerged_tail_reading, inv_crunch_unmerged_tails;   /* the pairs no release tells apart: read as expressions; their count */
int inv_crunch_conditional_merge(const InvTree *test, const InvTree *then_push, const InvTree *else_push, InvTree *out);   /* PUSH(C ? b : a) */
int inv_inst_tree_graft(InvTree *out, const InvTree *t, int i);   /* a subtree copied into out */   /* pending pops */
/* batch 195 */
typedef struct { unsigned int registers_taken, allocation_size, error_count; } InvGenblkState;   /* (DAT_004bdc24, DAT_004bdc20, DAT_004b58c4) */
int inv_genblk_member(const void *first_block, int value, const InvGenblkState *before, const InvGenblkState *after, const InvObjectAt *journal, int journal_count,
                      const InvDriverCall *calls, int count, void *work, unsigned int work_size);
/* batches 196, 197 */
int inv_flush_unit_block_member(const void *current_block, const void *unit_block, int value, const InvDriverCall *calls, int count);
int inv_pragma_region_name_member(int value, const InvDriverCall *calls, int count);
/* batch 198: the parser's small entries */
int inv_parse_expression_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count);
int inv_parse_comma_expression_member(int parse_flags, unsigned int shape_flag, unsigned int value, const InvDriverCall *calls, int count);
int inv_parse_nested_member(int minimum_priority, int parse_flags, unsigned int value, const InvDriverCall *calls, int count);
int inv_parse_postfix_value_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count);
int inv_parse_unary_value_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count);
int inv_parse_parenthesized_condition_member(int parse_flags, unsigned int value, const InvDriverCall *calls, int count);
int inv_declaration_statement_member(int scope_kind, int initializer_flags, int dialect, int storage_class, int value, const InvDriverCall *calls, int count);
int inv_parse_parameter_type_member(unsigned int specifier_type, int declared_type, int declarator_flags, int storage_before, int storage_after, int value,
                                    const InvDriverCall *calls, int count);
/* batch 199 */
int inv_parse_operator_member(int minimum_priority, int parse_flags, unsigned int shape_flag, unsigned int value, int depth_before, int depth_after,
                              const InvDriverCall *calls, int count);
/* batch 200 */
int inv_parse_unary_member(int parse_flags, unsigned int pending_at, unsigned int value, unsigned int pending_after, const InvDriverCall *calls, int count);
/* batch 201: the initializers */
int inv_parse_initializer_element_member(unsigned int value, const InvDriverCall *calls, int count);
int inv_layout_initializer_type_member(unsigned int type_header, int offset_before, int offset_after, int constructor_after, int value, const InvDriverCall *calls,
                                       int count);
int inv_initialize_array_member(unsigned int array_type, unsigned int space, int value, const InvDriverCall *calls, int count);
int inv_initialize_scalar_member(unsigned int declared_type, unsigned int space, const InvDriverCall *calls, int count);
int inv_initialize_struct_member(unsigned int struct_type, unsigned int space, const InvDriverCall *calls, int count);
/* batch 202 */
int inv_parse_parameter_declarations_member(int value, const InvDriverCall *calls, int count);
/* batch 203 */
int inv_parse_enum_body_member(unsigned int tag_record, int size_after, int value, const InvDriverCall *calls, int count);
/* batch 204 */
int inv_compound_statement_member(int parse_flags, unsigned int current_at_entry, int depth_before, int frame_before, int frame_after, unsigned int value,
                                  const InvDriverCall *calls, int count);
/* batches 205-207: the drivers */
typedef struct { int file_count, error_total, error_count; } InvCompilePassState;   /* (DAT_004a279c, DAT_004a26d0, DAT_004b58c4) */
int inv_compile_unit_member(unsigned int final_output_before, unsigned int final_output_after, unsigned int asm_output_after, unsigned int value,
                            const InvDriverCall *calls, int count);
int inv_compile_pass_member(int pass, unsigned int source, const InvCompilePassState *before, const InvCompilePassState *after, const InvDriverCall *calls,
                            int count);
int inv_sds_main_member(int argc, const char **argv, const InvDriverCall *calls, int count);
/* batch 208 */
int inv_parse_parameter_list_member(unsigned int diagnostic_context, int flag_before, int flag_after, unsigned int value, const InvDriverCall *calls, int count);
/* batch 209 */
#define INV_DERIVATION_CACHE 512   /* (the derivation cache's entries read: kinds below 0x20, two of them) */
int inv_parse_declared_type_member(unsigned int specifier_type, const unsigned int *specifier_words, unsigned int declared_type, int declarator_flags, int value,
                                   const unsigned int *cache_before, const InvDriverCall *calls, int count);
/* batch 210 */
int inv_parse_declarator_member(int capacity, int flags, int identifier_pending, int identifier_text, int lookup_pending, int rows_before,
                                const unsigned int *rows_after, int row_count_after, const InvDriverCall *calls, int count);
/* batch 211 */
int inv_parse_member_declarations_member(int mode, unsigned int record, int value, const InvDriverCall *calls, int count);
/* batch 212 */
int inv_parse_type_specifiers_member(unsigned int type_header, unsigned int header_after, unsigned int storage_after, unsigned int inline_after,
                                     unsigned int pending_after, int value, const InvDriverCall *calls, int count);
/* batch 213 */
int inv_parse_declaration_initializer_member(unsigned int declared_symbol, int scope_kind, int initializer_flags, int has_code_after, int value,
                                             const InvDriverCall *calls, int count);
/* batch 214 */
int inv_external_declarations_member(int scope_kind, int inside_linkage_block, int initializer_flags, int value, const InvDriverCall *calls, int count);
/* batch 216 */
typedef struct { unsigned int unit_block; int frame_temporary_bytes, frame_object_bytes, function_call_count, has_inline_asm; } InvDofuncState;   /* (DAT_004bd670 at entry; DAT_004bd694, DAT_004bd6bc, DAT_004bd674, DAT_004be87c after) */
int inv_dofunc_member(const void *declarator_type, int storage_class, unsigned int parse_body, int value, const InvDofuncState *state, const InvDriverCall *calls,
                      int count);
/* batch 217 */
int inv_statement_member(int parse_flags, int pending, unsigned int value, const InvDriverCall *calls, int count);
/* batch 215 */
int inv_parse_postfix_expression_member(int parse_flags, unsigned int pending_at, int identifier_present, int after_scope_operator, unsigned int value,
                                        unsigned int pending_after, const InvDriverCall *calls, int count);
/* exported helpers that had no declaration (2026-10-27, tools/audit/check_pairs.py --strict) */
void inv_codexp_child(const InvTree *tree, const char *path);
int inv_codexp_condition_emit(const InvTree *tree, char (*out)[INV_LINE], int max, int *cc);
int inv_inst_kind_signature(int kind);
/* the forward checks run in child processes, by site (0044db64_inst.inv.c): the audit of the enumerations */
enum { INV_FORK_INST_EMIT, INV_FORK_BATCH_INST, INV_FORK_BATCH_CODEXP, INV_FORK_CODEXP_EMIT, INV_FORK_CONDITION_EMIT,
       INV_FORK_KIND_CLASS, INV_FORK_REGISTER_FITS, INV_FORK_MULTIPLY, INV_FORK_SITES };
extern int inv_inst_fork_counts[INV_FORK_SITES];
int inv_inst_table_mode(void);   /* the table inverse of inst (P12_INST_TABLE=1), not the old search with its checks */
void inv_inst_table_representatives(InvTree *t);   /* every kind set's first member */
int inv_inst_pointer_kind_of(int kind);
int inv_inst_scope_structures(int *out, int max);
void inv_inst_shape_dump(char (*lines)[INV_LINE], int count);
int inv_inst_template_lengths(const char *line, int *lengths, int max);
/* Phase 3: the FPU target cascade (merge_target_option_bits, the FPU rule table selections, ccm_float_operand_text) */
int inv_merge_target_option_bits_holds(const unsigned char *before, const unsigned char *after, const unsigned char *option_entry, unsigned short matched_bits,
                                       int value);
int inv_select_fpu_test_rules_holds(void);
int inv_select_fpu_add_rules_holds(void);
int inv_select_fpu_subtract_rules_holds(void);
int inv_select_fpu_compare_rules_holds(void);
int inv_select_fpu_multiply_rules_holds(void);
int inv_select_fpu_divide_rules_holds(void);
int inv_select_fpu_negate_rules_holds(void);
int inv_select_fpu_extend_rules_holds(void);
int inv_select_fpu_push_rules_holds(void);
int inv_select_fpu_rule_tables_member(const InvDriverCall *calls, int count);
int inv_select_fpu_assign_rules_holds(short value);
int inv_copy_fpu_conversion_rules_holds(unsigned char **value);
int inv_select_fpu_assign_tables_member(const void *value, const InvDriverCall *calls, int count);
int inv_ccm_float_operand_text(const char *text, unsigned int *words);
int inv_ccm_float_operand_text_holds(const unsigned int *constant_words, int constant_class, const char *value);
/* Phase 3: the register options (-r register=name global register variables, register=_const) */
int inv_init_const_base_register_node_holds(int value);
int inv_global_register_number_holds(const char *name, int value);
int inv_add_home_reg_holds(unsigned int home_register, const char *home_name, const unsigned char *value);
/* Phase 3: the 68060 target's condition value rules */
int inv_select_fbcc_condition_rules_holds(void);
/* Phase 3: word calls on 68000/68010 (the PC-relative rules cut off) */
int inv_disable_pcrel_value_rules_holds(void);
int inv_disable_pcrel_indirect_rules_holds(void);
/* Phase 3: option letter L (a region name) */
int inv_region_name_option_holds(const char *region_text, const char *value);
/* Phase 3: a function returning in memory ended without a value */
int inv_return_memory_without_value_holds(const unsigned char *return_block, const unsigned char *value);
/* Phase 3: options byte 0x56 (the action context saved and restored at a block tail) */
int inv_save_action_context_holds(const unsigned int *block, const unsigned int *saved_context, unsigned int value);
int inv_restore_action_context_holds(const unsigned int *block, const unsigned int *saved_context, unsigned int value);
/* Phase 4: t_gror (a switch selector rotated by its stride) */
typedef struct { int width, count; char register_name[32]; } InvRotate;
int inv_t_gror(const char *text, InvRotate *out);
/* Phase 4: #pragma srcdiff, #pragma minalign */
int inv_pragma_srcdiff_member(int value, const InvDriverCall *calls, int count);
int inv_pragma_minalign_member(int value, const InvDriverCall *calls, int count);
/* Phase 4: get_token's invalid directive text */
int inv_token_message_text_holds(const unsigned char *token, const char *value);
/* Phase 4: the aggregate word in messages */
int inv_describe_type_text_holds(const unsigned char *aggregate_header, const char *value);
/* Phase 4: option letter a (a header line) */
int inv_header_line_option_holds(const char *line_text, int count_before, const char *value);
/* Phase 4: the output name made from the input's */
int inv_paths_differ_holds(const char *first_path, const char *second_path, int value);
int inv_format_listing_line_number(const char *number_cache);
int inv_format_listing_line_number_holds(unsigned int line_number, const char *number_cache, const void *value);
int inv_derive_output_name_holds(const char *input_name, const char *suffix, const char *value);

/* a code generation rule record (rules_by_opcode DAT_004bd260 and the operand lists): the type classes it takes
   (+0), the type selector set's index (+4), its node opcode (+5), the opcode's aux (+6: a register rule's register, a
   constant rule's chkcon kind), the temporary selector (+7), the operand rule lists (+8, +0xc), the template (+0x10) */
typedef struct InvRule InvRule;
struct InvRule
{
  unsigned int type_class_mask_00;
  unsigned char type_selector_04, node_opcode_05, opcode_aux_06, temporary_selector_07;
  InvRule **left_rules_08, **right_rules_0c;
  const char *template_10;
  unsigned int unknown_14;
};

/* Phase 12.2 task 7: the generating chain.  inv_<name>_generate: a forward function's output (its text, the state
   after) -> the set of its preimages (the arguments the code reads, the state before), by the forward code's
   branches in order, the values taken from the text (no journal, no forward check). */
/* backend_expand_rule_template 0046ddc0 (the record given: its caller's rule loop) */
#define INV_EXPAND_PARSES 64
typedef struct
{
  InvTemplateParse parse;       /* the template's parse of the text (inv_sds_replace, sds_replace 0046e0ad) */
  const void *temporary[9];     /* the temporaries chosen (a rule of each slot list; 0: not printed, any of its list) */
  int temporaries, special;     /* the slot lists' count; the special mode (tmpneeds 9) */
  unsigned int chosen_mask;     /* the printed temporaries' registers */
  unsigned int busy_before;     /* busy_registers before (the special mode: its first choice's bit any) */
} InvExpandPreimage;
int inv_backend_expand_rule_template_generate(const void *record, const char *text, int length, unsigned int value, unsigned int busy_after,
                                              InvExpandPreimage *out, int max, int *total);
/* backend_match_operand_rule_list 0045e840 (a matched operand: the value 1): its printed text, as its parent's
   expansion shows it (whole, or by region), -> the subtrees and rules */
#define INV_GEN_NODES 64
#define INV_GEN_TREES 64
typedef struct
{
  int opcode;                 /* the node's opcode (register 10, constant 8, symbol 12/13, empty 14, ...); -1 open: any subtree
                                 the list in `rule` takes (an operand the template does not print); -2 pending: the node
                                 a load pushes (value 14) or loads into its register (value), `rule` its rule */
  unsigned int classes;       /* the classes its type may have (backend_type_class 00486135: bit 1 << class) */
  int form;                   /* a constant's printed form: '0' its value, '%' its lowest set bit, '~' its complement's,
                                 'f' a float part, 'F' a float operand text */
  int value, value2;          /* a register; a constant (a float's words); a symbol's offset in value2 */
  int flags;                  /* the flags the code reads: 8 a frame offset */
  int sign;                   /* a constant printed signed (1: an integer header without the unsigned bit), unsigned (0:
                                 another header), either (-1): sds_replace 0046e0ad's format_number */
  int left, right;            /* children, -1 */
  const void *rule;           /* the rule that matched it */
  const void *list;           /* the rule list it was matched by (0: not known) */
  char symbol[64];            /* a symbol's printed name (ccm_symbol_text 00454d09), without the '_' */
  int reads;                  /* at a crunch call's node whose rule mode crunch 00421eaf chose (opt_78, mode 0 before: the
                                 node's reads_volatile 00485fd4): 1 it reads no volatile object (mode 0 kept), 2 it reads
                                 one (set_rule_mode(1) around the call), 0 either (both modes print the lines alike) */
} InvGenNode;
typedef struct
{
  int count, root;
  int after;                  /* the node as the call leaves it (inst's rewrite, crunch's result): its root, -1 none */
  InvGenNode node[INV_GEN_NODES];
} InvGenTree;
typedef struct
{
  int count, total;           /* the preimages kept; all (the set may be cut at INV_GEN_TREES) */
  InvGenTree tree[INV_GEN_TREES];
  int keyed, seen;            /* inv_gen_put's keys: tree[0 .. keyed - 1]'s in key[]; the count it left (a count changed
                                 elsewhere: the keys taken again; a tree written in place: inv_gen_changed) */
  unsigned int key[INV_GEN_TREES];
} InvGenSet;
/* a register variable's definition the code keeps unread, or read once by a block exit's test (exit: the conditional
   branch after that use): a preimage reading memory without effects read volatile (the root's rule mode mark 2); the
   trees marked (004451a0_sole_definition_reference.inv.c) */
int inv_sole_definition_reference_kept(InvGenTree *trees, int n, int reg, const char *exit);
int inv_inst_register_store_fold(InvGenTree *t);   /* ASSIGN(X, OP(X, R)) back to OP(X, R): inst's register store (0044db64_inst.inv.c) */
/* the TEMP values in their registers' places (00404ec3_repl_auto.inv.c) */
void inv_repl_auto_temporaries(InvGenTree *t, int i, int assigned, const InvHomes *h, const InvTree *frames);   /* the TEMP values in their registers' places */
/* the shared helpers (inverse_gen.inv.c) */
int inv_gen_add(InvGenTree *t, const InvGenNode *n);
int inv_gen_graft(InvGenTree *t, const InvGenTree *from, int i);
int inv_gen_count(const InvGenTree *t, int i);
int inv_gen_same(const InvGenTree *a, int i, const InvGenTree *b, int j, int root);
int inv_gen_order(const InvGenTree *a, int i, const InvGenTree *b, int j);   /* subtrees ordered as their texts compare equal */
unsigned int inv_gen_size(const InvGenTree *t);   /* a tree's bytes up to its nodes' count */
void inv_gen_copy(InvGenTree *to, const InvGenTree *from);   /* a tree up to its nodes' count */
unsigned int inv_gen_pack(const InvGenTree *trees, int n, char *blob);   /* trees packed up to their counts (blob 0: the bytes) */
int inv_gen_unpack(const char *blob, int n, InvGenTree *out, int max);   /* inv_gen_pack's trees back */
void inv_gen_put(InvGenSet *s, const InvGenTree *t);
void inv_gen_changed(InvGenSet *s, int k);   /* the set's trees from k written in place (moved, inserted): their keys again */
void inv_gen_keep_after(InvGenTree *to, const InvGenTree *from);
int inv_gen_meets(const InvGenTree *a, int i, const InvGenTree *b, int j);
unsigned int inv_gen_hash(const InvGenTree *t, int i);
int inv_gen_tree_text(const InvGenTree *t, int i, char *out, int size);   /* (diagnostics) */
/* absorb_increment 0046922f (scrub_expressions 00468dff): an absorbed increment taken back out of a preimage, the variable
   (node[0] a register, or a read 19 of node[1]) and its step */
typedef struct { int delta, count; InvGenNode node[2]; } InvAbsorbedIncrement;
int inv_absorb_increment_generate(InvGenTree *t, InvAbsorbedIncrement *e, int max);   /* the effects' count, t the read */
int inv_absorb_increment_effect(const InvAbsorbedIncrement *e, InvGenTree *out);     /* ADD_ASSIGN(variable, step): the root */
int inv_gen_from_tree(const InvTree *t, int i, InvGenTree *out);   /* a tree of kinds as a preimage tree */
/* the value the reuse list says register r holds (inv_codexp_cached) in the place of a node of `classes` that a register
   holding it replaced (load's reuse_register_value 00485255, crunch's find_reused_register 00484db6): the value as it is
   when a class of it is one of them, else its conversion (25) to them: the register was loaded with the value of
   another class (an address register's value in a data register for a long operation: the operand retyped in place,
   backend_convert_expression_type 00489c3c, the source's cast); none for a value holding a call (expressions_equal
   00484919 compares calls by their own word).  The root, -1 none */
int inv_gen_reused_value(int r, unsigned int classes, InvGenTree *out);
int inv_gen_to_tree(const InvGenTree *g, int i, InvTree *t);       /* and back: kinds by declarations and class representatives */
/* a subtree's nodes that crunch's reads_volatile 00485fd4 visits from its root (the left operand; the right one unless
   the opcode's class flag 0x20; none below a leaf, class flag 0x10): the root's rule mode covers them */
int inv_gen_reads_visible(int opcode, int right);
/* a node's rule mode mark (InvGenNode reads) on its tree of kinds: checked, or a constant's cast read made volatile */
int inv_gen_reads_realize(InvTree *t, int x, int reads);
/* the reuse list's values read (inv_codexp_read_reuse_list): a register leaf may be a value it holds (load's
   reuse_register_value 00485255, crunch's find_reused_register 00484db6: no code) */
extern int inv_gen_reuse;
/* the code generator's register state before a link's call (known 0: not known, no constraint by it): the busy
   registers (ccm_busy_register_mask DAT_004bdc48), the blocked ones (registers_taken DAT_004bdc24: the variables'),
   the wanted register (inst's wanted rule's), the context mask (DAT_004a8468: a push's stack adjustment) */
typedef struct
{
  int known;
  unsigned int busy, blocked, context;
  int wanted;
  int pending_pop;   /* the earlier calls' argument bytes no pop has taken yet (pending_stack_pop_bytes DAT_004bcce0):
                        emit_stack_pop 00474913 prints sp += pending + this call's bytes */
} InvGenState;
int inv_inst_frame_slot(const InvGenTree *t, int i);   /* a frame slot's read (frame_off 00455426's address) */
int inv_inst_stored_register(char (*lines)[INV_LINE], int count, int r, const InvGenState *state, InvGenTree *slot);   /* the frame
                                                   slot an open spill of register r stores to (crunch(ASSIGN(slot, REG r), 0x50)) */
int inv_gen_state_order(const InvGenState *a, const InvGenState *b);   /* (the memos' order of blocked, known, wanted) */
/* the register the matcher's pending choice gives a node of `type_class` with no register (REG -1): its list's
   register rules in order (0045e840: not excluded, not blocked; a free register over a busy one, then the score: 1,
   the wanted one 2), a pass-through rule's list likewise; 14 an empty rule (pushed), -1 none */
int inv_backend_match_operand_rule_list_pending_register(const void *records, int type_class, unsigned int excluded, const InvGenState *state);
/* inst 0044db64: the lines one call wrote (rputs's text) -> the node trees, its records given */
int inv_inst_generate(const void *records, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out, int max, int *total);
/* the same for a call with its flags (inst's flags argument: 2 the auxiliary operand, crunch's ASSIGN(L, OP) under OP's
   rules; inv_inst_generate is flags 0) */
int inv_inst_generate_flags(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out,
                            int max, int *total);
extern int inv_inst_generate_direct_misses, inv_inst_generate_loaded;
void inv_inst_generate_reset(void);   /* the memo of inst calls dropped (a new lines buffer: the outermost call's) */
/* the internal functions inst's templates call ("$N<name>...$J<d>"): 1 when `name` (as the call prints it) is one, its
   arguments' bytes (the callee takes them off) and its result's register (-1: memory through the last pushed address,
   -2: the condition codes) */
int inv_inst_helper(const char *name, int *bytes, int *result);
int inv_inst_helper_reads(const char *name, int *bytes, int *result, unsigned int *reads);   /* (and the registers it reads) */
int inv_inst_helper_in_place(const char *name);   /* (a compound assignment's: its destination read too) */
int inv_inst_helpers_text(char *out, int size);   /* (their list: "name bytes result" lines) */
void inv_gen_enter(void);   /* an outermost generation starts (the memos dropped) or a nested one */
void inv_gen_leave(void);
/* load 0044d0f0: the lines one call wrote, its register -> the nodes it loaded */
void inv_load_generate_reset(void);   /* load's empty pairs dropped (inv_gen_enter, the outermost generation) */
int inv_load_generate(int target, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out, int max, int *total);
/* crunch 00421eaf: the lines one call wrote and the node as its caller sees it after (a subtree `at` of `after`) ->
   the trees before */
int inv_crunch_generate(char (*lines)[INV_LINE], int count, const InvGenTree *after, int at, const InvGenState *state, InvGenTree *out, int max,
                        int *total);
int inv_crunch_split_compound_fold(InvGenTree *t);   /* (00421eaf at 551-572: ASSIGN(L, OP(L', R)) -> OP=(L, R)) */
void inv_crunch_generate_reset(void);   /* the memo of the lines' parts dropped (a new statement's lines) */
int inv_crunch_generate_is_load(const InvGenTree *t, const InvGenState *state);   /* ASSIGN(REG temporary, x): crunch's own load */
int inv_crunch_tracked_variant(const InvGenTree *t, char (*lines)[INV_LINE], InvGenTree *x);   /* (crunch_tracked_in_lines) */
int inv_dofunc_frame_mode(int context_mode, int skeleton_mode);   /* (00445424_dofunc.inv.c: the declared locals' sum, the skeleton's mode) */
int inv_dofunc_return_memory(void);   /* (dofunc's return_in_memory, 004bd68c: the function's value returned in memory) */
int inv_dofunc_return_memory_spill(const char *line, int r, char *slot, int size);   /* (dofunc 405-411: the return
                                                                                   location's spill, a memory return) */
int inv_dofunc_return_memory_copy(const char *const *lines, int n, int r, const char *slot);   /* (dofunc 829-836: the
                                                                                   epilogue's copy through the result register) */
/* remove_sides 00457e30 (bb_aen_blk 00407e21's statement trees): an assignment only at an action tree's root; 1 when the
   preimage fits */
int inv_remove_sides_fits(const InvGenTree *t);
/* codexp 00421c63: the lines of one expression action (a wanted register, -1 none) -> the statement trees */
int inv_codexp_generate(char (*lines)[INV_LINE], int count, int wanted_register, const InvGenState *state, InvGenTree *out, int max, int *total);
/* condition_code 00421dc1: a block's condition lines and the branch's condition code -> the condition trees */
int inv_condition_code_generate(char (*lines)[INV_LINE], int count, int cc, int negated, const InvGenState *state, InvGenTree *out, int max,
                                int *total);
typedef struct
{
  const char *text;           /* the segment its parent's expansion printed */
  int length, region, seen;   /* the fragment's region (sds_replace's target region), quoted text skipped */
} InvGenSegment;
/* the SDS debug records-scope facts the links narrow by (0: none): the homes at the statement (the declarations' registers and
   frame places, inv_repl_auto_homes_note; the globals by their declarations' types) */
extern const InvHomes *inv_gen_homes;
extern int inv_gen_integer_constants;   /* (the statement's uncached pointer-compared constants read as integers: P12_INT_CONSTANTS) */
extern long inv_gen_pointer_constants;  /* (the times such a constant was read as the pointer's: the core's PCONST rows) */
/* SDS debug records's cuts (diagnostics): the times a fact narrowed a preimage where it is applied: 0 a register leaf's classes
   by its declaration (.dcl v l r, link 2), 1 a frame read's (.dcl v l +-off, link 2), 2 a global read's (.dcl v s,
   .defg, link 2; their types .dcl t / .dcl f) - 0 to 2 stay 0 since task 10: a declaration cuts no class (casts,
   lifetimes: backend_match_operand_rule_list.inv.c); 3 a register leaf kept as it is because the declarations block
   its register (.dcl v l r: registers_taken, links 3-4: no REG -1 / reused-value variant, no pending choice) */
#define INV_GEN_AB_KINDS 4
extern long inv_gen_ab_cuts[INV_GEN_AB_KINDS];
extern int inv_gen_part_parent_opcode;          /* (crunch_part's place: the parent of the part's node in its after tree, -1 none) */
extern unsigned int inv_gen_part_parent_classes;
extern long inv_gen_dropped;   /* (diagnostics) the trees inv_gen_put dropped from a full set (INV_GEN_TREES), any set */
extern long inv_gen_calls[8];   /* (diagnostics) the links' calls: crunch parts computed / memoized, inst computed / memoized,
                                  load, helper parts, last-gasp suffixes */
int inv_backend_match_operand_rule_list_generate(const void *records, const InvGenSegment *segments, int count, InvGenTree *out, int max, int *total);
int inv_rules_off(const char *id);   /* (inverse_rules.inv.c: INV_RULE_OFF names the rule: its negative control) */
int inv_make_assignment_explicit(const InvTree *t, int value);   /* (0040f033: a conversion below the assignment's the source's cast) */
int inv_make_assignment_converts(int declared, int kind);   /* (0040f033: a floating kind against an integer one) */
void inv_make_assignment_declared_representatives(InvTree *t);   /* 0040f033: a front tree's declared kinds (the core's front_c) */
int inv_make_assignment_representative(int declared, int read);   /* (0040f033: a declared kind for inst's representative) */
int inv_ccm1q_construct_81_82_explicit(const InvTree *t, int left);   /* (0040d1b4: a shift operand's conversion not its promotion) */
int inv_ccm1q_construct_81_82_count_kind(void);   /* (0040d1b4: a shift count's kind, shift_count_type's) */
int inv_genblk_generate_entry(int references, int falls_through, int conditional_before);   /* (004479d4: 2 restore, 1 keep, 0 clear) */
void inv_genblk_generate_save(int target);
int inv_genblk_generate_restore(int target);
void inv_genblk_generate_reset(void);
unsigned int inv_genblk_generate_home_notes(unsigned int live_before, unsigned int live_now, unsigned int variables, const InvHomes *homes);   /* (004479d4: the run starts' notes drop their registers' reuse entries) */
int inv_make_binary_folded_unfolded(const InvGenTree *t, int i);   /* (0040c91a_make_binary_folded.inv.c: a sum etc. of two constants) */
int inv_backend_convert_expression_type_unfolded(const InvGenTree *t, int i);   /* (00489c3c: a conversion of an integer constant) */
int inv_backend_convert_expression_type_widened_narrowing(InvTree *t, int x, int assigned_kind);   /* (00489c3c case 0x19; -1 for comparisons) */
int inv_bcall_formal_types(const InvNode *callee, const InvType **out, int max);
int inv_bcall_result_kind(const InvNode *callee);
extern int inv_backend_convert_expression_type_cast_reading;   /* the lossy reading: uncached constant addresses cast */
#define INV_CAST_VALUES 256
extern int inv_backend_convert_expression_type_cast_value[INV_CAST_VALUES], inv_backend_convert_expression_type_cast_values;   /* (the address casts' values) */
void inv_backend_convert_expression_type_device_registers(const InvDeviceName *names, int n);   /* the lvalue registers' addresses (DEVICES) */
extern int inv_backend_convert_expression_type_device_index_reading;   /* the lossy reading: a device register's uncached address indexed */
extern int inv_backend_convert_expression_type_device_value[INV_CAST_VALUES], inv_backend_convert_expression_type_device_values;   /* (their values) */
extern long inv_backend_convert_expression_type_device_casts;   /* (the device registers' uncached addresses counted: the DEVICE_CASTS row) */
int inv_backend_convert_expression_type_address_casts(InvTree *t);   /* (00489c3c: uncached constant addresses, cast under the reading) */
int inv_gen_operand_segments(const InvTemplatePart *parts, const char *const *bases, int count, int directive, InvGenSegment *seg, int max,
                             char (*scratch)[INV_LINE]);   /* (inverse_gen.inv.c) */
unsigned int inv_backend_match_operand_rule_list_accepts(const void *records, const InvGenTree *t, int i);
/* set: the lines are an adapter's text of the bytes (the core's A0 / A1 input, asm_text), an immediate's printed sign its
   choice: a constant's sign open (format_number 0048f510 prints a signed type's value signed, an unsigned one's not) */
extern int inv_gen_sign_open;
/* the image's words at addresses the code reads (the core's DATA rows, SDS debug records's image): a floating literal's label
   (float_constant_label 0044146f) has no symbol there, its words are the constant */
typedef struct { unsigned int address, words[2]; } InvGenLiteral;
void inv_gen_literals_set(const InvGenLiteral *sorted, int count);
int inv_gen_literal_words(unsigned int address, unsigned int words[2]);
/* the image's string literals at addresses the code names (the core's STRING rows: an address in the image's string
   area, its characters to the terminating zero): a string literal's label (parse_postfix_expression 0043e553's string
   token 58) has no symbol there */
typedef struct { unsigned int address; int length; const unsigned char *bytes; } InvGenString;
/* Borrows a sorted table until the next registration and invalidates earlier string-symbol lookups. */
void inv_gen_strings_set(const InvGenString *sorted, int count);
const InvGenString *inv_gen_string_at(unsigned int address);
/* the image's string area (the core's STRINGAREA row, the image's bytes from base): a literal starting at an address
   there (after a terminating zero, or the linker's 0x4E fill of an odd part at an even address), as an initializer's
   pointer names it; 0 none */
/* Registers borrowed image bytes and invalidates the previous image's string views and symbol lookups. */
void inv_gen_strings_image(const unsigned char *bytes, unsigned int base, unsigned int size, unsigned int lo, unsigned int hi);
const InvGenString *inv_gen_string_in_image(unsigned int address);
/* parse_postfix_expression 0043e553's string literal for an image's literal: its label symbol and its char array type
   (the symbol, 0 none); the C text of a literal's symbol ("..."; 0 when the symbol is no such literal) */
unsigned int inv_parse_postfix_expression_string_symbol(const InvGenString *literal, const InvType **type);
void inv_parse_postfix_expression_reset_string_symbols(void);
int inv_parse_postfix_expression_string_text(unsigned int symbol, char *out, int size);
unsigned int inv_parse_postfix_expression_string_address(unsigned int symbol);   /* its image address, 0 no literal */
int inv_parse_postfix_expression_string_literal(const InvGenString *literal, char *out, int size);   /* its C text */
/* a floating constant's text convert_decimal_double 00492fd0 reads back into the words (a float's bits in high; a
   double's high and low words), base 6 float, 7 double, 8 long double: its length, 0 none (00440cf0_parse_operator.inv.c) */
int inv_parse_operator_float_text(unsigned int high, unsigned int low, int base, char *x, int size);
/* parse_declaration_initializer 004370d9's auto object from a constant at a generated tree: the frame home's entry,
   the constant's address (1), else 0; the C printer's initializer of an object's bytes (00440cf0_parse_operator.inv.c) */
int inv_parse_declaration_initializer_generate(const InvGenTree *t, const InvHomes *h, int *entry, unsigned int *address);
int inv_parse_operator_c_initializer(const InvType *type, const unsigned char *bytes, int size, char *out, int out_size);
int inv_parse_operator_c_assignment_literal(const InvType *type, unsigned int value, char *out, int size);
/* an operand a template does not print: its list's constant rules of one value (chkcon 00470647) that constant, the
   other rules' classes an open node (opcode -1) */
int inv_backend_match_operand_rule_list_unprinted(const void *records, InvGenTree *out, int max);
/* an operand a template does not print, with a pending node (opcode -2: value 14 pushed, else its register) */
int inv_backend_match_operand_rule_list_pending(const void *records, InvGenTree *out, int max);
/* the same at the top level of a call under inst's auxiliary flag (flags 2): no register or empty rule pends there, an
   inner binary rule's two operands may both pend, the right one the auxiliary operand (its pending node flags 0x100) */
int inv_backend_match_operand_rule_list_pending_auxiliary(const void *records, InvGenTree *out, int max);

#endif
