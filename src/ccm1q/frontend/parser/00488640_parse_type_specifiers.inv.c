/* Inverse of parse_type_specifiers (00488640), from its code (the C dialect): the outputs
   cleared (the linkage 1); keywords read (next_token) into their slots: a storage class
   (66, 84, 89, 115, 126; extern 77; typedef 92 its own rule; inline 116), a base (69 char,
   74, 78, 82 int, 95 void), const 70, volatile 96, a size (83 long, 86 short), a sign (87,
   94 unsigned), each twice a message; a name (57) after no base a typedef
   (copy_token_name, find_typedef_symbol: its type copied, a typedef 99's words, else the
   tag's: make_tagged_type), else pending as the declarator's identifier; struct (90),
   union (93), enum (76): an optional tag (copy_token_name) not followed by "{" a
   reference (find_declared_symbol of the next token and the storage class: the same tag
   class, else a new tag declared ahead: a nominal unflagged record by
   ccm_create_internal_symbol, else new_scoped_symbol; its size 0 and a mark record after)
   made the type (make_tagged_type); a definition its tag (the earlier one undefined:
   ccm_find_internal_symbol 5) or anonymous ("{": expect_token 39), the record (flag 0x80,
   opt_76's member pointer flags), the type, an earlier declaration given it
   (copy_words8, flags 8, next_member_record), the size cleared under a new scope
   (push_new_scope) for the enum's body or the members (parse_enum_body,
   parse_member_declarations 5 for a struct, 6 for a union), the scope advanced
   (advance_scope_stack), the end mark, the size aligned (type_alignment; opt_36 even) and
   stored, the outer sizes restored, "}" (expect_token 40); the type defined (the value
   1); another token given back (unget_token); then the header from the keywords: signed
   char, short, int, long by size and sign (0x10 without a sign keyword, 0x20 unsigned),
   float 6, double 7, long double 8, void 1, the qualifiers 0x80 volatile 0x40 const (a
   typedef's added: add_type_qualifier), a plain char the char kind code.  The C++
   keywords, the listing note and the messages are refused.  So the trace, the outputs and
   the header after are a member when the code run on them gives them
   (inv_parse_type_specifiers_member: 1, or 0; -1 those). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pts __asm__("DAT_004be690");
extern int cxx_declaration_seen_pts __asm__("DAT_004bc3f4");
extern char listing_open_pts __asm__("DAT_004a26b0");
extern int char_kind_code_pts __asm__("DAT_004b4b3c");
extern char tag_mark_name_a_pts[4] __asm__("DAT_004b4ccc");
extern char tag_mark_name_b_pts[4] __asm__("DAT_004b4d08");
extern char identifier_text_pts __asm__("DAT_004be4e0");

typedef struct { const InvDriverCall *calls; int count, k; } PtsState;
typedef struct { unsigned int storage, inline_flag, kind, count, pending, defines_type; int header_known; } PtsOut;

static const InvDriverCall *pts_take(PtsState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PTS_TAKE(c, kind) do { if ( !((c) = pts_take(s, (kind))) ) return 0; } while ( 0 )
#define PTS_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define PTS_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a new tag's record: an unflagged nominal record (a reference ending ";") or a scoped one */
static int pts_new_record(PtsState *s, unsigned int tag_class, int nominal_allowed, unsigned int *record)
{
  const InvDriverCall *c;
  PTS_TAKE(c, INV_DRIVER_NOMINAL_UNFLAGGED);
  if ( c->value && nominal_allowed )
  {
    PTS_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
    PTS_NEED(c->b == (unsigned int)&identifier_text_pts && c->c == tag_class && !c->d);
  }
  else
  {
    PTS_TAKE(c, INV_DRIVER_NEW_SCOPED);
    PTS_NEED(c->b == (unsigned int)&identifier_text_pts && c->c == tag_class);
  }
  *record = c->value;
  return inv_decay_operand_readable((const void *)*record, 12) ? 1 : -1;
}

