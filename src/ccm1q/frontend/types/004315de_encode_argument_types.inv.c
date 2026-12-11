/* Inverse of encode_argument_types (004315de), from its code: a negative position is -1; a
   prototype (+7 without 0x80) encodes each parameter (next_parameter_record from the record,
   until none or the ellipsis record of class 115): its kind byte (a function-pointer flag
   0x10 with kind 2 flipped to 13, 0x10 set when it has derivations), a structure kind
   (9, 10, 12) followed by its class name (struct_descriptor of the base type,
   encode_class_name), then per derivation (ccm_derivation_kind, one step each:
   ccm_header_base_step) a 1 before a qualified (0x18) one, its kind, for an array (3) the
   element count in four 7-bit bytes (ccm_header_mode_word over backend_type_size_bytes of
   the element; 0 for the first array of a parameter), 0 for kind 8, the class name for
   0x10, the argument types of a function (ccm_function_descriptor, the function's own call,
   inline), and a closing 0; the ellipsis record's byte 0x20 when its +4 flag 1 is set.  An
   old-style function is a single 0 (or -1 in mode 1); any byte past the size gives -1.  So
   the trace, parsed once (the parameter steps' records, the kinds, the class names' outer
   records, the counts' words), and the bytes written give the value
   (inv_encode_argument_types_member: 1, or 0; -1 under opt_50, its C++ "this" step). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_encode __asm__("DAT_004be690");

static int byte_at(const unsigned char *buffer, int at, int size, unsigned int byte, int *ok)
{
  if ( at + 1 > size )
    return 0;
  *ok = buffer[at] == (unsigned char)byte;
  return 1;
}

/* one call's records from *k: 1 and its value in *result, 0 for another trace */
static int encoded_in_order(const unsigned char *function_record, const unsigned char *buffer, int at, int size, int mode, const InvDriverCall *calls, int count,
                            int *k, int *result)
{
  const unsigned char *cursor = function_record;
  int ok = 1;
  if ( at < 0 )
    return *result = -1, 1;
  if ( function_record[7] & 0x80 )
  {
    if ( mode == 1 || !byte_at(buffer, at, size, 0, &ok) )
      return *result = -1, 1;
    return *result = at + 1, ok;
  }
  for ( ;; )
  {
    unsigned int kind;
    if ( *k >= count || calls[*k].kind != INV_DRIVER_NEXT_PARAMETER )
      return 0;
    cursor = (const unsigned char *)calls[(*k)++].b;
    if ( !cursor || cursor[20] == 115 )
      break;
    if ( opt_50_dialect_encode )
      return -1;
    kind = cursor[24];
    if ( (kind & 0x10) && (kind & 0xf) == 2 )
      kind ^= 0xf;
    kind = cursor[25] ? kind | 0x10 : kind & ~0x10u;
    if ( !byte_at(buffer, at, size, kind, &ok) )
      return *result = -1, 1;
    if ( !ok )
      return 0;
    ++at;
    if ( (kind & 0xf) == 9 || (kind & 0xf) == 10 || (kind & 0xf) == 12 )
    {
      if ( *k + 1 >= count || calls[*k].kind != INV_DRIVER_STRUCT_DESCRIPTOR || calls[*k + 1].kind != INV_DRIVER_ENCODE_CLASS || calls[*k + 1].a != calls[*k].value
           || calls[*k + 1].b != (unsigned int)buffer || (int)calls[*k + 1].c != at || (int)calls[*k + 1].d != size )
        return 0;
      at = (int)calls[*k + 1].value, *k += 2;
      if ( at < 0 )
        return *result = -1, 1;
    }
    if ( kind & 0x10 )
    {
      int after_array_or_pointer = 0;
      for ( ;; )
      {
        unsigned int derivation;
        if ( *k >= count || calls[*k].kind != INV_DRIVER_DERIVATION_KIND0 )
          return 0;
        if ( !(derivation = calls[(*k)++].value) )
          break;
        if ( derivation & 0x18 )
        {
          if ( !byte_at(buffer, at, size, 1, &ok) )
            return *result = -1, 1;
          if ( !ok )
            return 0;
          ++at;
        }
        if ( !byte_at(buffer, at, size, derivation, &ok) )
          return *result = -1, 1;
        if ( !ok )
          return 0;
        ++at;
        if ( derivation & 4 )
          after_array_or_pointer = 1;
        else if ( derivation == 3 )
        {
          unsigned int elements = 0;
          if ( at + 4 > size )
            return *result = -1, 1;
          if ( after_array_or_pointer )
          {
            if ( *k + 1 >= count || calls[*k].kind != INV_DRIVER_MODE_WORD || calls[*k + 1].kind != INV_DRIVER_TYPE_SIZE || !calls[*k + 1].value )
              return 0;
            elements = (unsigned int)((int)calls[*k].value / (int)calls[*k + 1].value), *k += 2;
          }
          if ( buffer[at] != (elements >> 21 & 0x7f) || buffer[at + 1] != (elements >> 14 & 0x7f) || buffer[at + 2] != (elements >> 7 & 0x7f)
               || buffer[at + 3] != (elements & 0x7f) )
            return 0;
          at += 4, after_array_or_pointer = 1;
        }
        else if ( derivation & 8 )
        {
          if ( !byte_at(buffer, at, size, 0, &ok) )
            return *result = -1, 1;
          if ( !ok )
            return 0;
          ++at, after_array_or_pointer = 1;
        }
        else if ( derivation & 0x10 )
        {
          if ( *k + 1 >= count || calls[*k].kind != INV_DRIVER_STRUCT_DESCRIPTOR || calls[*k + 1].kind != INV_DRIVER_ENCODE_CLASS || calls[*k + 1].a != calls[*k].value
               || calls[*k + 1].b != (unsigned int)buffer || (int)calls[*k + 1].c != at || (int)calls[*k + 1].d != size )
            return 0;
          at = (int)calls[*k + 1].value, *k += 2, after_array_or_pointer = 1;
          if ( at < 0 )
            return *result = -1, 1;
        }
        else
        {
          const unsigned char *function;
          if ( *k >= count || calls[*k].kind != INV_DRIVER_DESCRIPTOR )
            return 0;
          function = (const unsigned char *)calls[(*k)++].value;
          if ( !encoded_in_order(function, buffer, at, size, mode, calls, count, k, &at) )
            return 0;
          if ( at < 0 )
            return *result = -1, 1;
          after_array_or_pointer = 0;
        }
      }
      if ( !byte_at(buffer, at, size, 0, &ok) )
        return *result = -1, 1;
      if ( !ok )
        return 0;
      ++at;
    }
  }
  if ( !cursor || cursor[20] != 115 || at + 1 > size )
    return *result = -1, 1;
  if ( buffer[at] != ((*(const unsigned int *)(cursor + 4) & 1) ? 0x20 : 0) )
    return 0;
  return *result = at + 1, 1;
}

int inv_encode_argument_types_member(const unsigned char *function_record, const unsigned char *buffer, int at, int size, int mode, int value,
                                     const InvDriverCall *calls, int count)
{
  int k = 0, got, r = encoded_in_order(function_record, buffer, at, size, mode, calls, count, &k, &got);
  return r < 0 ? -1 : r == 1 && k == count && got == value;
}
