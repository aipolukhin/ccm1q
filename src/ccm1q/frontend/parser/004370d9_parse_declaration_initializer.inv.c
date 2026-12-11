/* Inverse of parse_declaration_initializer (004370d9), from its code (the C dialect): the
   initializer's state begun (its symbol, offset 0, the scope, no code, no pending, no
   aggregate); the symbol's type copied (copy_words8) and its base (type_base_code); a
   data object (class 8) "=" (next_token 11) then "{" around an array or struct (an
   array of chars may take a bare string: next_token 58, unget_token; else unget_token
   and expect_token 39), its data laid out (layout_initializer_type: an open bound's type
   written back), the initializer finished (finish_initializer); an automatic one: the
   target (parse_postfix_value 21), "=" (expect_token 11); an array or a braced struct a
   constant copy (an anonymous class-8 symbol with a new label: ccm_create_internal_symbol,
   ccm_new_internal_name_id, copy_words8; its data label: gensym, type_alignment,
   add_data_label; laid out; its value read through a const copy: add_type_qualifier,
   make_symbol_value; an array both sides seen as a one-member struct: new_scoped_symbol
   of class 116, backend_type_size_bytes, make_tagged_type, push_new_scope,
   add_member_symbol, advance_scope_stack, the end mark, make_pointer_type, each side's
   address converted and read: make_address_of_function, backend_convert_expression_type,
   make_indirection), else the value (an optional "{": parse_nested 2 4, "}"); a statement
   label (place_new_label 32) unless homes are off or under the flags; finished; a const
   type allows the assignment (ccm_qualifier_test 0x40 1); the assignment made
   (make_assignment 51), checked (check_const_assignments) and noted
   (add_or_note_expression); the symbol flagged 2 (read after).  The value: a non-file
   scope with code.  So the trace, the states and the value are a member when the code run
   on them gives them (inv_parse_declaration_initializer_member: 1, or 0; -1 the dialect,
   references and the messages). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pdi __asm__("DAT_004be690");
extern int constructor_initializer_pdi __asm__("DAT_004bdc10");
extern int home_frames_off_pdi __asm__("DAT_004be754");
extern char anonymous_name_a_pdi[4] __asm__("DAT_004a5fcc");
extern char anonymous_name_b_pdi[4] __asm__("DAT_004a5fd0");
extern char anonymous_name_c_pdi[4] __asm__("DAT_004a5fd4");

typedef struct { const InvDriverCall *calls; int count, k; } PdiState;

static const InvDriverCall *pdi_take(PdiState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PDI_TAKE(c, kind) do { if ( !((c) = pdi_take(s, (kind))) ) return 0; } while ( 0 )
#define PDI_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

/* an address converted to the type and read */
static int pdi_through(PdiState *s, unsigned int type_header, unsigned int node, unsigned int *value)
{
  const InvDriverCall *c;
  PDI_TAKE(c, INV_DRIVER_ADDRESS_OF_FUNCTION);
  PDI_NEED(c->a == node);
  node = c->value;
  PDI_TAKE(c, INV_DRIVER_CONVERT);
  PDI_NEED(c->a == node && c->b == type_header);
  node = c->value;
  PDI_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
  PDI_NEED(c->a == node);
  *value = c->value;
  return 1;
}

