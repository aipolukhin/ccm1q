/* Inverse of parse_postfix_expression (0043e553), from its code (the C dialect): the
   pending indirection cleared; the first token (under parse flag 1 the pending identifier,
   else next_token, a name copied: copy_token_name); then by token:
     "(" a cast (parse_type_specifiers with a type: parse_declared_type 2, ")",
       parse_unary_value, convert_for_address flagged 0x100: no postfix operators) or a
       parenthesized expression (parse_comma_expression, flag 1 for a pending identifier;
       ")");
     a name: its symbol (ccm_find_internal_symbol 0: class, flags, scope and words in its
       record; undeclared or out of scope: before "(" (peek_token) an implicit function int f()
       (implicit_function_derivations, declare_implicit_symbol with parse flag 4: the symbol
       read after), else the message: refused) by
       class: data (1, 8, 0x10; 0x64 through its class-16 symbol; 0x67 static) a symbol
       reference (copy_words8, make_symbol_reference) pending an indirection; a local
       (0x60, 0x67) flagged 2 and its variable node (make_variable_node) pending an
       indirection (the symbol use limit refused); a register variable (0x61) its
       register node (make_register_node); an enumerator (0x62) an int constant
       (make_typed_constant, normalize_constant);
     a string (58): a new label (ccm_new_internal_name_id, new_valued_label_symbol 8),
       its data (type_alignment, emit_string_data 1), its array type (allocate_derivation_table,
       set_derivation 3) and the reference (make_symbol_reference 1) pending an indirection;
     a character constant (59): its characters (begin_char_constant, next_char_constant_char,
       each fitting the char width: fits_unsigned) shifted into an int constant, one
       character converted through char (backend_convert_expression_type twice);
     a number (60): its text (copy_number_token_text) in decimal, octal or hex with u and l
       suffixes, the kind by fits_signed/fits_unsigned of the int and of the kind's width,
       or a floating constant (convert_decimal_double, its f/l suffix; overflow refused);
   then postfix operators until another token (given back): a call (the callee's pending
   indirection applied, decayed, a pointer to a function: make_indirection; the arguments
   parse_expression flag 2, decayed; bcall; a non-void result's rule: backend_type_class,
   backend_select_result_rule, its frame bytes); a subscript (parse_expression, the base's
   indirection applied, ccm1q_construct_72, make_indirection, "]"); "." and "->" a member of
   a struct or union pointer (header_is_pointer, derivation_kind_at 1; copy_token_name;
   ccm_header_base_step, complete_struct_descriptor, find_member_record; the member's type
   qualified as its struct (ccm_qualifier_test, add_type_qualifier), its offset constant
   (make_member_offset_constant), the sum and its indirection); ++ and -- postfix
   (make_increment).  The dialect's paths, the messages and the listing note are
   refused.  So the trace, the value and the pending indirection after are a member when
   the code run on them gives them (inv_parse_postfix_expression_member: 1, or 0; -1
   those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_ppe __asm__("DAT_004be690");
extern char listing_open_ppe __asm__("DAT_004a26b0");
extern int symbol_use_limit_active_ppe __asm__("DAT_004bd6d0");
extern unsigned short symbol_use_limit_position_ppe __asm__("DAT_004bd6d4");
extern unsigned int int_type_header_ppe __asm__("DAT_004b4b68");
extern short char_type_width_ppe __asm__("DAT_004bdb84");
extern short int_type_width_ppe __asm__("DAT_004bdb88");
extern short type_widths_ppe[16] __asm__("DAT_004bdb80");
extern int char_kind_code_ppe __asm__("DAT_004b4b3c");
extern unsigned char digit_values_ppe[256] __asm__("DAT_004becc0");

typedef struct { const InvDriverCall *calls; int count, k; } PpeState;

static const InvDriverCall *ppe_take(PpeState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PPE_TAKE(c, kind) do { if ( !((c) = ppe_take(s, (kind))) ) return 0; } while ( 0 )
#define PPE_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PPE_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a symbol reference pending an indirection (LABEL_83) */
static int ppe_reference(PpeState *s, unsigned int symbol, unsigned int *source)
{
  const InvDriverCall *c;
  unsigned int destination;
  PPE_TAKE(c, INV_DRIVER_COPY8);
  PPE_NEED(c->b == symbol + 24);
  destination = c->a;
  PPE_TAKE(c, INV_DRIVER_SYMBOL_REF);
  PPE_NEED(c->a == symbol && c->b == destination && !c->c);
  *source = c->value;
  return 1;
}

