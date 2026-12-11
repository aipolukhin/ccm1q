/* Inverse of parse_declared_type (00437ce9), from its code: the specifiers' header copied
   (copy_words8); the declarator's rows (parse_declarator into the 64-row frame: its rows
   after the call are records); the specifiers' own derivations appended, outermost first
   (ccm_derivation_kind; a function its parameters unmarked and its descriptor
   (unmark_parameters, ccm_function_descriptor), a member kind 0x10 its struct
   descriptor, a kind 4 its base's descriptor, else its mode word; each then stepped to
   its base: ccm_header_base_step); the declared type's kind the specifiers'; an aggregate
   or bit-field base one more row (its descriptor, or the bit field's mode word; its
   element size the struct's size); the rows from the innermost: an array of the
   declarator's its dimension times the element size in bytes (an overflow a message), a
   function after an array or a function, an array of functions, references (the
   dialect's) messages, pointers the pointer size (a pointer to a function ptrf's); the
   header's row count, index 0 and table: rows of one or two plain slots (slot_flag_or_empty:
   flag 4 or 8, or no word) shared through the derivation cache by their kinds (allocated
   and copied once: allocate_derivation_table; a flagged row's word then the first one's),
   else a table of their own.  The header and the table are read after.  So the trace, the
   specifiers before, the declared header and table after and the value are a member when
   the code run on them gives them (inv_parse_declared_type_member: 1, or 0; -1 the
   messages, member pointers and the dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_pdt __asm__("DAT_004be690");
extern short type_widths_pdt[16] __asm__("DAT_004bdb80");
extern short ptrf_option_pdt __asm__("DAT_004bdb7a");
extern short object_unit_pdt __asm__("DAT_004bdb78");
extern unsigned int derivation_cache_pdt[] __asm__("DAT_004b7fc0");

#define PDT_ROWS 66
typedef struct { const InvDriverCall *calls; int count, k; unsigned int rows[PDT_ROWS][2]; const unsigned int *cache_before; } PdtState;

static const InvDriverCall *pdt_take(PdtState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define PDT_TAKE(c, kind) do { if ( !((c) = pdt_take(s, (kind))) ) return 0; } while ( 0 )
#define PDT_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static int pdt_type(PdtState *s, const unsigned int *specifier_words, unsigned int specifier_type, unsigned int declared_type, int declarator_flags, int *value)
{
  const InvDriverCall *c;
  unsigned int source_at, slots_at, kind = specifier_words[0] & 0xff, total;
  int rows, declarator_rows, specifier_rows = (int)((specifier_words[0] >> 8) & 0xff), i, element, aggregate;
  PDT_TAKE(c, INV_DRIVER_COPY8);
  PDT_NEED(c->b == specifier_type && c->c == specifier_words[0] && c->d == specifier_words[1]);
  source_at = c->a;
  if ( dialect_pdt )
    return -1;   /* (the dialect's scopes) */
  PDT_TAKE(c, INV_DRIVER_PARSE_DECLARATOR);
  PDT_NEED(c->c == 64 && c->d == (unsigned int)declarator_flags);
  slots_at = c->a, rows = declarator_rows = (int)c->out;
  if ( rows < 0 || rows > 64 )
    return -1;
  for ( i = 0; i < rows; ++i )
  {
    PDT_TAKE(c, INV_DRIVER_DECLARATOR_ROW);
    PDT_NEED(c->a == (unsigned int)i);
    s->rows[i][0] = c->b, s->rows[i][1] = c->c;
  }
  for ( i = 0; i < specifier_rows; ++i )
  {
    unsigned int row_kind;
    if ( rows > 64 )
      return -1;   /* (type declaration nested too deep: the message) */
    PDT_TAKE(c, INV_DRIVER_DERIVATION_KIND0);
    PDT_NEED(c->a == source_at);
    s->rows[rows][0] = row_kind = c->value;
    if ( row_kind == 2 )
    {
      PDT_TAKE(c, INV_DRIVER_UNMARK);
      PDT_NEED(c->a == source_at);
      PDT_TAKE(c, INV_DRIVER_DESCRIPTOR);
      PDT_NEED(c->a == source_at);
    }
    else if ( row_kind & 0x10 )
    {
      PDT_TAKE(c, INV_DRIVER_STRUCT_DESCRIPTOR);
      PDT_NEED(c->a == source_at);
    }
    else if ( row_kind & 4 )
    {
      unsigned int destination;
      PDT_TAKE(c, INV_DRIVER_BASE_STEP);
      PDT_NEED(c->a == source_at);
      destination = c->b;
      PDT_TAKE(c, INV_DRIVER_DESCRIPTOR);
      PDT_NEED(c->a == destination);
    }
    else
    {
      PDT_TAKE(c, INV_DRIVER_MODE_WORD);
      PDT_NEED(c->a == source_at);
    }
    s->rows[rows][1] = c->value;
    PDT_TAKE(c, INV_DRIVER_BASE_STEP);
    PDT_NEED(c->a == source_at && c->b == source_at);
    ++rows;
  }
  element = type_widths_pdt[kind & 0xf];
  aggregate = (kind & 0xf) >= 9 && (kind & 0xf) <= 12;
  if ( aggregate )
  {
    if ( rows > 64 )
      return -1;   /* (type declaration nested too deep: the message) */
    s->rows[rows][0] = 0;
    if ( (kind & 0xf) == 0xb )
    {
      PDT_TAKE(c, INV_DRIVER_MODE_WORD);
      PDT_NEED(c->a == source_at);
      s->rows[rows][1] = c->value, element = 0;
    }
    else
    {
      PDT_TAKE(c, INV_DRIVER_STRUCT_DESCRIPTOR);
      PDT_NEED(c->a == source_at);
      s->rows[rows][1] = c->value;
      element = c->value && inv_decay_operand_readable((const void *)(c->value + 4), 4) ? *(const int *)(c->value + 4) : 0;
    }
  }
  for ( i = rows - 1; i >= 0; --i )
  {
    unsigned int row_kind = s->rows[i][0];
    switch ( row_kind )
    {
    case 2:
      if ( i && (s->rows[i - 1][0] == 3 || s->rows[i - 1][0] == 2) )
        return -1;   /* (functions cannot return arrays or functions: the messages) */
      break;
    case 3:
      if ( i < declarator_rows )
      {
        int dimension = (int)s->rows[i][1], bytes = (int)((unsigned int)element * (unsigned int)dimension);
        if ( bytes && (bytes < 0 || element > bytes || dimension > bytes || dimension != bytes / element) )
          return -1;   /* (total array size is too large: the message) */
        element = bytes, s->rows[i][1] = (unsigned int)bytes;
      }
      else
        element = (int)s->rows[i][1];
      if ( i && s->rows[i - 1][0] == 2 )
        return -1;   /* (arrays of functions not allowed: the message) */
      break;
    case 8: case 9: case 0xa: case 0xb:
      if ( i && (s->rows[i - 1][0] == 3 || (s->rows[i - 1][0] & 0x14) || (s->rows[i - 1][0] & 8)) )
        return -1;   /* (references: the dialect's messages) */
      element = i + 1 < rows && s->rows[i + 1][0] == 2 ? ptrf_option_pdt : object_unit_pdt;
      break;
    case 0x10: case 0x11: case 0x12: case 0x13:
      return -1;   /* (member pointers: the dialect's) */
    default:
      element = i + 1 < rows && s->rows[i + 1][0] == 2 ? ptrf_option_pdt : object_unit_pdt;
      break;
    }
  }
  if ( !inv_decay_operand_readable((const void *)declared_type, 8) )
    return -1;
  PDT_NEED(*(const unsigned int *)declared_type == (kind | (unsigned int)rows << 8));
  total = (unsigned int)aggregate + (unsigned int)rows;
  if ( total )
  {
    unsigned int table = ((const unsigned int *)declared_type)[1], j;
    int cached = 0, copied = 1;
    if ( total <= 2 )   /* (a plain slot: flag 4 or 8, or no word) */
    {
      PDT_TAKE(c, INV_DRIVER_SLOT_FLAG);
      PDT_NEED(c->a == slots_at && c->value == ((s->rows[0][0] & 0xc) || !s->rows[0][1]));
      if ( c->value )
      {
        if ( total == 1 )
          cached = 1;
        else
        {
          PDT_TAKE(c, INV_DRIVER_SLOT_FLAG);
          PDT_NEED(c->a == slots_at + 8 && c->value == ((s->rows[1][0] & 0xc) || !s->rows[1][1]));
          cached = c->value != 0;
        }
      }
    }
    if ( cached )
    {
      unsigned int key = total == 2 ? 16 * s->rows[1][0] | s->rows[0][0] : s->rows[0][0];
      copied = 0;
      if ( key >= INV_DERIVATION_CACHE )
        return -1;
      if ( !s->cache_before[key] )   /* (the cache's entry empty before: allocated and copied) */
      {
        PDT_TAKE(c, INV_DRIVER_ALLOCATE_TABLE);
        PDT_NEED(c->a == (unsigned int)&derivation_cache_pdt[key] && c->b == total);
        copied = 1;
      }
      PDT_NEED(table == derivation_cache_pdt[key]);
    }
    else
    {
      PDT_TAKE(c, INV_DRIVER_ALLOCATE_TABLE);
      PDT_NEED(c->a == declared_type + 4 && c->b == total);
    }
    if ( !inv_decay_operand_readable((const void *)table, total * 8) )
      return -1;
    for ( j = 0; j < total; ++j )   /* (a shared table copied before: its kinds; a word only where neither has flag 4 or 8) */
      PDT_NEED(((const unsigned int *)table)[2 * j] == s->rows[j][0]
               && (copied ? ((const unsigned int *)table)[2 * j + 1] == s->rows[j][1] : (s->rows[j][0] & 0xc) || ((const unsigned int *)table)[2 * j + 1] == s->rows[j][1]));
  }
  *value = declarator_rows;
  return 1;
}

int inv_parse_declared_type_member(unsigned int specifier_type, const unsigned int *specifier_words, unsigned int declared_type, int declarator_flags, int value,
                                   const unsigned int *cache_before, const InvDriverCall *calls, int count)
{
  PdtState state, *s = &state;
  int status, got;
  s->calls = calls, s->count = count, s->k = 0, s->cache_before = cache_before;
  status = pdt_type(s, specifier_words, specifier_type, declared_type, declarator_flags, &got);
  return status != 1 ? status : s->k == count && got == value;
}
