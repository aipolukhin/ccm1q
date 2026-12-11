/* Inverse of toobj (0047bd6f), from its code and its own recursion (a direct call: its
   records and text inline), parsed once in the code's order over the text it wrote and the
   trace: a record line for a symbol (+0x14 its class).  A global (class 1, or 8 / 16 without
   +0x10, flag 1 and the second pass) "\t.G\t" (16 recorded as 8); a type (114, 116, 118, 120)
   its reference first (put_type_record_reference) then "\t.T\t", a 114 one pushing the object
   mode 1 for +0x0a bit 0x10, else 0 and one scope deeper; any other "\t.S\t" (none on the
   second pass without opt_32; without opt_32 one with flag 1 and no +0x10 recorded as 8), 115
   and 17 popping the object mode (115 one scope out when in one), 16 pushing it (1 for +0x0a
   bit 0x10).  Then its value: the label for 1 and 8..95 (ccm_symbol_text: its own name, or its
   number's statement or internal name; "+1" for +0x0a bit 4), for 114 the signed +4 masked
   (opt_40: 1, else 0x1ffff), else the signed +4 (less the saved register bytes for a negative
   one of a 96 recorded as 106: object mode, no scope, no opt_6f); ',' the class (96 as 106
   under the object mode outside a scope) with symbol_debug_flags' bits above 16; ',' +0x12.
   The type words (flag 0x40): its type (+0x18) on the stack (+0 bit 0x10 with kind 2 the kind
   0xd, bit 0x10 cleared), per derivation (ccm_derivation_kind) a word: an array's mode word
   over its element's size, a function's argument count for a global one (0x10000 for a
   variadic one with none) or, under opt_32 for one not marked, a reference to its descriptor
   (encode_argument_types into the name buffer while it fits), member pointers (the C++
   dialect) refused; add_type_derivation_word (0: the words cleared) and the base step; then
   the base kind's word (an enum's mode word, a struct's reference under opt_32,
   encode_class_name), add_type_base_word and add_encoded_name_words for a name encoded.  A
   function (16) adds its frame and register words (add_register_words: the register mask
   flagged 0x20000000; in the object mode its saved register bytes, register_mask_cost); an
   option (81) pads to encoded_word_count and adds its word (a register offset in the object
   mode relocated by the saved bytes).  ',' the header's flags, per word ',' and the word: a
   number, "N<<28" for a bare kind, or a reference (put_type_record_reference of the
   descriptor) with '|' and its kind; a block (17) with +0x0c ',' its statement labels; ','
   '"', its name (flag 0x40 and one: the label for 1..16 and 100, "stdin" for 112 under
   opt_23, else the name with '"' and '\' escaped; else under opt_33 for a non-type its
   label), "\"\n"; a function (16) without flag 1 again for the second pass.  The encoders'
   headers and words after them come from the wrapper's journal (InvEncodedWords).  So the
   text, the trace, the journal and the states before give the symbol's fields, the value and
   the states after (inv_toobj_member: 1, 0, or -1 for the internal errors and the C++
   dialect's paths). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_32_toobj __asm__("DAT_004be672");
extern char opt_40_toobj __asm__("DAT_004be680");
extern char opt_6f_toobj __asm__("DAT_004be6af");
extern char opt_23_toobj __asm__("DAT_004be663");
extern char opt_33_toobj __asm__("DAT_004be673");
extern char opt_50_toobj __asm__("DAT_004be690");
extern unsigned int register_mask_flagged_toobj __asm__("DAT_004bcc20");
extern unsigned char encoded_name_buffer_toobj[] __asm__("DAT_004b9968");
extern char global_record_directive_toobj[] __asm__("DAT_004ae520");
extern char type_record_directive_toobj[] __asm__("DAT_004ae518");
extern char symbol_record_directive_toobj[] __asm__("DAT_004ae528");
extern char plus_one_text_toobj[] __asm__("DAT_004ae530");
extern char shift_28_text_toobj[] __asm__("s_%d<<28_004ae64c");
extern char record_comma_text_toobj[] __asm__("DAT_004ae654");
extern char stdin_text_toobj[] __asm__("s_stdin_004ae658");
extern char quote_newline_text_toobj[] __asm__("DAT_004ae660");

typedef struct
{
  const char *text;
  int at;
  const InvDriverCall *calls;
  int count, k;
  const InvEncodedWords *journal;
  int journal_count, j;
  InvToobjState state;
} ToobjParse;

/* the record line's words: the header's flags and count, the words and the descriptors */
typedef struct
{
  unsigned short flags;
  int count, word_index;
  unsigned int words[64], descriptors[64];
  unsigned int header, word_array;   /* (their stack addresses, from the first encoder's record) */
} ToobjWords;