/* a local's variable node pending an indirection (LABEL_54) */
static int ppe_variable(PpeState *s, const InvDriverCall *found, unsigned int *source)
{
  const InvDriverCall *c;
  if ( symbol_use_limit_active_ppe && (found->out & 0xffff) < symbol_use_limit_position_ppe )
    return -1;   /* (the symbol use limit's message) */
  PPE_TAKE(c, INV_DRIVER_MAKE_VARIABLE_NODE);
  PPE_NEED(c->a == found->value);
  *source = c->value;
  return 1;
}

/* a name: its symbol by class; pending set for references and variables */
static int ppe_name(PpeState *s, int parse_flags, unsigned int *source, unsigned int *pending)
{
  const InvDriverCall *c, *found;
  InvDriverCall implicit;
  int status;
  PPE_TAKE(found, INV_DRIVER_FIND_SYMBOL);
  PPE_NEED(!found->a);
  if ( !found->value || ((found->c & 0x20) && (found->d & 0xffff) != found->e) )
  {
    unsigned int table, symbol;
    PPE_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    if ( c->value != 13 )
      return -1;   /* (undeclared, not called: the message) */
    PPE_TAKE(c, INV_DRIVER_IMPLICIT_DERIVATIONS);
    table = c->value;
    PPE_TAKE(c, INV_DRIVER_DECLARE_IMPLICIT);   /* (int f(): kind 20, one derivation, the table) */
    PPE_NEED(c->b == (unsigned int)(parse_flags & 4) && !c->c && c->d == 0x114 && c->e == table);
    symbol = c->value;
    if ( !inv_decay_operand_readable((const void *)symbol, 24) )
      return 0;
    implicit.kind = INV_DRIVER_FIND_SYMBOL, implicit.value = symbol, implicit.b = *(const unsigned char *)(symbol + 20),
    implicit.c = ((const unsigned int *)symbol)[2], implicit.e = ((const unsigned int *)symbol)[1], implicit.out = *(const unsigned short *)(symbol + 16);
    found = &implicit;   /* (the symbol declared, read now) */
  }
  if ( listing_open_ppe )
    return -1;   /* (the listing note) */
  switch ( found->b & 0xff )
  {
  case 1: case 8: case 0x10:
    *pending = 1;
    return ppe_reference(s, found->value, source);
  case 0x60:
    *pending = 1;
    return ppe_variable(s, found, source);
  case 0x61:
    PPE_TAKE(c, INV_DRIVER_MAKE_REGISTER);
    PPE_NEED(c->a == found->e && c->b == found->value + 24);
    *source = c->value;
    return 1;
  case 0x62:
    {
      unsigned int node;
      PPE_TAKE(c, INV_DRIVER_COPY8);
      PPE_NEED(c->b == found->value + 24);
      PPE_TAKE(c, INV_DRIVER_TYPED_CONSTANT);
      PPE_NEED(c->a == found->e && c->b == (unsigned int)&int_type_header_ppe);
      node = c->value;
      PPE_TAKE(c, INV_DRIVER_NORMALIZE);
      PPE_NEED(c->a == node);
      *source = node;
      return 1;
    }
  case 0x64:
    {
      const InvDriverCall *class16;
      PPE_TAKE(class16, INV_DRIVER_FIND_SYMBOL);
      PPE_NEED(class16->a == 16);
      if ( !class16->value )
        return -1;   /* (primary: a diagnostic) */
      *pending = 1;
      return ppe_reference(s, class16->value, source);
    }
  case 0x67:
    *pending = 1;
    if ( found->c & 1 )
      return ppe_reference(s, found->value, source);
    PPE_RUN(ppe_variable(s, found, source));
    return 1;
  default:
    return -1;   /* (type names: the message; a table failure) */
  }
}

