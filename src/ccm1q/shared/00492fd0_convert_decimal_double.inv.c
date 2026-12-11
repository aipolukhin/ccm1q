/* Inverse of convert_decimal_double (00492fd0), from its code: the result zeroed
   (zero_double_words), an optional sign, the integer digits (at most 17 significant: each
   nonzero digit after the pending zeros' scaling (scale_by_power_of_ten) multiplies the
   result by ten (ccm_multiply_fp with double_ten) and adds its digit's double (ccm_add_fp
   with digit_doubles_by_character); further digits count the decimal exponent up), the
   pending zeros scaled, a '.' and the fraction's digits (the exponent counted down), the
   sign applied (negate_fp), an exponent part ('e' or 'E', a sign, its digits up to 3275;
   none is no number: the result zeroed again, 0), the total exponent (within +-32750)
   applied (scale_by_power_of_ten, dividing for a negative one); no digits is 0 with the
   cursor kept; else the cursor after the number and the status: an overflow -1 / 1 by the
   sign, an underflow the result zeroed, then 0 for a nonzero result or no significant
   digit (nonzero), else 2.  So the text, the count of characters, the trace (the records
   in the automaton's order, with their operands) and the cursor after give the value
   (inv_convert_decimal_double_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char double_ten_decimal[8] __asm__("DAT_004a0198");
extern unsigned char digit_table_anchor_decimal[] __asm__("s_bad_options_file_004a0000");

static int record_is(const InvDriverCall *calls, int count, int *k, int kind, unsigned int a, unsigned int b, unsigned int c)
{
  if ( *k >= count || calls[*k].kind != kind || calls[*k].a != a || calls[*k].b != b || calls[*k].c != c )
    return 0;
  ++*k;
  return 1;
}

int inv_convert_decimal_double_member(const unsigned int *result_double, const char *text, int characters_left, const char *cursor_after, int value,
                                      const InvDriverCall *calls, int count)
{
  unsigned int result = (unsigned int)result_double, digits = (unsigned int)digit_table_anchor_decimal - 56;
  const signed char *scan = (const signed char *)text;
  int left = characters_left, k = 0, significant = 0, pending = 0, decimal_exponent = 0, digits_exponent, exponent = 0, total, divide;
  int negative = 0, negative_exponent = 0, has_digits = 0, overflowed = 0, underflowed = 0, fraction;
  if ( !record_is(calls, count, &k, INV_DRIVER_ZERO_DOUBLE, result, 0, 0) )
    return 0;
  if ( left && (*scan == '+' || *scan == '-') )
  {
    negative = *scan == '-';
    if ( left > 0 )
      --left;
    ++scan;
  }
  for ( fraction = 0; fraction < 2; ++fraction )
  {
    if ( fraction )
    {
      if ( !(left && *scan == '.') )
        break;
      if ( left > 0 )
        --left;
      ++scan;
    }
    while ( left && *scan >= '0' && *scan <= '9' )
    {
      has_digits = 1;
      if ( significant || *scan != '0' )
        ++significant;
      if ( significant <= 17 )
      {
        if ( fraction )
        {
          if ( decimal_exponent <= -32750 )
            underflowed = 1;
          else
            --decimal_exponent;
        }
        if ( *scan == '0' )
        {
          if ( significant )
            ++pending;
        }
        else if ( !fraction || significant )
        {
          if ( pending )
          {
            if ( !record_is(calls, count, &k, INV_DRIVER_SCALE, result, (unsigned int)pending, 0) )
              return 0;
            if ( !calls[k - 1].value )
              overflowed = 1;
            pending = 0;
          }
          if ( !record_is(calls, count, &k, INV_DRIVER_FP_MULTIPLY, result, result, (unsigned int)double_ten_decimal)
               || !record_is(calls, count, &k, INV_DRIVER_FP_ADD, result, result, digits + 8 * (unsigned int)*scan) )
            return 0;
        }
      }
      else if ( fraction )
        --significant;
      else if ( decimal_exponent >= 32750 )
        overflowed = 1;
      else
        ++decimal_exponent;
      if ( left > 0 )
        --left;
      ++scan;
    }
    if ( !fraction && pending )
    {
      if ( !record_is(calls, count, &k, INV_DRIVER_SCALE, result, (unsigned int)pending, 0) )
        return 0;
      if ( !calls[k - 1].value )
        overflowed = 1;
      pending = 0;
    }
  }
  digits_exponent = pending + decimal_exponent;
  if ( !has_digits )
    return k == count && !value && cursor_after == text;
  if ( negative )   /* (negate_fp of the result into itself) */
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_NEGATE_FP || calls[k].a != result || calls[k].b != result )
      return 0;
    ++k;
  }
  if ( left && (*scan == 'e' || *scan == 'E') )
  {
    if ( left > 0 )
      --left;
    ++scan;
    if ( left && (*scan == '+' || *scan == '-') )
    {
      negative_exponent = *scan == '-';
      if ( left > 0 )
        --left;
      ++scan;
    }
    if ( !left || *scan < '0' || *scan > '9' )
      return record_is(calls, count, &k, INV_DRIVER_ZERO_DOUBLE, result, 0, 0) && k == count && !value && cursor_after == text;
    while ( left && *scan >= '0' && *scan <= '9' )
    {
      if ( exponent <= 3275 )
        exponent = *scan - '0' + 10 * exponent;
      else if ( negative_exponent )
        underflowed = 1;
      else
        overflowed = 1;
      if ( left > 0 )
        --left;
      ++scan;
    }
    if ( negative_exponent )
      exponent = -exponent;
  }
  if ( !significant )
    exponent = digits_exponent = overflowed = underflowed = 0;
  total = exponent + digits_exponent > 32750 ? 32750 : exponent + digits_exponent < -32750 ? -32750 : digits_exponent + exponent;
  divide = total < 0;
  if ( divide )
    total = -total;
  if ( !record_is(calls, count, &k, INV_DRIVER_SCALE, result, (unsigned int)total, (unsigned int)divide) )
    return 0;
  if ( !calls[k - 1].value )
  {
    if ( divide )
      underflowed = 1;
    else
      overflowed = 1;
  }
  if ( cursor_after != (const char *)scan )
    return 0;
  if ( overflowed )
    return k == count && value == (negative ? -1 : 1);
  if ( underflowed && !record_is(calls, count, &k, INV_DRIVER_ZERO_DOUBLE, result, 0, 0) )
    return 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_NONZERO || calls[k].a != result )
    return 0;
  return k + 1 == count && value == (calls[k].value || !significant ? 0 : 2);
}
