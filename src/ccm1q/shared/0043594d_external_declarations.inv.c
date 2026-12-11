/* Inverse of external_declarations (0043594d), from its code (the C dialect): until the
   end (peek_token 63) or, in a linkage block, "}": a file-scope asm statement (98:
   parse_asm_statement, ";"); the specifiers (parse_type_specifiers; none ends a block's
   list; virtual/friend, auto at file scope, template messages; no type is int, kind 20);
   the current storage class the default; declarators (a pending identifier first, else
   ";" ends, else the token given back): the declared type (parse_declared_type, mode 5;
   no specifiers and no name at file scope a syntax error); a function (header_is_function)
   not a typedef: a definition (not "," or ";" next: an argument list, the first
   declarator, file scope; an earlier extern or static declaration of it found by type
   (find_symbol_of_type 4) makes it static) compiled (dofunc with compound_statement;
   inline ones are the dialect's), else an extern declaration of it (its parameters marked:
   mark_parameters); then by storage class: extern (an object followed by an initializer
   at file scope a definition; else declare_implicit_symbol, static 1, inline 0x4000, no
   initializer allowed), register at file scope a global register (global_register_number,
   allocate_rule_register with its name, a class-97 symbol holding the register),
   register or auto in a block a local (its register class free: class_register_free; the
   symbol: ccm_create_internal_symbol 96 hashed, the type, offset 0, flags 0x100 and
   0x800/0x1000, the block scope; add_local_decl unless homes are off; an initializer:
   the unreachable-statement warning switch (warning_enabled, ccm_pragma_warning) and
   parse_declaration_initializer; its size padded to the stack alignment), typedef (a new
   class-99 symbol, its type, a tag's name: typedef_tag_type, the specifiers' type then),
   else an object in data: an earlier declaration (ccm_find_internal_symbol 4: class 1 or
   100 its label kept, the types assignable: types_assignable), the symbol (class 8, flag
   0x20 cleared, static 1), its space (initializer_follows; backend_type_size_bytes,
   type_alignment; const 4, initialized 2, else 3 with its size; add_data_space under its
   name at file scope, else under a new label: ccm_new_internal_name_id, gensym), its
   initializer (parse_declaration_initializer) or a const one padded (add_data_pad); ","
   between, ";" after (else a message).  The value: any initializer with code.  The
   listing notes, the dialect's paths, global registers, inline definitions and the
   messages are refused.  So the trace and the value are a member when the code run on
   them gives them (inv_external_declarations_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_ed __asm__("DAT_004be690");
extern char listing_open_ed __asm__("DAT_004a26b0");
extern int home_frames_off_ed __asm__("DAT_004be754");
extern char identifier_text_ed __asm__("DAT_004be4e0");
extern char compound_statement_ed __asm__("FUN_00411770");

typedef struct { const InvDriverCall *calls; int count, k; } EdState;

static const InvDriverCall *ed_take(EdState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define ED_TAKE(c, kind) do { if ( !((c) = ed_take(s, (kind))) ) return 0; } while ( 0 )
#define ED_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define ED_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a name not declared before (and no listing note) */
static int ed_fresh(EdState *s)
{
  const InvDriverCall *c;
  ED_TAKE(c, INV_DRIVER_FIND_SYMBOL);
  ED_NEED(c->a == 4);
  return c->value || listing_open_ed ? -1 : 1;   /* (identifier redefined: the message; the listing note) */
}