/* a string literal */
static int ppe_string(PpeState *s, unsigned int *source)
{
  const InvDriverCall *c;
  unsigned int label, symbol, destination, data_label;
  PPE_TAKE(c, INV_DRIVER_NEW_NAME_ID);
  label = c->value;
  PPE_TAKE(c, INV_DRIVER_NEW_VALUED_LABEL);
  PPE_NEED(c->a == label && c->b == 8);
  symbol = c->value;
  {
    unsigned int label_number = c->e;
    PPE_TAKE(c, INV_DRIVER_TYPE_ALIGNMENT);
    destination = c->a;
    PPE_TAKE(c, INV_DRIVER_STRING_DATA);
    PPE_NEED(c->a == 1 && c->b == c[-1].value && c->c == label_number && !c->d);
    data_label = c->value;
  }
  PPE_TAKE(c, INV_DRIVER_ALLOCATE_TABLE);
  PPE_NEED(c->a == destination + 4 && c->b == 1);
  PPE_TAKE(c, INV_DRIVER_SET_DERIVATION);
  PPE_NEED(c->a == destination && !c->b && c->c == 3 && c->d == data_label);
  PPE_TAKE(c, INV_DRIVER_SYMBOL_REF);
  PPE_NEED(c->a == symbol && c->b == destination && c->c == 1);
  *source = c->value;
  return 1;
}

/* a character constant */
static int ppe_character(PpeState *s, unsigned int *source)
{
  const InvDriverCall *c;
  unsigned int node, value = 0, bits = 8 * (unsigned int)char_type_width_ppe;
  int count = 0;
  PPE_TAKE(c, INV_DRIVER_INT_CONSTANT);
  PPE_NEED(!c->a);
  node = c->value;
  PPE_TAKE(c, INV_DRIVER_BEGIN_CHAR);
  for ( ;; )
  {
    unsigned int character;
    PPE_TAKE(c, INV_DRIVER_NEXT_CHAR);
    if ( c->d & 0xff )
      break;
    character = c->value;
    ++count;
    PPE_TAKE(c, INV_DRIVER_FITS_UNSIGNED);
    PPE_NEED(c->a == character && c->b == bits);
    if ( !c->value )
      return -1;   /* (invalid character value: the message) */
    value = (value << bits) + character;
  }
  if ( count == 1 )
  {
    unsigned int target;
    PPE_TAKE(c, INV_DRIVER_COPY8);
    PPE_NEED(c->b == node);
    target = c->a;
    PPE_TAKE(c, INV_DRIVER_COPY8);
    PPE_NEED(c->b == node);
    PPE_TAKE(c, INV_DRIVER_CONVERT);
    PPE_NEED(c->a == node && c->b == target && (c->d & 0xff) == (unsigned int)(char_kind_code_ppe & 0xff));
    node = c->value;
    PPE_TAKE(c, INV_DRIVER_CONVERT);
    PPE_NEED(c->a == node);
    node = c->value;
    PPE_TAKE(c, INV_DRIVER_NORMALIZE);
    PPE_NEED(c->a == node);
  }
  else
  {
    PPE_TAKE(c, INV_DRIVER_NORMALIZE);
    PPE_NEED(c->a == node && c->d == value);
  }
  *source = node;
  return 1;
}

