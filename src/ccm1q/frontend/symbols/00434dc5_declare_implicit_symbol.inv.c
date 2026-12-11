/* Inverse of declare_implicit_symbol (00434dc5), from its code (C: opt_50 is the C++
   overload and linkage steps, refused -1): a file-level function of the identifier
   (find_symbol_of_type 4) is, inside a function scope with class 8 or 16, checked against
   the type (types_assignable with its type's copy; a mismatch of function-call forms,
   isfcncd, the "type mismatch" error, a trap stub: -1; else the warning,
   report_format_0x12) and returned; one of class 1 or 100 loses its +8 flag 0x20 at file
   level, is checked (the warning) and a function type on both sides takes the merged
   argument types (ccm_derivation_kind 2 twice, fcnargtyp), a non-function type its type;
   another class is "redefined" (a trap stub: -1).  Inside a scope a local one
   (find_symbol_of_type 0x10) of class 1, 8 or 16 is checked the same way ("using previous
   type" for a one-derivation function of an int kind flagged 0x20 from another scope; its
   type then), its function type merged (stored for class 1); another class "redefined"
   (-1).  Then (in a scope, not static) a missing local is created
   (ccm_create_internal_symbol class 1, its type, flag 0x20, +16 0, its scope, installed:
   ccm_install_internal_symbol 1); a class 100 file-level one of this scope is returned; a
   missing one, or a forced or file-function-shadowing (find_symbol_of_type 8) local, is
   created (class 1 at file level, else 100; a static one named: ccm_new_internal_name_id,
   in a scope +16 0 and installed); the symbol gets the type, the value it.  So the trace,
   parsed once in this order, the scope and the symbols after give the arguments; the
   symbols' words the steps overwrite are any (inv_declare_implicit_symbol_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_implicit __asm__("DAT_004be690");
extern unsigned short *scope_stack_top_implicit __asm__("DAT_004bcc24");
extern char identifier_text_implicit[] __asm__("DAT_004be4e0");
extern char str_type_mismatch_on_implicit[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern char str_using_previous_type_for_implicit[] __asm__("s_using_previous_type_for_'%s'_004a5ce0");

static int record_at(const InvDriverCall *calls, int count, int k, int kind)
{
  return k < count && calls[k].kind == kind;
}

/* the type check against a symbol's type copy: 1 assignable, 0 not, -2 another trace */
static int checked_implicit(unsigned int type, const InvDriverCall *calls, int count, int *k, unsigned int *copy)
{
  if ( !record_at(calls, count, *k, INV_DRIVER_TYPES_ASSIGNABLE) || calls[*k].a != type || calls[*k].c )
    return -2;
  *copy = calls[*k].b;
  return calls[(*k)++].value ? 1 : 0;
}

static int warned_implicit(const char *message, const InvDriverCall *calls, int count, int *k)
{
  if ( !record_at(calls, count, *k, INV_DRIVER_FORMAT12) || calls[*k].a != (unsigned int)message || calls[*k].b != (unsigned int)identifier_text_implicit )
    return 0;
  ++*k;
  return 1;
}

/* function types on both sides merged (fcnargtyp): 1 merged, 0 not, -2 another trace; with
   else_copy a non-function type takes the copy (its kind read again); the merged type's words
   from its record (the type fcnargtyp gives is its caller's stack copy: gone when this is
   checked) */
static int merged_implicit(unsigned int *type, unsigned int copy, int else_copy, const InvDriverCall *calls, int count, int *k, unsigned int *words)
{
  if ( !record_at(calls, count, *k, INV_DRIVER_DERIVATION_KIND0) || calls[*k].a != *type )
    return -2;
  if ( calls[(*k)++].value == 2 )
  {
    if ( !record_at(calls, count, *k, INV_DRIVER_DERIVATION_KIND0) || calls[*k].a != copy )
      return -2;
    if ( calls[(*k)++].value == 2 )
    {
      if ( !record_at(calls, count, *k, INV_DRIVER_FCNARGTYP) || calls[*k].a != copy || calls[*k].b != *type )
        return -2;
      words[0] = calls[*k].d, words[1] = calls[*k].e, *type = calls[(*k)++].value;
      return 1;
    }
  }
  if ( else_copy )
  {
    if ( !record_at(calls, count, *k, INV_DRIVER_DERIVATION_KIND0) || calls[*k].a != *type )
      return -2;
    if ( calls[(*k)++].value != 2 )
      *type = copy;
  }
  return 0;
}