/* a data object (LABEL_204) */
static int ed_data(EdState *s, unsigned int type_header, unsigned int storage, unsigned int effective, int scope_kind, int initializer_flags, int *has_initializers)
{
  const InvDriverCall *c;
  unsigned int declared, size = 0, alignment, space, bytes;
  int status, initialized;
  ED_TAKE(c, INV_DRIVER_FIND_SYMBOL);
  ED_NEED(c->a == 4);
  if ( (declared = c->value) )
  {
    unsigned int previous;
    if ( !inv_decay_operand_readable((const void *)declared, 32) )
      return -1;
    if ( ((const unsigned char *)declared)[20] != 1 && ((const unsigned char *)declared)[20] != 100 )
      return -1;   /* (identifier redefined: the message) */
    ED_TAKE(c, INV_DRIVER_COPY8);
    ED_NEED(c->b == declared + 24);
    previous = c->a;
    ED_TAKE(c, INV_DRIVER_TYPES_ASSIGNABLE);
    ED_NEED(c->a == type_header && c->b == previous && !c->c);
    if ( !c->value )
      return -1;   /* (type mismatch: the message) */
  }
  if ( !storage && effective == 89 && !declared )
    storage = 89;
  if ( !declared || ((const unsigned char *)declared)[20] != 1 )
  {
    ED_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
    ED_NEED(c->b == (unsigned int)&identifier_text_ed && c->c == 8 && c->d == 1);
    declared = c->value;
  }
  ED_TAKE(c, INV_DRIVER_COPY8);
  ED_NEED(c->a == declared + 24 && c->b == type_header);
  if ( listing_open_ed )
    return -1;   /* (the listing note) */
  ED_TAKE(c, INV_DRIVER_INITIALIZER_FOLLOWS);
  initialized = c->value != 0;
  if ( !initialized )
  {
    ED_TAKE(c, INV_DRIVER_TYPE_SIZE);
    ED_NEED(c->a == type_header);
    size = c->value;
  }
  ED_TAKE(c, INV_DRIVER_TYPE_ALIGNMENT);
  ED_NEED(c->a == type_header);
  alignment = c->value;
  ED_TAKE(c, INV_DRIVER_QUALIFIER);
  ED_NEED(c->a == type_header && c->b == 0x40 && c->c == 1);
  if ( !c->value )
    space = initialized ? 2 : 3, bytes = initialized ? 0 : size;
  else
    space = 4, bytes = 0;
  if ( scope_kind == 1 )
  {
    ED_TAKE(c, INV_DRIVER_ADD_DATA_SPACE);
    ED_NEED(c->a == space && c->b == (storage != 89) && c->c == alignment && c->d == bytes && c->e == (unsigned int)&identifier_text_ed);
  }
  else
  {
    unsigned int label, text;
    ED_TAKE(c, INV_DRIVER_NEW_NAME_ID);
    label = c->value;
    ED_TAKE(c, INV_DRIVER_GENSYM);
    ED_NEED(c->a == label);
    text = c->value;
    ED_TAKE(c, INV_DRIVER_ADD_DATA_SPACE);
    ED_NEED(c->a == space && !c->b && c->c == alignment && c->d == bytes && c->e == text);
  }
  if ( initialized )
  {
    ED_TAKE(c, INV_DRIVER_PARSE_DECLARATION_INITIALIZER);
    ED_NEED(c->a == declared && c->b == (unsigned int)scope_kind && c->c == (unsigned int)initializer_flags);
    *has_initializers |= c->value != 0;
  }
  else
  {
    ED_TAKE(c, INV_DRIVER_QUALIFIER);
    ED_NEED(c->a == type_header && c->b == 0x40 && c->c == 1);
    if ( c->value && space != 3 )
    {
      ED_TAKE(c, INV_DRIVER_ADD_DATA_PAD);
      ED_NEED(c->a == space && c->b == size);
    }
  }
  if ( !inv_decay_operand_readable((const void *)declared, 24) || ((const unsigned char *)declared)[20] != 8 || (((const unsigned int *)declared)[2] & 0x20)
       || (storage == 89 && !(((const unsigned int *)declared)[2] & 1)) )
    return 0;
  (void)status;
  return 1;
}

/* a local (LABEL_137) */
static int ed_local(EdState *s, unsigned int type_header, unsigned int storage, int scope_kind, int initializer_flags, int *has_initializers)
{
  const InvDriverCall *c;
  unsigned int declared;
  int status;
  ED_RUN(ed_fresh(s));
  ED_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  ED_NEED(c->b == (unsigned int)&identifier_text_ed && c->c == 96 && c->d == 1);
  declared = c->value;
  ED_TAKE(c, INV_DRIVER_COPY8);
  ED_NEED(c->a == declared + 24 && c->b == type_header);
  if ( !inv_decay_operand_readable((const void *)declared, 48) || ((const unsigned int *)declared)[1]
       || !(((const unsigned int *)declared)[2] & 0x100) || (storage && !(((const unsigned int *)declared)[2] & (storage == 84 ? 0x800u : 0x1000u))) )
    return 0;
  if ( !home_frames_off_ed )
  {
    ED_TAKE(c, INV_DRIVER_ADD_LOCAL_DECL);
    ED_NEED(c->a == declared);
  }
  ED_TAKE(c, INV_DRIVER_INITIALIZER_FOLLOWS);
  if ( c->value && scope_kind != 1 )
  {
    *has_initializers = 1;
    ED_TAKE(c, INV_DRIVER_WARNING_ENABLED);
    if ( c->value && scope_kind == 2 )
    {
      ED_TAKE(c, INV_DRIVER_PRAGMA_WARNING);
      scope_kind = 4;
    }
    ED_TAKE(c, INV_DRIVER_PARSE_DECLARATION_INITIALIZER);
    ED_NEED(c->a == declared && c->b == (unsigned int)scope_kind && c->c == (unsigned int)initializer_flags);
  }
  ED_TAKE(c, INV_DRIVER_TYPE_SIZE);
  ED_NEED(c->a == declared + 24);
  return 1;
}