/* a number */
static int ppe_number(PpeState *s, unsigned int *source)
{
  const InvDriverCall *c;
  unsigned int node, value = 0, kind = 4, qualifiers = 0, length, k;
  char text[17];
  int hex;
  PPE_TAKE(c, INV_DRIVER_INT_CONSTANT);
  PPE_NEED(!c->a);
  node = c->value;
  PPE_TAKE(c, INV_DRIVER_COPY_NUMBER_TEXT);
  if ( (length = c->b) > 15 )
    return -1;   /* (a text beyond the record's bytes) */
  memcpy(text, &c->c, 12), memcpy(text + 12, &c->out, 4), text[16] = 0;
  PPE_NEED(strlen(text) == length);
  hex = text[0] == '0' && (text[1] == 'x' || text[1] == 'X');
  if ( !hex && strcspn(text, ".eE") < length )   /* (a floating constant) */
  {
    unsigned int consumed, constant_kind = 7;
    int converted;
    PPE_TAKE(c, INV_DRIVER_DECIMAL_DOUBLE);
    PPE_NEED(c->a == node + 0x1c && c->c == (unsigned int)-1);
    consumed = c->out, converted = (int)c->value;
    if ( !consumed || converted == 1 || converted == -1 || consumed > length )
      return -1;   /* (constant invalid or overflow: the message) */
    PPE_TAKE(c, INV_DRIVER_DOUBLE_IS_INFINITE);
    PPE_NEED(c->a == node + 0x1c);
    if ( c->value )
      return -1;
    PPE_TAKE(c, INV_DRIVER_DOUBLE_IS_DENORMAL);
    PPE_NEED(c->a == node + 0x1c);
    if ( c->value )
      return -1;
    if ( text[consumed] == 'f' || text[consumed] == 'F' )
      constant_kind = 6, ++consumed;
    else if ( text[consumed] == 'l' || text[consumed] == 'L' )
      constant_kind = 8, ++consumed;
    if ( text[consumed] )
      return -1;   /* (constant invalid: the message) */
    (void)constant_kind;
    PPE_TAKE(c, INV_DRIVER_NORMALIZE);
    PPE_NEED(c->a == node);
    *source = node;
    return 1;
  }
  while ( length )   /* (the suffixes from the end: l and u) */
  {
    int suffix = text[length - 1] >= 'A' && text[length - 1] <= 'Z' ? text[length - 1] + 32 : text[length - 1];
    if ( suffix != 'l' && suffix != 'u' )
      break;
    if ( suffix == 'l' )
      kind = 5;
    else
      qualifiers = 32;
    text[--length] = 0;
  }
  if ( text[0] == '0' )
  {
    unsigned int base = hex ? 16 : 8;
    for ( k = hex ? 2 : 1; text[k]; ++k )
    {
      unsigned int digit = digit_values_ppe[(unsigned char)text[k]];
      value *= base;
      if ( digit >= base )
        return -1;   /* (constant invalid: the message) */
      value += digit;
    }
    PPE_TAKE(c, INV_DRIVER_FITS_UNSIGNED);
  }
  else
  {
    int is_unsigned = qualifiers != 0;
    for ( k = 0; text[k]; ++k )
    {
      unsigned int digit = digit_values_ppe[(unsigned char)text[k]];
      value *= 10;
      if ( digit >= 10 )
        return -1;   /* (constant invalid: the message) */
      value += digit;
    }
    if ( is_unsigned )
      PPE_TAKE(c, INV_DRIVER_FITS_UNSIGNED);
    else
      PPE_TAKE(c, INV_DRIVER_FITS_SIGNED);
  }
  PPE_NEED(c->a == value && c->b == 8 * (unsigned int)int_type_width_ppe);
  if ( !c->value )
    kind = 5;
  PPE_TAKE(c, INV_DRIVER_FITS_UNSIGNED);
  PPE_NEED(c->a == value && c->b == 8 * (unsigned int)type_widths_ppe[kind] - 1);
  PPE_TAKE(c, INV_DRIVER_NORMALIZE);
  PPE_NEED(c->a == node && c->d == value);
  *source = node;
  return 1;
}

