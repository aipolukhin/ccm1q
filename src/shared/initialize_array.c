#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_initary[];
extern unsigned int __cdecl base_type_is_array(SdsTypeHeader *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern unsigned int __cdecl copy_type_derivations(SdsTypeHeader *type_header, unsigned int *, unsigned int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int accept_left_brace(void);
extern unsigned int __cdecl emit_string_data(int, int, int, unsigned int);
extern int initializer_space_kind;
extern int __cdecl set_derivation(int, int, int, int);
extern unsigned int __cdecl add_data_pad(int, unsigned int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_string_too_large_for_array[];
extern int __cdecl report_message_0x12(char *Source);
extern char str_array_initializer_truncated[];
extern int unget_token();
extern char str_unknown_lower_dimension_of_array[];
extern int __cdecl layout_initializer_type(SdsTypeHeader *type_header);
extern int peek_token();
extern unsigned int __cdecl expect_token(int);
extern char str_missing_around_array_initiali[];
extern void __cdecl cxx_default_construct_array_tail(SdsTypeHeader *element_type, unsigned int remaining_bytes);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *);
extern unsigned int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern int next_token();
extern int __cdecl type_base_code(unsigned char *);
extern unsigned int __cdecl close_initializer_braces(int);
int __cdecl initialize_array(SdsTypeHeader *array_type);

int __cdecl initialize_array(SdsTypeHeader *array_type)
{
  unsigned int bound;
  unsigned int string_bytes;
  int braced;
  unsigned int remaining;
  unsigned int string_length;
  int total_bytes;
  SdsTypeHeader element_type;
  unsigned int derivations[2];
  int open_bound;
  int element_bytes;

  open_bound = 0;
  if ( !base_type_is_array(array_type) )
    ccm_template_error(str_initary);
  ccm_header_base_step(array_type, &element_type);
  element_bytes = backend_type_size_bytes(&element_type);
  remaining = ccm_header_mode_word(array_type);
  if ( !remaining )
  {
    open_bound = 1;
    copy_type_derivations(array_type, derivations, 0);
    copy_words8(array_type, derivations);
  }
  braced = accept_left_brace();
  if ( next_token() == TOKEN_STRING_LITERAL && type_base_code(&element_type) == 2 )
  {
    if ( open_bound )
    {
      string_length = emit_string_data(initializer_space_kind, 0, 0, 0);
      set_derivation((int)array_type, 0, 3, string_length);
    }
    else
    {
      bound = ccm_header_mode_word(array_type);
      string_bytes = emit_string_data(initializer_space_kind, 0, 0, bound);
      if ( string_bytes <= remaining )
      {
        add_data_pad(initializer_space_kind, remaining - string_bytes);
      }
      else if ( compiler_options.dialect )
      {
        ccm_raw_template_message(str_string_too_large_for_array);
      }
      else
      {
        report_message_0x12(str_array_initializer_truncated);
      }
    }
  }
  else
  {
    unget_token();
    if ( open_bound )
    {
      if ( braced )
      {
        total_bytes = 0;
        while ( peek_token() != TOKEN_RIGHT_BRACE )
        {
          if ( layout_initializer_type(&element_type) )
            ccm_raw_template_message(str_unknown_lower_dimension_of_array);
          total_bytes += element_bytes;
          if ( peek_token() == TOKEN_RIGHT_BRACE )
            break;
          expect_token(TOKEN_COMMA);
        }
        set_derivation((int)array_type, 0, 3, total_bytes);
      }
      else
      {
        ccm_raw_template_message(str_missing_around_array_initiali);
      }
    }
    else
    {
      while ( remaining )
      {
        if ( layout_initializer_type(&element_type) )
          ccm_raw_template_message(str_unknown_lower_dimension_of_array);
        remaining -= element_bytes;
        if ( !remaining )
          break;
        if ( peek_token() == TOKEN_RIGHT_BRACE )
        {
          if ( compiler_options.dialect && (cxx_is_constructed_aggregate(&element_type) || cxx_is_array_of_constructed_type(&element_type)) )
            cxx_default_construct_array_tail(&element_type, remaining);
          else
            add_data_pad(initializer_space_kind, remaining);
          remaining = 0;
        }
        else
        {
          expect_token(TOKEN_COMMA);
        }
      }
    }
  }
  close_initializer_braces(braced);
  return open_bound;
}