/* struct, union or enum after its keyword */
static int pts_aggregate(PtsState *s, unsigned int type_header, unsigned int aggregate, unsigned int tag_class, unsigned int member_class, unsigned int storage,
                         unsigned int *defines_type)
{
  const InvDriverCall *c;
  unsigned int token, tag = 0, outer = 0, record;
  int status;
  PTS_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  token = c->value;
  if ( token == 57 )
  {
    PTS_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
    PTS_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    token = c->value;
    if ( token != 39 )   /* (a reference: the tag found or declared ahead) */
    {
      PTS_TAKE(c, INV_DRIVER_UNGET_TOKEN);
      PTS_TAKE(c, INV_DRIVER_FIND_DECLARED);
      PTS_NEED(c->a == token && c->b == (unsigned int)(int)(signed char)storage);
      if ( listing_open_pts )
        return -1;   /* (the listing note) */
      if ( (tag = c->value) )
      {
        if ( !inv_decay_operand_readable((const void *)tag, 24) || ((const signed char *)tag)[20] != (signed char)tag_class )
          return -1;   /* (tag already defined: the message) */
      }
      else
      {
        PTS_RUN(pts_new_record(s, tag_class, token == 32, &record));
        tag = record;
        PTS_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
        PTS_NEED(c->b == (unsigned int)tag_mark_name_a_pts && c->c == member_class && !c->d);
      }
      PTS_TAKE(c, INV_DRIVER_MAKE_TAGGED);
      PTS_NEED(c->a == type_header && c->b == tag);
      return 1;
    }
    PTS_TAKE(c, INV_DRIVER_NOMINAL_UNFLAGGED);
    if ( c->value )
      return -1;   /* (the dialect's nested tags) */
    PTS_TAKE(c, INV_DRIVER_FIND_SYMBOL);
    PTS_NEED(c->a == 5);
    if ( c->value )
    {
      if ( !inv_decay_operand_readable((const void *)c->value, 12) || ((const signed char *)c->value)[8] < 0 )
        return -1;   /* (redefinition of tag: the message) */
      outer = c->value;
    }
    if ( listing_open_pts )
      return -1;   /* (the listing note) */
  }
  else
  {
    PTS_TAKE(c, INV_DRIVER_UNGET_TOKEN);
    PTS_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
    PTS_NEED(c->a == 39);
  }
  PTS_RUN(pts_new_record(s, tag_class, 1, &record));
  tag = record;
  PTS_NEED(((const unsigned int *)tag)[2] & 0x80);
  PTS_TAKE(c, INV_DRIVER_MAKE_TAGGED);
  PTS_NEED(c->a == type_header && c->b == tag);
  if ( outer )
  {
    PTS_TAKE(c, INV_DRIVER_COPY8);
    PTS_NEED(c->a == outer + 24 && c->b == type_header);
    PTS_TAKE(c, INV_DRIVER_NEXT_MEMBER);
  }
  PTS_TAKE(c, INV_DRIVER_PUSH_NEW_SCOPE);
  if ( aggregate == 76 )
  {
    PTS_TAKE(c, INV_DRIVER_PARSE_ENUM_BODY);
    PTS_NEED(c->a == tag);
  }
  else
  {
    PTS_TAKE(c, INV_DRIVER_NOMINAL_UNFLAGGED);
    PTS_TAKE(c, INV_DRIVER_PARSE_MEMBER_DECLARATIONS);
    PTS_NEED(c->a == (aggregate == 90 ? 5u : 6u) && c->b == tag);
  }
  PTS_TAKE(c, INV_DRIVER_ADVANCE_SCOPE_STACK);
  *defines_type = 1;
  PTS_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  PTS_NEED(c->b == (unsigned int)tag_mark_name_b_pts && c->c == member_class && !c->d);
  if ( aggregate != 76 )
  {
    PTS_TAKE(c, INV_DRIVER_TYPE_ALIGNMENT);
    PTS_NEED(c->a == type_header);
  }
  PTS_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  PTS_NEED(c->a == 40);
  return 1;
}