/* the postfix operators (LABEL_191) */
static int ppe_postfix(PpeState *s, int parse_flags, unsigned int pending_at, unsigned int *source, unsigned int *pending)
{
  const InvDriverCall *c;
  int inner = parse_flags & 4;
  if ( parse_flags & 0x10 )
    return 1;
  for ( ;; )
  {
    unsigned int token, operand;
    PPE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    token = c->value;
    if ( token == 13 || token == 15 || token == 29 || token == 31 || token == 35 || token == 36 )
    {
      if ( token == 15 )
      {
        unsigned int index;
        PPE_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
        PPE_NEED(c->a == (unsigned int)inner);
        index = c->value;
        PPE_TAKE(c, INV_DRIVER_APPLY_PENDING);
        PPE_NEED(c->a == *source && c->b == pending_at);
        *pending = 0;
        PPE_TAKE(c, INV_DRIVER_CONSTRUCT);
        PPE_NEED(c->a == 0x40d422 && c->b == c[-1].value && c->c == index);
        PPE_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
        PPE_NEED(c->a == c[-1].value);
        *source = c->value;
        PPE_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PPE_NEED(c->a == 16);
        continue;
      }
      PPE_TAKE(c, INV_DRIVER_APPLY_PENDING);
      PPE_NEED(c->a == *source && c->b == pending_at);
      *pending = 0, operand = c->value;
      if ( token == 35 || token == 36 )
      {
        PPE_TAKE(c, INV_DRIVER_INCREMENT);
        PPE_NEED(c->a == operand && c->b == (token == 35) && c->c == 1);
        *source = c->value;
        continue;
      }
      if ( token == 29 )
      {
        PPE_TAKE(c, INV_DRIVER_ADDRESS_OF_FUNCTION);
      }
      else
      {
        PPE_TAKE(c, INV_DRIVER_DECAY);
      }
      PPE_NEED(c->a == operand);
      *source = c->value;
      if ( token == 13 )   /* (a call) */
      {
        unsigned int callee_opcode = (c->c >> 16) & 0xff, second = 0;
        PPE_TAKE(c, INV_DRIVER_IS_POINTER);
        PPE_NEED(c->a == *source);
        if ( !c->value )
        {
          PPE_TAKE(c, INV_DRIVER_KIND16);
          PPE_NEED(c->a == *source);
          if ( !c->value )
            return -1;   /* (expected function to left of paren: the message) */
        }
        {
          unsigned int destination;
          PPE_TAKE(c, INV_DRIVER_BASE_STEP);
          PPE_NEED(c->a == *source);
          destination = c->b;
          PPE_TAKE(c, INV_DRIVER_IS_FUNCTION);
          PPE_NEED(c->a == destination);
          if ( !c->value )
            return -1;   /* (expected function to left of paren: the message) */
        }
        (void)callee_opcode;
        PPE_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
        PPE_NEED(c->a == *source);
        *source = c->value;
        PPE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value != 14 )
        {
          PPE_TAKE(c, INV_DRIVER_UNGET_TOKEN);
          PPE_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
          PPE_NEED(c->a == (unsigned int)(inner | 2));
          PPE_TAKE(c, INV_DRIVER_DECAY);
          PPE_NEED(c->a == c[-1].value);
          second = c->value;
          PPE_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
          PPE_NEED(c->a == 14);
        }
        PPE_TAKE(c, INV_DRIVER_BCALL);
        PPE_NEED(c->a == second && c->b == *source);
        *source = c->value;
        PPE_TAKE(c, INV_DRIVER_IS_VOID);
        PPE_NEED(c->a == *source);
        if ( !c->value )
        {
          PPE_TAKE(c, INV_DRIVER_TYPE_CLASS);
          PPE_NEED(c->a == *source);
          PPE_TAKE(c, INV_DRIVER_SELECT_RESULT);
          PPE_NEED(c->a == c[-1].value);
          if ( c->out )
          {
            PPE_TAKE(c, INV_DRIVER_TYPE_SIZE);
            PPE_NEED(c->a == *source);
          }
        }
        continue;
      }
      /* "." or "->": a member of a struct or union pointer (LABEL_211) */
      {
        unsigned int destination, descriptor, member, member_type, offset_node;
        PPE_TAKE(c, INV_DRIVER_IS_POINTER);
        PPE_NEED(c->a == *source);
        if ( !c->value )
          return -1;   /* (structure (pointer) should precede: the message) */
        PPE_TAKE(c, INV_DRIVER_DERIVATION_KIND);
        PPE_NEED(c->a == *source && c->b == 1);
        if ( c->value || ((c->e & 0xf) != 0xa && (c->e & 0xf) != 0xc) )   /* (its kind byte at the call: the code clears it after) */
          return -1;   /* (the message) */
        PPE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value != 57 )
          return -1;   /* (need member after . or ->: the message) */
        PPE_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
        PPE_TAKE(c, INV_DRIVER_BASE_STEP);
        PPE_NEED(c->a == *source);
        destination = c->b;
        PPE_TAKE(c, INV_DRIVER_COMPLETE_DESCRIPTOR);
        PPE_NEED(c->a == destination);
        descriptor = c->value;
        PPE_TAKE(c, INV_DRIVER_FIND_MEMBER);
        PPE_NEED(c->a == descriptor);
        if ( !(member = c->value) || listing_open_ppe || !inv_decay_operand_readable((const void *)member, 32) )
          return -1;   /* (has no member: the message; the listing note) */
        PPE_TAKE(c, INV_DRIVER_COPY8);
        PPE_NEED(c->b == member + 24);
        member_type = c->a;
        PPE_TAKE(c, INV_DRIVER_QUALIFIER);
        PPE_NEED(c->a == destination && c->b == 0x40 && c->c == 1);
        if ( c->value )
        {
          PPE_TAKE(c, INV_DRIVER_ADD_QUALIFIER);
          PPE_NEED(c->a == member_type && c->b == 64 && c->c == 1);
        }
        PPE_TAKE(c, INV_DRIVER_QUALIFIER);
        PPE_NEED(c->a == destination && c->b == 0x80 && c->c == 2);
        if ( c->value )
        {
          PPE_TAKE(c, INV_DRIVER_ADD_QUALIFIER);
          PPE_NEED(c->a == member_type && c->b == 128 && c->c == 2);
        }
        PPE_TAKE(c, INV_DRIVER_MEMBER_OFFSET);
        PPE_NEED(c->a == ((const unsigned int *)member)[1] && c->b == member_type);
        offset_node = c->value;
        PPE_TAKE(c, INV_DRIVER_CONSTRUCT);
        PPE_NEED(c->a == 0x40d422 && c->b == *source && c->c == offset_node);
        PPE_TAKE(c, INV_DRIVER_MAKE_INDIRECTION);
        PPE_NEED(c->a == c[-1].value);
        *source = c->value;
        PPE_TAKE(c, INV_DRIVER_KIND8);
        PPE_NEED(c->a == member_type);
        if ( c->value )
          return -1;   /* (a reference member: the dialect's) */
      }
      continue;
    }
    PPE_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    return 1;
  }
}