int inv_declare_implicit_symbol_member(unsigned int type, int forced, int static_local, unsigned int value, const InvDriverCall *calls, int count)
{
  unsigned int scope = *scope_stack_top_implicit, symbol, file_symbol, copy = 0, source = type, merged[2] = {0, 0}, merged_type = 0;
  int k = 0, r, in_scope = scope != 0, plain = in_scope && !static_local, create;
  if ( opt_50_dialect_implicit )
    return -1;
  if ( !record_at(calls, count, k, INV_DRIVER_FIND_SYMBOL_OF_TYPE) || calls[k].a != 4 || calls[k].b != type )
    return 0;
  symbol = calls[k++].value;
  if ( symbol )
  {
    unsigned char symbol_class = ((const unsigned char *)symbol)[20];
    if ( in_scope && (symbol_class == 8 || symbol_class == 16) )
    {
      if ( (r = checked_implicit(type, calls, count, &k, &copy)) == -2 )
        return 0;
      if ( !r )
      {
        if ( !record_at(calls, count, k, INV_DRIVER_ISFCNCD) || calls[k].a != type )
          return 0;
        if ( calls[k++].value )
          return -1;
        if ( !record_at(calls, count, k, INV_DRIVER_ISFCNCD) || calls[k].a != copy )
          return 0;
        if ( calls[k++].value )
          return -1;
        if ( !warned_implicit(str_type_mismatch_on_implicit, calls, count, &k) )
          return 0;
      }
      return k == count && value == symbol;
    }
    if ( symbol_class != 1 && symbol_class != 100 )
      return -1;
    if ( !in_scope && (*(const unsigned int *)(symbol + 8) & 0x20) )
      return 0;
    if ( (r = checked_implicit(type, calls, count, &k, &copy)) == -2 )
      return 0;
    if ( !r && !warned_implicit(str_type_mismatch_on_implicit, calls, count, &k) )
      return 0;
    if ( (r = merged_implicit(&type, copy, 1, calls, count, &k, merged)) == -2 )
      return 0;
    if ( r )
      merged_type = type;
    source = r ? type : type == copy ? symbol + 24 : source;
  }
  file_symbol = symbol;
  if ( in_scope )
  {
    if ( !record_at(calls, count, k, INV_DRIVER_FIND_SYMBOL_OF_TYPE) || calls[k].a != 0x10 || calls[k].b != type )
      return 0;
    symbol = calls[k++].value;
    if ( symbol )
    {
      unsigned char symbol_class = ((const unsigned char *)symbol)[20];
      if ( symbol_class != 1 && symbol_class != 8 && symbol_class != 16 )
        return -1;
      if ( (r = checked_implicit(type, calls, count, &k, &copy)) == -2 )
        return 0;
      if ( !r )
      {
        int previous = 0;
        if ( ((const unsigned char *)type)[1] == 1 )   /* (the condition's kind read) */
        {
          if ( !record_at(calls, count, k, INV_DRIVER_DERIVATION_KIND0) || calls[k].a != type )
            return 0;
          previous = calls[k++].value == 2 && (((const unsigned char *)type)[0] & 0xf) == 4 && (*(const unsigned char *)(symbol + 8) & 0x20)
                     && scope != *(const unsigned int *)(symbol + 4);
        }
        if ( !warned_implicit(previous ? str_using_previous_type_for_implicit : str_type_mismatch_on_implicit, calls, count, &k) )
          return 0;
        if ( previous )
          type = copy, source = symbol + 24;
      }
      if ( (r = merged_implicit(&type, copy, 0, calls, count, &k, merged)) == -2 )
        return 0;
      if ( r )
      {
        source = merged_type = type;
        if ( symbol_class == 1 && memcmp((const unsigned char *)symbol + 24, merged, 8) )
          return 0;
      }
    }
  }
  if ( plain && !symbol )
  {
    if ( !record_at(calls, count, k, INV_DRIVER_CREATE_SYMBOL) || calls[k].b != (unsigned int)identifier_text_implicit || calls[k].c != 1 || calls[k].d != 1 )
      return 0;
    symbol = calls[k++].value;
    if ( !(*(const unsigned int *)(symbol + 8) & 0x20) || *(const unsigned short *)(symbol + 16) || *(const unsigned int *)(symbol + 4) != scope
         || !record_at(calls, count, k, INV_DRIVER_INSTALL) || calls[k].a != symbol || calls[k].b != 1 )
      return 0;
    ++k;
  }
  if ( plain && file_symbol && ((const unsigned char *)file_symbol)[20] == 100 && *(const unsigned short *)(file_symbol + 16) == scope )
    return k == count && value == file_symbol;
  create = !symbol;
  if ( !create && plain )
  {
    if ( forced )
      create = 1;
    else
    {
      if ( !record_at(calls, count, k, INV_DRIVER_FIND_SYMBOL_OF_TYPE) || calls[k].a != 8 || calls[k].b != type )
        return 0;
      create = calls[k++].value != 0;
    }
  }
  if ( create )
  {
    if ( !record_at(calls, count, k, INV_DRIVER_CREATE_SYMBOL) || calls[k].b != (unsigned int)identifier_text_implicit || calls[k].c != (unsigned int)(plain ? 100 : 1)
         || calls[k].d != 1 )
      return 0;
    symbol = calls[k++].value;
    if ( static_local )
    {
      if ( !record_at(calls, count, k, INV_DRIVER_NEW_NAME_ID) || *(const unsigned int *)(symbol + 12) != calls[k].value )
        return 0;
      ++k;
      if ( in_scope )
      {
        if ( *(const unsigned short *)(symbol + 16) || !record_at(calls, count, k, INV_DRIVER_INSTALL) || calls[k].a != symbol || calls[k].b != 1 )
          return 0;
        ++k;
      }
    }
  }
  return k == count && value == symbol && !memcmp((const unsigned char *)symbol + 24, source && source == merged_type ? (const void *)merged : (const void *)source, 8);
}