static const InvDriverCall *take(ToobjParse *s, int kind, unsigned int a, int any)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  return &s->calls[s->k++];
}

static int text_is(ToobjParse *s, const char *expected)
{
  unsigned int n = strlen(expected);
  if ( strncmp(s->text + s->at, expected, n) )
    return 0;
  s->at += (int)n;
  return 1;
}

static int char_is(ToobjParse *s, int c)
{
  if ( s->text[s->at] != c )
    return 0;
  ++s->at;
  return 1;
}

/* the next piece up to one of the stops, copied out for an inverse that reads to the end */
static int piece(ToobjParse *s, const char *stops, char *out, int size)
{
  int n = (int)strcspn(s->text + s->at, stops);
  if ( n >= size )
    return -1;
  memcpy(out, s->text + s->at, (unsigned int)n), out[n] = 0;
  s->at += n;
  return n;
}

static int number_is(ToobjParse *s, unsigned int expected, int is_signed)
{
  unsigned int got;
  int n = is_signed ? inv_put_signed_number(s->text + s->at, &got) : inv_put_number(s->text + s->at, &got);
  if ( n <= 0 || got != expected )
    return 0;
  s->at += n;
  return 1;
}

/* a statement label (flag 4) or an internal one of a number */
static int number_label_is(ToobjParse *s, unsigned int expected, int statement)
{
  char text[256];
  unsigned int got;
  int n = piece(s, ",-\"\n", text, sizeof(text));
  if ( n <= 0 )
    return 0;
  return (statement ? inv_put_stmt_label(text, &got) : inv_put_internal_label(text, &got)) == n && got == expected;
}

/* a type reference (put_type_record_reference of a record), its text up to the stops */
static int reference_is(ToobjParse *s, unsigned int record, const char *stops, int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_TYPE_REF, record, 0);
  char text[256];
  int kept, assigned;
  if ( !c || piece(s, stops, text, sizeof(text)) <= 0 || inv_put_type_record_reference(text, (const unsigned int *)record, (int)c->value, &kept, &assigned) != 1 )
    return 0;
  *value = (int)c->value;
  return 1;
}

static int mode_pushed(ToobjParse *s, int mode)
{
  const InvDriverCall *c = take(s, INV_DRIVER_PUSH_MODE, (unsigned int)mode, 0);
  if ( !c )
    return 0;
  s->state.object_mode = (signed char)c->out;
  return 1;
}

static int mode_popped(ToobjParse *s)
{
  const InvDriverCall *c = take(s, INV_DRIVER_POP_MODE, 0, 1);
  if ( !c )
    return 0;
  s->state.object_mode = (signed char)c->out;
  return 1;
}

/* an encoder's record: its header and words after it from the journal */
static const InvDriverCall *encoded(ToobjParse *s, ToobjWords *w, int kind, unsigned int c3, unsigned int d4)
{
  const InvDriverCall *c = take(s, kind, w->header, !w->header);
  if ( !c || (w->word_array && c->b != w->word_array) || c->c != c3 || c->d != d4 )
    return 0;
  w->header = c->a, w->word_array = c->b;
  for ( ; s->j < s->journal_count && s->journal[s->j].record < s->k; ++s->j )
    ;
  if ( s->j >= s->journal_count || s->journal[s->j].record != s->k )
    return 0;
  w->flags = s->journal[s->j].flags, w->count = s->journal[s->j].count;
  memcpy(w->words, s->journal[s->j].words, sizeof(w->words));
  return c;
}