static int ppe_expression(PpeState *s, int parse_flags, unsigned int pending_at, int identifier_present, int after_scope_operator, unsigned int *source,
                          unsigned int *pending)
{
  const InvDriverCall *c;
  unsigned int token;
  int inner = parse_flags & 4, status;
  *pending = 0;
  if ( dialect_ppe || after_scope_operator )
    return -1;   /* (the dialect's scope operator) */
  if ( (parse_flags & 1) && identifier_present )
    token = 57;
  else
  {
    PPE_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    token = c->value;
    if ( token == 57 && !(parse_flags & 1) )
      PPE_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
  }
  switch ( token )
  {
  case 13:
    {
      unsigned int specifier_at, out;
      PPE_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
      PPE_NEED(!c->d);
      specifier_at = c->a, out = c->out;
      if ( out & 0xffff )
        return -1;   /* (storage class invalid in type name: the message) */
      if ( (out >> 16) & 0xff )   /* (a cast) */
      {
        unsigned int cast_type;
        PPE_TAKE(c, INV_DRIVER_PARSE_DECLARED_TYPE);
        PPE_NEED(c->a == specifier_at && c->c == 2);
        cast_type = c->b;
        PPE_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PPE_NEED(c->a == 14);
        PPE_TAKE(c, INV_DRIVER_PARSE_UNARY_VALUE);
        PPE_NEED(c->a == (unsigned int)inner);
        PPE_TAKE(c, INV_DRIVER_CONVERT_FOR_ADDRESS);
        PPE_NEED(c->a == c[-1].value && c->b == cast_type);
        *source = c->value;
        return 1;
      }
      {
        unsigned int identifier_pending = c->e;
        PPE_TAKE(c, INV_DRIVER_PARSE_COMMA);
        PPE_NEED(c->a == (unsigned int)(identifier_pending ? inner | 1 : inner) && c->b == pending_at);
        *source = c->value, *pending = c->out & 0xff;
        PPE_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
        PPE_NEED(c->a == 14);
      }
    }
    break;
  case 57: case 118:
    PPE_RUN(ppe_name(s, parse_flags, source, pending));
    break;
  case 58:
    *pending = 1;
    PPE_RUN(ppe_string(s, source));
    break;
  case 59:
    PPE_RUN(ppe_character(s, source));
    break;
  case 60:
    PPE_RUN(ppe_number(s, source));
    break;
  default:
    return -1;   /* (53, 123: the dialect's; invalid expression: a syntax error) */
  }
  return ppe_postfix(s, parse_flags, pending_at, source, pending);
}