static int pdi_initializer(PdiState *s, unsigned int declared_symbol, int scope_kind, int initializer_flags, int has_code_after, int *value)
{
  const InvDriverCall *c;
  unsigned int type_header, base, kind, target, initial;
  int status;
  if ( dialect_pdi || constructor_initializer_pdi )
    return -1;   /* (the dialect's constructors) */
  PDI_TAKE(c, INV_DRIVER_COPY8);
  PDI_NEED(c->b == declared_symbol + 24);
  type_header = c->a, kind = c->c & 0xff;
  PDI_TAKE(c, INV_DRIVER_BASE_CODE);
  PDI_NEED(c->a == type_header);
  base = c->value;
  if ( !inv_decay_operand_readable((const void *)declared_symbol, 24) )
    return -1;
  if ( ((const unsigned char *)declared_symbol)[20] == 8 )
  {
    unsigned int first;
    PDI_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    first = c->value;
    if ( first == 11 && (base == 768 || base == 10) )
    {
      PDI_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value != 39 )
      {
        PDI_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value == 58 && base == 768 && (kind & 0xf) == 2 )
          PDI_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        else
        {
          PDI_TAKE(c, INV_DRIVER_UNGET_TOKEN);
          PDI_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
          PDI_NEED(c->a == 39);
        }
      }
    }
    PDI_TAKE(c, INV_DRIVER_LAYOUT_INITIALIZER);
    PDI_NEED(c->a == type_header);
    if ( c->value )
    {
      PDI_TAKE(c, INV_DRIVER_COPY8);
      PDI_NEED(c->a == declared_symbol + 24 && c->b == type_header);
    }
    if ( first == 13 )
    {
      PDI_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
      PDI_NEED(c->a == 14);
    }
    PDI_TAKE(c, INV_DRIVER_FINISH_INITIALIZER);
    *value = scope_kind != 1 && has_code_after;
    return 1;
  }
  PDI_TAKE(c, INV_DRIVER_KIND8);
  PDI_NEED(c->a == type_header);
  if ( c->value )
    return -1;   /* (a reference: the dialect's) */
  PDI_TAKE(c, INV_DRIVER_PARSE_POSTFIX_VALUE);
  PDI_NEED(c->a == 21);
  target = c->value;
  PDI_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  PDI_NEED(c->a == 11);
  {
    int aggregate = base == 768;
    if ( !aggregate && base == 10 )
    {
      PDI_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      aggregate = c->value == 39;
    }
    if ( aggregate )
    {
      unsigned int label, text, alignment, constant_type, symbol, space_after;
      PDI_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
      PDI_NEED(c->b == (unsigned int)anonymous_name_a_pdi && c->c == 8 && !c->d);
      symbol = c->value;
      PDI_TAKE(c, INV_DRIVER_NEW_NAME_ID);
      label = c->value;
      PDI_TAKE(c, INV_DRIVER_COPY8);
      PDI_NEED(c->a == symbol + 24 && c->b == type_header);
      PDI_TAKE(c, INV_DRIVER_GENSYM);
      PDI_NEED(c->a == label);
      text = c->value;
      PDI_TAKE(c, INV_DRIVER_TYPE_ALIGNMENT);
      PDI_NEED(c->a == type_header);
      alignment = c->value;
      PDI_TAKE(c, INV_DRIVER_ADD_DATA_LABEL);
      PDI_NEED(c->a == 4 && c->b == alignment && c->c == text);
      PDI_TAKE(c, INV_DRIVER_LAYOUT_INITIALIZER);
      PDI_NEED(c->a == type_header);
      space_after = c->e;   /* (the data space after the layout) */
      if ( c->value )
      {
        PDI_TAKE(c, INV_DRIVER_COPY8);
        PDI_NEED(c->a == declared_symbol + 24 && c->b == type_header);
      }
      PDI_TAKE(c, INV_DRIVER_COPY8);
      PDI_NEED(c->b == type_header);
      constant_type = c->a;
      if ( space_after == 4 )   /* (still the constant space: a const copy) */
      {
        PDI_TAKE(c, INV_DRIVER_ADD_QUALIFIER);
        PDI_NEED(c->a == constant_type && c->b == 64 && c->c == 1);
      }
      PDI_TAKE(c, INV_DRIVER_SYMBOL_VALUE);
      PDI_NEED(c->a == symbol && c->b == constant_type && !c->c);   /* (the slot's symbol) */
      initial = c->value;
      if ( base == 768 )
      {
        unsigned int tag, struct_type;
        PDI_TAKE(c, INV_DRIVER_NEW_SCOPED);
        PDI_NEED(c->b == (unsigned int)anonymous_name_b_pdi && c->c == 116);
        tag = c->value, declared_symbol = tag;   /* (the parameter now the array's struct tag) */
        PDI_TAKE(c, INV_DRIVER_TYPE_SIZE);
        PDI_NEED(c->a == type_header);
        PDI_TAKE(c, INV_DRIVER_MAKE_TAGGED);
        PDI_NEED(c->b == tag);
        struct_type = c->a;
        PDI_TAKE(c, INV_DRIVER_PUSH_NEW_SCOPE);
        PDI_TAKE(c, INV_DRIVER_ADD_MEMBER);
        PDI_NEED(c->a == tag && c->b == type_header && !c->c);
        PDI_TAKE(c, INV_DRIVER_ADVANCE_SCOPE_STACK);
        PDI_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
        PDI_NEED(c->b == (unsigned int)anonymous_name_c_pdi && c->c == 117 && !c->d);
        PDI_TAKE(c, INV_DRIVER_MAKE_POINTER);
        PDI_NEED(c->a == struct_type && c->b == type_header);
        if ( (status = pdi_through(s, type_header, target, &target)) != 1 || (status = pdi_through(s, type_header, initial, &initial)) != 1 )
          return status;
      }
    }
    else
    {
      int in_braces;
      PDI_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( (in_braces = c->value == 39) )
      {
        PDI_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PDI_NEED(c->a == 39);
      }
      PDI_TAKE(c, INV_DRIVER_PARSE_NESTED);
      PDI_NEED(c->a == 2 && c->b == 4);
      initial = c->value;
      if ( in_braces )
      {
        PDI_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PDI_NEED(c->a == 40);
      }
    }
  }
  if ( !home_frames_off_pdi && !initializer_flags )
  {
    PDI_TAKE(c, INV_DRIVER_FOLD_STEP);
    PDI_NEED(c->a == 0x454de0 && c->b == 32);   /* (place_new_label) */
  }
  PDI_TAKE(c, INV_DRIVER_FINISH_INITIALIZER);
  PDI_TAKE(c, INV_DRIVER_KIND8);
  PDI_NEED(c->a == type_header && !c->value);
  PDI_TAKE(c, INV_DRIVER_QUALIFIER);
  PDI_NEED(c->a == type_header && c->b == 0x40 && c->c == 1);
  PDI_TAKE(c, INV_DRIVER_MAKE_ASSIGNMENT);
  PDI_NEED(c->a == 51 && c->b == target && c->c == initial);
  {
    unsigned int assignment = c->value;
    PDI_TAKE(c, INV_DRIVER_CHECK_CONST);
    PDI_NEED(c->a == assignment);
    PDI_TAKE(c, INV_DRIVER_ADD_OR_NOTE);
    PDI_NEED(c->a == c[-1].value);
  }
  if ( !inv_decay_operand_readable((const void *)declared_symbol, 12) || !(((const unsigned int *)declared_symbol)[2] & 2) )
    return 0;
  *value = scope_kind != 1;
  return 1;
}