static int pts_specifiers(PtsState *s, unsigned int type_header, PtsOut *out)
{
  const InvDriverCall *c;
  unsigned int base = 0, size = 0, volatile_keyword = 0, const_keyword = 0, sign = 0, token, bits = 0, mask = 0;
  int status, typedef_found = 0;
  out->storage = out->inline_flag = out->pending = out->defines_type = 0, out->header_known = 0;
  if ( dialect_pts || cxx_declaration_seen_pts )
    return -1;   /* (the dialect) */
  for ( ;; )
  {
    PTS_TAKE(c, INV_DRIVER_NEXT_TOKEN);
    token = c->value;
    switch ( token )
    {
    case 57:
      if ( !base && (sign || size) )
        base = 82;
      if ( base )
      {
        PTS_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        goto finish;
      }
      PTS_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
      PTS_TAKE(c, INV_DRIVER_FIND_TYPEDEF);
      PTS_NEED(!c->a);
      if ( c->value )
      {
        unsigned int symbol = c->value;
        typedef_found = 1;
        if ( listing_open_pts || !inv_decay_operand_readable((const void *)symbol, 32) )
          return -1;   /* (the listing note) */
        base = 90;
        if ( ((const unsigned char *)symbol)[20] == 99 )
        {
          PTS_TAKE(c, INV_DRIVER_COPY8);
          PTS_NEED(c->a == type_header && c->b == symbol + 24);
        }
        else
        {
          PTS_TAKE(c, INV_DRIVER_MAKE_TAGGED);
          PTS_NEED(c->a == type_header && c->b == symbol);
        }
        continue;
      }
      out->pending = 1;
      goto finish;
    case 66: case 84:
      if ( out->inline_flag )
        return -1;   /* (storage class not combinable with inline: the message) */
      /* fall through */
    case 77: case 89: case 115: case 126:
      if ( out->storage )
        return -1;   /* (invalid type combination: the message) */
      out->storage = token;
      continue;
    case 92:
      if ( out->storage )
        return -1;   /* (extern typedef without a linkage: the message) */
      out->storage = token;
      continue;
    case 69: case 74: case 78: case 82: case 95:
      if ( base )
        return -1;   /* (invalid type combination: the message) */
      base = token;
      continue;
    case 70:
      if ( const_keyword )
        return -1;
      const_keyword = token;
      continue;
    case 96:
      if ( volatile_keyword )
        return -1;
      volatile_keyword = token;
      continue;
    case 83: case 86:
      if ( size )
        return -1;
      size = token;
      continue;
    case 87: case 94:
      if ( sign )
        return -1;
      sign = token;
      continue;
    case 116:
      if ( out->storage && out->storage != 89 && out->storage != 126 && out->storage != 115 )
        return -1;   /* (illegal use of inline: the message) */
      out->inline_flag = token;
      continue;
    case 76: case 90: case 93: case 113:
      {
        unsigned int tag_class = token == 76 ? 120 : token == 93 ? 118 : 116, aggregate = token == 113 ? 90 : token;
        if ( base )
          return -1;   /* (invalid type combination: the message) */
        base = 90;
        PTS_RUN(pts_aggregate(s, type_header, aggregate, tag_class, tag_class + 1, out->storage, &out->defines_type));
      }
      continue;
    case 53: case 122:
      return -1;   /* (the dialect's scope and template) */
    default:
      PTS_TAKE(c, INV_DRIVER_UNGET_TOKEN);
      goto finish;
    }
  }
finish:
  if ( volatile_keyword == 96 )
    bits |= 0x80, mask = 2;
  if ( const_keyword == 70 )
    bits |= 0x40, mask |= 1;
  if ( sign == 94 )
    bits |= 0x20;
  out->count = 0, out->header_known = base != 90;
  switch ( base )
  {
  case 0:
    out->kind = 0;
    if ( size || bits || sign )
    {
      if ( !sign )
        bits |= 0x10;
      out->kind = size ? (size == 83 ? bits | 5 : bits | 3) : bits | 4;
    }
    break;
  case 69:
    if ( size )
      return -1;
    if ( !sign )
      bits |= 0x10;
    out->kind = bits | 2;
    break;
  case 74:
    if ( sign || (size && size != 83) )
      return -1;
    out->kind = (size ? 8 : 7) | bits;
    break;
  case 78:
    if ( sign || size == 86 )
      return -1;
    out->kind = (size ? 7 : 6) | bits;
    break;
  case 82:
    if ( !sign )
      bits |= 0x10;
    out->kind = (size ? (size == 83 ? 5 : 3) : 4) | bits;
    break;
  case 90:
    if ( sign || size )
      return -1;
    if ( bits )
    {
      PTS_TAKE(c, INV_DRIVER_ADD_QUALIFIER);
      PTS_NEED(c->a == type_header && (c->b & 0xff) == bits && c->c == mask);
    }
    break;
  case 95:
    if ( size || sign )
      return -1;
    out->kind = bits | 1;
    break;
  }
  if ( base != 90 && !sign && (out->kind & 0xf) == 2 )
    out->kind |= (unsigned int)char_kind_code_pts;
  (void)typedef_found;
  return 1;
}

int inv_parse_type_specifiers_member(unsigned int type_header, unsigned int header_after, unsigned int storage_after, unsigned int inline_after,
                                     unsigned int pending_after, int value, const InvDriverCall *calls, int count)
{
  PtsState s;
  PtsOut out;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = pts_specifiers(&s, type_header, &out);
  if ( status != 1 )
    return status;
  return s.k == count && (unsigned int)value == out.defines_type && (storage_after & 0xff) == out.storage && (inline_after & 0xff) == out.inline_flag
         && (!out.pending || pending_after) && (!out.header_known || (header_after & 0xffff) == ((out.kind & 0xff) | out.count << 8));
}