int inv_parse_postfix_expression_member(int parse_flags, unsigned int pending_at, int identifier_present, int after_scope_operator, unsigned int value,
                                        unsigned int pending_after, const InvDriverCall *calls, int count)
{
  PpeState s;
  unsigned int got, pending;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = ppe_expression(&s, parse_flags, pending_at, identifier_present, after_scope_operator, &got, &pending);
  return status != 1 ? status : s.k == count && got == value && (pending_after & 0xff) == pending;
}

/* parse_postfix_expression's string literal (its string token 58, lines 779-795) for an image's literal (the core's
   STRING row: the decompiler's direction): the label (ccm_new_internal_name_id, new_valued_label_symbol 8; its flags
   | 9, +48 cleared under 0x40) and the char array type (char_kind_code | 0x50, allocate_derivation_table 1,
   set_derivation 3 with the count emit_string_data 00409c39 returns: each character's char width and the terminating
   zero's); the literal's data (emit_string_data's action of the current block) is the parse's output, not the
   reference's: the characters stay the printer's (inv_parse_postfix_expression_string_text).  One symbol per address
   (the code naming one literal twice names one label).  Traced: the original compiler trace
   analysis/phase12/traces/string-literal-v1.txt.  The symbol, 0 none.  O(log literals) a lookup, O(1) a new one */
extern int ccm_new_internal_name_id_ppe(void) __asm__("FUN_004058a7");
extern unsigned int *__cdecl ccm_create_internal_symbol_ppe(unsigned int *out, char *name, char symbol_class, int hash_it) __asm__("FUN_004291f5");
extern int token_position_ppe __asm__("DAT_004be4d4");
extern char labels_used_ppe __asm__("DAT_004bd6f8");
extern unsigned int *__cdecl allocate_derivation_table_ppe(unsigned int *table, int count) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_ppe(int header, int index, int kind, int value) __asm__("FUN_004858ba");
typedef struct
{
  unsigned int address, symbol;
  InvType type;
  const InvGenString *literal;
} PpeLiteral;
static void *ppe_by_address, *ppe_by_symbol;
static void ppe_keep_literal(void *literal)
{
  (void)literal;
}

/* Drop both indices before the registered image expires. O(literals) time, O(tree height) stack. */
void inv_parse_postfix_expression_reset_string_symbols(void)
{
  if ( ppe_by_symbol )
    tdestroy(ppe_by_symbol, ppe_keep_literal);
  if ( ppe_by_address )
    tdestroy(ppe_by_address, free);
  ppe_by_address = ppe_by_symbol = 0;
}

static int ppe_literal_address(const void *a, const void *b)
{
  unsigned int x = ((const PpeLiteral *)a)->address, y = ((const PpeLiteral *)b)->address;
  return x < y ? -1 : x > y;
}
static int ppe_literal_symbol(const void *a, const void *b)
{
  unsigned int x = ((const PpeLiteral *)a)->symbol, y = ((const PpeLiteral *)b)->symbol;
  return x < y ? -1 : x > y;
}
/* (the literal's symbol and type, made once per address: see above.  O(log literals)) */
unsigned int inv_parse_postfix_expression_string_symbol(const InvGenString *literal, const InvType **type)
{
  PpeLiteral key, *made, **found;
  unsigned int symbol;
  if ( !literal || inv_rules_off("gen_string_literal") )
    return 0;
  key.address = literal->address;
  if ( (found = tfind(&key, &ppe_by_address, ppe_literal_address)) )
  {
    *type = &(*found)->type;
    return (*found)->symbol;
  }
  if ( !(made = calloc(1, sizeof(PpeLiteral))) )
    return 0;
  {
    /* (new_valued_label_symbol 00454e17's record (ccm_create_internal_symbol class 8, +0x0c the label, +0x12 the token
       position, labels used) with a name's room: the empty name, the 0x40 flag case 58 provides for (its +48
       cleared); the decompiler reads a symbol's declared type at +24 (an unnamed record has 24 bytes), so the
       literal's char array is there; the code generator reads a label's number alone) */
    static char empty[1];
    unsigned int out;
    symbol = *ccm_create_internal_symbol_ppe(&out, empty, 8, 0);
    *(int *)(symbol + 12) = ccm_new_internal_name_id_ppe();
    *(short *)(symbol + 18) = (short)token_position_ppe;
    labels_used_ppe = 1;
  }
  *(unsigned int *)(symbol + 8) |= 9u;
  if ( *(unsigned char *)(symbol + 8) & 0x40 )
    *(unsigned char *)(symbol + 48) = 0;
  made->address = literal->address, made->symbol = symbol, made->literal = literal;
  made->type.kind_qualifiers = (unsigned char)(char_kind_code_ppe | 0x50);
  made->type.derivation_count = 1, made->type.derivation_index = 0;
  allocate_derivation_table_ppe((unsigned int *)&made->type.derivation_table, 1);
  set_derivation_ppe((int)&made->type, 0, 3, (literal->length + 1) * char_type_width_ppe);
  memcpy((void *)(symbol + 24), &made->type, sizeof(InvType));
  if ( !tsearch(made, &ppe_by_address, ppe_literal_address) )
  {
    free(made);
    return 0;
  }
  if ( !tsearch(made, &ppe_by_symbol, ppe_literal_symbol) )
  {
    tdelete(made, &ppe_by_address, ppe_literal_address);
    free(made);
    return 0;
  }
  *type = &made->type;
  return symbol;
}