static int ed_declarations(EdState *s, int scope_kind, int inside_linkage_block, int initializer_flags, int *value)
{
  const InvDriverCall *c;
  int has_initializers = 0, status;
  if ( dialect_ed )
    return -1;   /* (the dialect: linkage blocks, classes, scopes) */
  for ( ;; )
  {
    unsigned int specifier_at, out, kind, storage_seen, inline_seen, pending, token;
    int no_specifiers, declarators = 0;
    ED_TAKE(c, INV_DRIVER_PEEK_TOKEN);
    token = c->value;
    if ( token == 63 || (inside_linkage_block && token == 40) )
      break;
    if ( scope_kind == 1 && token == 98 )
    {
      ED_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      ED_TAKE(c, INV_DRIVER_PARSE_ASM);
      ED_NEED(!c->a && c->b == (unsigned int)home_frames_off_ed);
      ED_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
      ED_NEED(c->a == 32);
      continue;
    }
    ED_TAKE(c, INV_DRIVER_PARSE_TYPE_SPECIFIERS);
    ED_NEED(!c->d);
    specifier_at = c->a, out = c->out, kind = (out >> 16) & 0xff, storage_seen = out & 0xff, inline_seen = (out >> 8) & 0xff, pending = c->e;
    no_specifiers = !kind && !storage_seen;
    if ( no_specifiers && scope_kind != 1 )
      break;
    if ( storage_seen == 126 || storage_seen == 115 || (scope_kind == 1 && storage_seen == 66) || (scope_kind != 1 && storage_seen == 122) )
      return -1;   /* (the messages) */
    if ( !pending )
    {
      ED_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value == 32 )
        continue;   /* (no declarator) */
      ED_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    }
    for ( ;; )   /* (each declarator) */
    {
      unsigned int type_header, storage = storage_seen, effective;
      int has_arguments, named, is_function;
      ED_TAKE(c, INV_DRIVER_PARSE_DECLARED_TYPE);
      ED_NEED(c->a == specifier_at && c->c == 5);
      type_header = c->b, has_arguments = c->value != 0, named = (c->e & 0xff) != 0;
      if ( no_specifiers && !named && scope_kind == 1 )
        return -1;   /* (skipping garbage: a syntax error, a trap stub) */
      ED_TAKE(c, INV_DRIVER_IS_FUNCTION);
      ED_NEED(c->a == type_header);
      if ( (is_function = c->value != 0) )
      {
        if ( storage != 92 )
        {
          if ( storage == 84 && scope_kind == 1 )
            return -1;   /* (register storage class invalid: the message) */
          ED_TAKE(c, INV_DRIVER_PEEK_TOKEN);
          if ( c->value != 44 && c->value != 32 )   /* (a definition) */
          {
            unsigned int declared = 0, declared_flags = 0;
            if ( !has_arguments || declarators || scope_kind != 1 )
              return -1;   /* (the messages) */
            if ( !storage || storage == 77 )
            {
              ED_TAKE(c, INV_DRIVER_FIND_SYMBOL_OF_TYPE);
              ED_NEED(c->a == 4 && c->b == type_header);
              if ( (declared = c->value) )
              {
                declared_flags = c->e;   /* (its flags at the call: the function's compilation changes them) */
                if ( declared_flags & 1 )
                  storage = 89;
              }
            }
            if ( (inline_seen && storage == 77) || inline_seen || (declared && (declared_flags & 0x4000)) )
              return -1;   /* (inline definitions: kept for later, a trap stub) */
            ED_TAKE(c, INV_DRIVER_DOFUNC);
            ED_NEED(c->a == type_header && c->b == storage && c->c == (unsigned int)&compound_statement_ed);
            goto next_declaration;
          }
          storage = 77;
        }
        ED_TAKE(c, INV_DRIVER_MARK_PARAMETERS);
        ED_NEED(c->a == type_header);
      }
      ++declarators;
      effective = storage || scope_kind == 1 ? storage : 66;
      switch ( effective )
      {
      case 66:
        ED_RUN(ed_local(s, type_header, storage, scope_kind, initializer_flags, &has_initializers));
        break;
      case 77:
        {
          int definition = 0;
          if ( scope_kind == 1 && storage_seen == 77 )
          {
            ED_TAKE(c, INV_DRIVER_IS_FUNCTION);
            ED_NEED(c->a == type_header);
            if ( !c->value )
            {
              ED_TAKE(c, INV_DRIVER_INITIALIZER_FOLLOWS);
              definition = c->value != 0;
            }
          }
          if ( definition )
          {
            ED_RUN(ed_data(s, type_header, 0, effective, scope_kind, initializer_flags, &has_initializers));
            break;
          }
          if ( storage_seen == 89 )
          {
            ED_TAKE(c, INV_DRIVER_FIND_SYMBOL_OF_TYPE);
            ED_NEED(c->a == 4 && c->b == type_header);
          }
          ED_TAKE(c, INV_DRIVER_DECLARE_IMPLICIT);
          ED_NEED(c->a == type_header && c->b == 1 && !c->c);
          if ( !inv_decay_operand_readable((const void *)c->value, 12) || (storage_seen == 89 && !(((const unsigned int *)c->value)[2] & 1))
               || (inline_seen && !(((const unsigned int *)c->value)[2] & 0x4000)) )
            return 0;
          if ( listing_open_ed )
            return -1;   /* (the listing note) */
          ED_TAKE(c, INV_DRIVER_INITIALIZER_FOLLOWS);
          if ( c->value )
            return -1;   /* (initializer invalid for extern: the message) */
        }
        break;
      case 84:
        if ( scope_kind == 1 )   /* (a global register: global_register_number, allocate_rule_register with the name, a class-97 symbol holding the register) */
        {
          unsigned int declared, type_class;
          int reg;
          ED_TAKE(c, INV_DRIVER_GLOBAL_REGISTER);
          ED_NEED(c->a == (unsigned int)&identifier_text_ed);
          if ( (reg = (short)c->value) < 0 )
            return -1;   /* (global register not defined on the command line: the message) */
          ED_TAKE(c, INV_DRIVER_TYPE_CLASS);
          ED_NEED(c->a == type_header);
          type_class = c->value;
          ED_TAKE(c, INV_DRIVER_ALLOCATE_RULE_REGISTER);
          ED_NEED(c->a == (unsigned int)(signed char)type_class && (int)c->b == reg && c->c == (unsigned int)&identifier_text_ed);
          if ( (int)c->value < 0 )
            return -1;   /* (global register of invalid type: the message) */
          ED_RUN(ed_fresh(s));
          ED_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
          ED_NEED(c->b == (unsigned int)&identifier_text_ed && c->c == 97 && c->d == 1);
          declared = c->value;
          ED_TAKE(c, INV_DRIVER_COPY8);
          ED_NEED(c->a == declared + 24 && c->b == type_header);
          if ( !inv_decay_operand_readable((const void *)declared, 8) || (int)((const unsigned int *)declared)[1] != reg )
            return 0;
          break;
        }
        ED_TAKE(c, INV_DRIVER_CLASS_REGISTER_FREE);
        ED_NEED(c->a == type_header);
        if ( (int)c->value == -1 )
          storage = 0;
        ED_RUN(ed_local(s, type_header, storage, scope_kind, initializer_flags, &has_initializers));
        break;
      case 92:
        {
          unsigned int declared;
          ED_RUN(ed_fresh(s));
          ED_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
          ED_NEED(c->b == (unsigned int)&identifier_text_ed && c->c == 99 && c->d == 1);
          declared = c->value;
          ED_TAKE(c, INV_DRIVER_COPY8);
          ED_NEED(c->a == declared + 24 && c->b == type_header);
          ED_TAKE(c, INV_DRIVER_TYPEDEF_TAG);
          ED_NEED(c->a == declared && c->b == type_header);
          if ( c->value )
          {
            ED_TAKE(c, INV_DRIVER_COPY8);
            ED_NEED(c->a == specifier_at && c->b == type_header);
          }
        }
        break;
      default:
        ED_RUN(ed_data(s, type_header, storage, effective, scope_kind, initializer_flags, &has_initializers));
        break;
      }
      ED_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value == 44 )
      {
        ED_TAKE(c, INV_DRIVER_NEXT_TOKEN);   /* (the next declarator: LABEL_47) */
        if ( c->value == 32 )
          break;
        ED_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        continue;
      }
      if ( c->value != 32 )
        return -1;   /* (invalid type declaration: the message) */
      break;
    }
    next_declaration:;
  }
  *value = has_initializers;
  return 1;
}

int inv_external_declarations_member(int scope_kind, int inside_linkage_block, int initializer_flags, int value, const InvDriverCall *calls, int count)
{
  EdState s;
  int status, got;
  s.calls = calls, s.count = count, s.k = 0;
  status = ed_declarations(&s, scope_kind, inside_linkage_block, initializer_flags, &got);
  return status != 1 ? status : s.k == count && got == value;
}