static unsigned int halfword(const unsigned char *p)
{
  return (unsigned int)(p[0] | p[1] << 8);
}

static unsigned int word_at(const unsigned char *p)
{
  unsigned int w;
  memcpy(&w, p, sizeof(w));
  return w;
}

/* the type words (flag 0x40): 1 done, 2 the words cleared (LABEL_125), 0, -1 */
static int type_words(ToobjParse *s, const unsigned char *symbol, int symbol_class, int is_global, ToobjWords *w)
{
  const InvDriverCall *c, *type;
  unsigned int kinds, type_header, derivation_word, descriptor;
  int derivation_kind;
  if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != (unsigned int)(symbol + 24) )
    return 0;
  type_header = type->a, kinds = type->c & 0xff;
  if ( (kinds & 0x10) && (kinds & 0xf) == 2 )
    kinds ^= 0xf;
  kinds &= ~0x10u;
  for ( ;; )
  {
    if ( !(c = take(s, INV_DRIVER_DERIVATION_KIND0, type_header, 0)) )
      return 0;
    if ( !(derivation_kind = (int)c->value) )
      break;
    derivation_word = 0;
    if ( derivation_kind == 3 )
    {
      unsigned int destination, mode;
      if ( !(c = take(s, INV_DRIVER_BASE_STEP, type_header, 0)) )
        return 0;
      destination = c->b;
      if ( !(c = take(s, INV_DRIVER_MODE_WORD, type_header, 0)) )
        return 0;
      mode = c->value;
      if ( !(c = take(s, INV_DRIVER_TYPE_SIZE, destination, 0)) )
        return 0;
      if ( !c->value )
        return -1;
      derivation_word = (unsigned int)((int)mode / (int)c->value);
    }
    else if ( derivation_kind == 2 )
    {
      if ( !(c = take(s, INV_DRIVER_DESCRIPTOR, type_header, 0)) )
        return 0;
      if ( !(descriptor = c->value) )
        return -1;   /* (toobj - no barg: ccm_template_error) */
      w->descriptors[w->word_index] = descriptor;
      if ( s->state.name_length != -1 )
      {
        if ( !(c = take(s, INV_DRIVER_ENCODE_ARGUMENTS, descriptor, 0)) || c->b != (unsigned int)encoded_name_buffer_toobj || (int)c->c != s->state.name_length
             || c->d != 256 || (int)c->e != symbol_class )
          return 0;
        s->state.name_length = (int)c->value;
        if ( s->state.name_length == -1 && symbol_class != 1 && opt_50_toobj )
          return -1;   /* (the C++ dialect's warnings) */
      }
      if ( is_global )
      {
        if ( !(c = take(s, INV_DRIVER_ARGUMENT_COUNT, descriptor, 0)) )
          return 0;
        derivation_word = c->value;
        if ( (word_at((const unsigned char *)descriptor + 4) & 2) && !derivation_word )
          derivation_word = 0x10000;
      }
      else if ( opt_32_toobj && (!(word_at((const unsigned char *)descriptor + 4) & 0x80000000) || !(((const unsigned char *)descriptor)[8] & 8)) )
        derivation_word = (unsigned int)w->word_index++ | 0x80000000;
    }
    else if ( derivation_kind & 0x18 )
      return -1;   /* (member pointers: the C++ dialect) */
    if ( !(c = encoded(s, w, INV_DRIVER_ADD_DERIVATION, (unsigned int)derivation_kind, derivation_word)) )
      return 0;
    if ( !c->value )
      return 2;
    if ( !(c = take(s, INV_DRIVER_BASE_STEP, type_header, 0)) || c->b != type_header )
      return 0;
  }
  derivation_word = 0;
  if ( (kinds & 0xf) >= 9 && (kinds & 0xf) <= 0xc )
  {
    if ( (kinds & 0xf) == 0xb )
    {
      if ( !(c = take(s, INV_DRIVER_MODE_WORD, type_header, 0)) )
        return 0;
      derivation_word = c->value;
    }
    else
    {
      if ( !(c = take(s, INV_DRIVER_STRUCT_DESCRIPTOR, type_header, 0)) )
        return 0;
      w->descriptors[w->word_index] = descriptor = c->value;
      if ( s->state.name_length != -1 )
      {
        if ( !(c = take(s, INV_DRIVER_ENCODE_CLASS, descriptor, 0)) || c->b != (unsigned int)encoded_name_buffer_toobj || (int)c->c != s->state.name_length
             || c->d != 256 )
          return 0;
        s->state.name_length = (int)c->value;
        if ( s->state.name_length == -1 && symbol_class != 1 && opt_50_toobj )
          return -1;   /* (the C++ dialect's warning) */
      }
      if ( opt_32_toobj && descriptor )
        derivation_word = (unsigned int)w->word_index++ | 0x80000000;
    }
  }
  if ( !(c = encoded(s, w, INV_DRIVER_ADD_BASE, (unsigned int)(short)kinds, derivation_word)) )
    return 0;
  if ( !c->value )
    return 2;
  if ( s->state.name_length > 0 )
  {
    if ( !(c = encoded(s, w, INV_DRIVER_ADD_NAME, (unsigned int)encoded_name_buffer_toobj, (unsigned int)s->state.name_length)) )
      return 0;
    if ( !c->value )
      return 2;
  }
  return 1;
}