/* the C text of a literal's symbol (inv_parse_postfix_expression_string_symbol's): its characters as the lexer reads
   them back (decode_string_char 00492a00: a backslash's escapes; three octal digits at most), a printable character
   itself, '"' and '\' escaped, '?' after '?' escaped where a trigraph's third character follows, the bytes 7 .. 13 by
   decode_string_char's letters (case 1: \a \b \t \n \v \f \r, switch print_string_escapes: the escape's spelling the
   lexer's alone, the byte one), every other byte its three octal digits.  The length, 0 when the symbol is no such
   literal (or the text does not fit).  O(log literals + the literal) */
int inv_parse_postfix_expression_string_text(unsigned int symbol, char *out, int size)
{
  PpeLiteral key, **found;
  key.symbol = symbol;
  if ( !(found = tfind(&key, &ppe_by_symbol, ppe_literal_symbol)) )
    return 0;
  return inv_parse_postfix_expression_string_literal((*found)->literal, out, size);
}

/* A literal's C text (see decode_string_char 00492a00 above). O(length) time, O(1) space. */
int inv_parse_postfix_expression_string_literal(const InvGenString *s, char *out, int size)
{
  int k, n = 0;
  if ( !s || size < 3 )
    return 0;
  out[n++] = '"';
  int letters = !inv_rules_off("print_string_escapes");
  for ( k = 0; k < s->length; ++k )
  {
    unsigned char c = s->bytes[k];
    char encoded[5] = {(char)c};
    int width = 1;
    if ( c == '"' || c == '\\' || (c == '?' && k && s->bytes[k - 1] == '?'
                                    && (!letters || (k + 1 < s->length && s->bytes[k + 1] && strchr("=(/)'<!>-", s->bytes[k + 1])))) )
      encoded[0] = '\\', encoded[1] = (char)c, width = 2;
    else if ( c < 32 || c >= 127 )
    {
      if ( letters && c >= 7 && c <= 13 )
        encoded[0] = '\\', encoded[1] = "abtnvfr"[c - 7], width = 2;
      else
        width = snprintf(encoded, sizeof(encoded), "\\%03o", (unsigned int)c);
    }
    if ( width > size - n - 2 )  /* Reserve the closing quote and the NUL. */
      return 0;
    memcpy(out + n, encoded, (size_t)width);
    n += width;
  }
  out[n++] = '"', out[n] = 0;
  return n;
}

/* the image address of a literal's symbol (inv_parse_postfix_expression_string_symbol's), 0 none.  O(log literals) */
unsigned int inv_parse_postfix_expression_string_address(unsigned int symbol)
{
  PpeLiteral key, **found;
  key.symbol = symbol;
  return (found = tfind(&key, &ppe_by_symbol, ppe_literal_symbol)) ? (*found)->address : 0;
}