int inv_parse_declaration_initializer_member(unsigned int declared_symbol, int scope_kind, int initializer_flags, int has_code_after, int value,
                                             const InvDriverCall *calls, int count)
{
  PdiState s;
  int status, got;
  s.calls = calls, s.count = count, s.k = 0;
  status = pdi_initializer(&s, declared_symbol, scope_kind, initializer_flags, has_code_after, &got);
  return status != 1 ? status : s.k == count && (got != 0) == (value != 0);
}

/* The generating direction (the decompiler, Phase 12 task 12): an auto object initialized from a constant (its lines
   141-217, an array (base code 768) or a structure with '{'): ccm_create_internal_symbol 004291f5 makes an anonymous
   constant (flag 8, a label of ccm_new_internal_name_id 004058a7 in data space 4: add_data_label 0040a178), the
   initializer's elements fill it (layout_initializer_type 00449dc1; initialize_array 0044a659, initialize_struct
   0044a9cb, initialize_scalar 00449ec9), an array is taken on both sides as a structure of its size (make_tagged_type,
   make_indirection of the converted addresses), and make_assignment 0040f033 makes the assignment 51 of the object and
   the constant, which inst's block copy templates print.  The constant's label (gensym 004057f5's internal label) has
   no symbol in the image: a generated assignment 51 whose target is the indirection of a frame address an object's
   home starts at (the frame base A7 plus its offset) and whose source is the indirection of a constant address is the
   declaration's initializer.  *entry the object's, *address the constant's: 1; else 0.  O(the homes) */
int inv_parse_declaration_initializer_generate(const InvGenTree *t, const InvHomes *h, int *entry, unsigned int *address)
{
  const InvGenNode *a, *target, *source, *sum, *constant;
  int into;
  *entry = 0;
  if ( t->root < 0 || (a = &t->node[t->root])->opcode != 51 || a->left < 0 || a->right < 0 )
    return 0;
  target = &t->node[a->left], source = &t->node[a->right];
  if ( target->opcode != 19 || source->opcode != 19 || target->left < 0 || source->left < 0 )
    return 0;
  sum = &t->node[target->left], constant = &t->node[source->left];
  if ( constant->opcode == 8 && constant->form == '0' && sum->opcode == 10 && sum->value >= 8 && sum->value < 15 && h->temp[sum->value]
       && !h->reg[sum->value] && h->temp_value[sum->value].root >= 0
       && h->temp_value[sum->value].node[h->temp_value[sum->value].root].opcode == OP_VARIABLE && !inv_rules_off("initializer_temporary_address") )
  {
    /* (the object's address opt_freq's temporary holds, alloc_expression 00403754's frame address `LEA %-_998-0x1C(A7),A3`
       noted as the variable (the TEMP row): the block copy's destination register copied from it, `MOVE.L A3,A0`
       (the recorded example's HDDash, VDash: their addresses passed often after).  Traced: the original compiler trace
       local_array_init.c, analysis/phase12/traces/local-array-temporary-v1.txt) */
    *entry = (int)h->temp_value[sum->value].node[h->temp_value[sum->value].root].value;
    *address = (unsigned int)constant->value;
    return 1;
  }
  if ( constant->opcode != 8 || constant->form != '0' || sum->opcode != 72 || sum->left < 0 || sum->right < 0
       || t->node[sum->left].opcode != 10 || t->node[sum->left].value != 15 || t->node[sum->right].opcode != 8 )
    return 0;
  if ( !inv_repl_auto_homes_frame(h, t->node[sum->right].value, entry, &into) || into )
    return *entry = 0, 0;
  *address = (unsigned int)constant->value;
  return 1;
}