static int record_line(ToobjParse *s, const unsigned char *symbol, int second_pass, int *value);

/* the words after the type: a function's registers, an option's word */
static int extra_words(ToobjParse *s, const unsigned char *symbol, int symbol_class, ToobjWords *w)
{
  const InvDriverCall *c, *type;
  if ( symbol_class == 16 )
  {
    const unsigned char *table;
    unsigned int registers, frame;
    int index;
    if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != (unsigned int)(symbol + 24) )
      return 0;
    table = (const unsigned char *)type->d, index = (short)(type->c >> 16);
    if ( !(c = take(s, INV_DRIVER_ENTRY_COUNT, type->a, 0)) )
      return 0;
    registers = word_at(table + 8 * (index + 1 + (int)c->value) + 4);
    if ( !s->state.object_mode || opt_6f_toobj )
    {
      if ( !opt_6f_toobj && (registers & register_mask_flagged_toobj) )
        registers |= 0x20000000;
      if ( !(c = take(s, INV_DRIVER_ENTRY_COUNT, type->a, 0)) )
        return 0;
      frame = word_at(table + 8 * (index + (int)c->value) + 4);
      return encoded(s, w, INV_DRIVER_ADD_REGISTERS, frame, registers) != 0;
    }
    if ( !(c = take(s, INV_DRIVER_MASK_COST, registers, 0)) || c->b != (word_at(symbol + 8) & 0x20000000) >> 29 )
      return 0;
    s->state.saved_bytes = (int)c->value;
    return encoded(s, w, INV_DRIVER_ADD_REGISTERS, 0, registers & register_mask_flagged_toobj ? registers | 0x20000000 : registers) != 0;
  }
  if ( symbol_class == 81 )
  {
    unsigned int option;
    if ( !(c = take(s, INV_DRIVER_ENCODED_COUNT, w->header, !w->header)) || (w->word_array && c->b != w->word_array) )
      return 0;
    if ( (int)c->value + 1 > 64 )
      return -1;   /* (toobj - no opts: ccm_template_error) */
    if ( (option = word_at(symbol + 4)) )
    {
      if ( !(c = take(s, INV_DRIVER_ENCODED_COUNT, w->header, !w->header)) || (int)c->value < w->count || (int)c->value >= 64 )
        return 0;
      for ( ; w->count < (int)c->value; ++w->count )
        w->words[w->count] = 0;
      if ( s->state.object_mode && !s->state.scope_base && ((option >> 28) & 7) == 2 )
      {
        int offset = (int)(option & 0xfffffff | (option & 0x8000000 ? 0xf0000000 : 0));
        if ( !opt_6f_toobj && offset < 0 )
          offset -= s->state.saved_bytes;
        option = (unsigned int)offset & 0xfffffff | 0x30000000;
      }
      w->words[w->count++] = option;
    }
  }
  return 1;
}

static int record_line(ToobjParse *s, const unsigned char *symbol, int second_pass, int *value)
{
  int symbol_class = (signed char)symbol[20], is_global = 0, is_type = 0, record_class, got, reference, k;
  ToobjWords w;
  memset(&w, 0, sizeof(w));
  switch ( symbol_class )
  {
  case 1:
  case 8:
  case 16:
    if ( symbol_class != 1 && (halfword(symbol + 16) || (symbol[8] & 1) || (symbol_class == 16 && second_pass)) )
      goto other;
    is_global = 1;
    if ( !text_is(s, global_record_directive_toobj) )
      return 0;
    if ( symbol_class == 16 )
      symbol_class = 8;
    break;
  case 114:
  case 116:
  case 118:
  case 120:
    if ( !reference_is(s, (unsigned int)symbol, "\t", &reference) )
      return 0;
    is_type = 1;
    if ( !text_is(s, type_record_directive_toobj) )
      return 0;
    if ( symbol_class != 114 )
      break;
    if ( symbol[10] & 0x10 )
    {
      if ( !mode_pushed(s, 1) )
        return 0;
      break;
    }
    if ( !mode_pushed(s, 0) )
      return 0;
    ++s->state.scope_base;
    break;
  default:
  other:
    if ( !opt_32_toobj && second_pass )
      return *value = 0, 1;
    if ( !opt_32_toobj && symbol_class != 112 && !halfword(symbol + 16) && (symbol[8] & 1) )
      symbol_class = 8;
    if ( !text_is(s, symbol_record_directive_toobj) )
      return 0;
    if ( symbol_class == 115 )
    {
      if ( !mode_popped(s) )
        return 0;
      if ( s->state.scope_base )
        --s->state.scope_base;
    }
    else if ( symbol_class == 16 )
    {
      if ( !mode_pushed(s, symbol[10] & 0x10 ? 1 : 0) )
        return 0;
    }
    else if ( symbol_class == 17 && !mode_popped(s) )
      return 0;
    break;
  }
  record_class = symbol_class;
  if ( symbol_class == 96 && s->state.object_mode && !s->state.scope_base )
    record_class = 106;
  if ( (symbol_class >= 8 && symbol_class <= 95) || symbol_class == 1 )
  {
    char text[256], name[256];
    InvSymbolText ways;
    unsigned int number = word_at(symbol + 12);
    int n = piece(s, ",+", text, sizeof(text));
    if ( n <= 0 || inv_put_label(text, name) != n - 1 || !inv_ccm_symbol_text(name, &ways) || !(symbol[8] & 2) )
      return 0;
    if ( !number ? !(ways.own && !strcmp(name, (const char *)symbol + 48))
                 : symbol[8] & 4 ? !(ways.stmt_numbered && ways.stmt_number == number) : !(ways.numbered && ways.number == number) )
      return 0;
    if ( (symbol[10] & 4) && !text_is(s, plus_one_text_toobj) )
      return 0;
  }
  else if ( symbol_class == 114 )
  {
    if ( !number_is(s, word_at(symbol + 4) & (opt_40_toobj ? 1 : 0x1ffff), 1) )
      return 0;
  }
  else
  {
    int symbol_value = (int)word_at(symbol + 4);
    if ( s->state.object_mode && !opt_6f_toobj && record_class == 106 && symbol_value < 0 )
      symbol_value -= s->state.saved_bytes;
    if ( !number_is(s, (unsigned int)symbol_value, 1) )
      return 0;
  }
  {
    unsigned int flags_word;
    int n;
    if ( !char_is(s, ',') || (n = inv_put_number(s->text + s->at, &flags_word)) <= 0 || (flags_word & 0xffff) != (unsigned int)record_class
         || !inv_symbol_debug_flags_holds(symbol, symbol_class, is_global, (int)(flags_word >> 16)) )
      return 0;
    s->at += n;
  }
  if ( !char_is(s, ',') || !number_is(s, halfword(symbol + 18), 0) )
    return 0;
  s->state.name_length = 0;
  if ( symbol[8] & 0x40 )
  {
    if ( (got = type_words(s, symbol, symbol_class, is_global, &w)) <= 0 )
      return got;
    if ( got == 2 )   /* (LABEL_125: cleared) */
      w.flags = 0, w.count = 0;
  }
  if ( (got = extra_words(s, symbol, symbol_class, &w)) != 1 )
    return got;
  if ( !char_is(s, ',') || !number_is(s, w.flags, 0) )
    return 0;
  for ( k = 0; k < w.count; ++k )
  {
    unsigned int word = w.words[k];
    if ( !char_is(s, ',') )
      return 0;
    if ( !(word & 0x80000000) )
    {
      if ( word && !(word & 0x8fffffff) )
      {
        if ( !char_is(s, '0' + (int)((word >> 28) & 7)) || !text_is(s, shift_28_text_toobj + 2) )
          return 0;
      }
      else if ( !number_is(s, word, 0) )
        return 0;
    }
    else
    {
      unsigned int index = word & 0xfffffff;
      if ( (int)index >= w.word_index || !reference_is(s, w.descriptors[index], ",|", &reference) )
        return 0;
      if ( reference && (!char_is(s, '|') || !number_is(s, ((word >> 28) & 7) << 28 | 0x80000000, 0)) )
        return 0;
    }
  }
  if ( symbol_class == 17 && word_at(symbol + 12) )
  {
    if ( !char_is(s, ',') || !number_label_is(s, word_at(symbol + 12) + 1, 1) || !char_is(s, '-')
         || !number_label_is(s, word_at(symbol + 12), symbol[8] & 4) )
      return 0;
  }
  if ( !text_is(s, record_comma_text_toobj) || !char_is(s, '"') )
    return 0;
  if ( (symbol[8] & 0x40) && (symbol[48] || (opt_50_toobj && symbol_class == 98)) )
  {
    if ( (symbol_class >= 1 && symbol_class <= 15) || symbol_class == 16 || symbol_class == 100 )
    {
      if ( !char_is(s, '_') || !text_is(s, (const char *)symbol + 48) )
        return 0;
    }
    else if ( opt_23_toobj && symbol_class == 112 )
    {
      if ( !text_is(s, stdin_text_toobj) )
        return 0;
    }
    else if ( opt_50_toobj && symbol_class == 98 )
      return -1;   /* (the C++ dialect's signature text) */
    else
    {
      const unsigned char *name;
      for ( name = symbol + 48; *name; ++name )
        if ( ((*name == '"' || *name == '\\') && !char_is(s, '\\')) || !char_is(s, *name) )
          return 0;
    }
  }
  else if ( opt_33_toobj && !is_type && word_at(symbol + 12) && !number_label_is(s, word_at(symbol + 12), symbol[8] & 4) )
    return 0;
  if ( !text_is(s, quote_newline_text_toobj) )
    return 0;
  if ( (signed char)symbol[20] != 16 )
    return *value = (signed char)symbol[20], 1;
  if ( !(symbol[8] & 1) && !second_pass )
    return record_line(s, symbol, 1, value);
  return *value = (int)(unsigned int)symbol, 1;
}

int inv_toobj_member(const unsigned char *symbol, int second_pass, const char *text, int value, const InvDriverCall *calls, int count,
                     const InvEncodedWords *journal, int journal_count, const InvToobjState *before, const InvToobjState *after)
{
  ToobjParse s;
  int got = 0, result;
  s.text = text, s.at = 0, s.calls = calls, s.count = count, s.k = 0, s.journal = journal, s.journal_count = journal_count, s.j = 0, s.state = *before;
  if ( (result = record_line(&s, symbol, second_pass, &got)) != 1 )
    return result;
  return s.k == count && !s.text[s.at] && got == value && s.state.object_mode == after->object_mode && s.state.scope_base == after->scope_base
         && s.state.saved_bytes == after->saved_bytes && s.state.name_length == after->name_length;
}
