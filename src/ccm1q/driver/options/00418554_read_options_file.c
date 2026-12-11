/* 00418554 read_options_file (READ: freads the 0x80-byte options block, then option letters) */
#include "ccm1q_raw.h"
extern FILE *options_stream __asm__("DAT_004a26a8");
extern FILE *__cdecl ccm1q_open_output(char *FileName, char *Mode) __asm__("FUN_00491400");
extern char str_read_binary_mode[] __asm__("DAT_004b5628");
extern int __cdecl stream_size(FILE *Stream) __asm__("FUN_00492510");
extern char __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_bad_options_file[] __asm__("s_bad_options_file_004a0000");
extern void *__cdecl malloc_or_fatal(size_t Size) __asm__("FUN_004924d0");
extern int __cdecl read_fully(char *Buffer, size_t ElementSize, size_t ElementCount, FILE *Stream) __asm__("FUN_00492450");
extern int options_block __asm__("DAT_004be640");
extern int __cdecl close_stream_slot(int *) __asm__("FUN_00491390");
extern int opt_7c_magic __asm__("DAT_004be6bc");
extern int option_cursor __asm__("DAT_004a27a0");
extern const char *ccm1q_options_end;
extern int output_file_name __asm__("DAT_004a26c8");
extern int next_option_string(void) __asm__("FUN_00418b60");
extern char *listing_file_name __asm__("DAT_004a26cc");
extern char output_file_given __asm__("DAT_004a26b4");
extern int __cdecl parse_target_spec(int, int) __asm__("FUN_00491c50");
extern int __cdecl trgt_init(__int16, int n) __asm__("FUN_004672e0");
extern int __cdecl region_name_option(int, char *Str) __asm__("FUN_0041885c");
extern void __cdecl read_memory_option(int letter, char *text) __asm__("FUN_004916e0");
extern _DWORD __cdecl header_line_option(int, int) __asm__("FUN_00418b25");
extern char home_frames_wanted __asm__("DAT_004be700");
extern int __cdecl reserve_register_option(int, char *Str) __asm__("FUN_00418893");
extern void set_word_4b59c4() __asm__("FUN_00491c33");
extern char opt_1e __asm__("DAT_004be65e");
extern char keep_output_flag __asm__("DAT_004a26ac");
extern char opt_35 __asm__("DAT_004be675");
extern char opt_14_copy __asm__("DAT_004b58b4");
extern char opt_14 __asm__("DAT_004be654");
extern char opt_15_copy __asm__("DAT_004b58b8");
extern char opt_15 __asm__("DAT_004be655");
extern int options_warning_mask __asm__("DAT_004b58bc");
extern int enabled_warning_classes __asm__("DAT_004b58c0");
extern int opt_04 __asm__("DAT_004be644");
extern __int16 opt_08 __asm__("DAT_004be648");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern char symbol_length_set __asm__("DAT_004a2768");
__int16 __cdecl read_options_file(char *FileName) __asm__("FUN_00418554");

__int16 __cdecl read_options_file(char *FileName)
{
  int a_option_text; // eax
  char *r_option_text; // eax
  char *upper_l_option_text; // eax
  char *upper_m_option_text; // eax
  __int16 result; // ax
  _BYTE *letter_cursor; // [esp+10h] [ebp-10h]
  char *option_strings; // [esp+14h] [ebp-Ch]
  size_t file_size; // [esp+18h] [ebp-8h]
  size_t strings_size; // [esp+18h] [ebp-8h]
  int target_spec; // [esp+1Ch] [ebp-4h]

  options_stream = ccm1q_open_output(FileName, str_read_binary_mode);
  file_size = stream_size(options_stream);
  /* Three string terminators and the final record marker follow the header. */
  if ( file_size == -1 || file_size < 0x80 + 4 )
  {
    report_fatal_error(str_bad_options_file);
    return 0;
  }
  strings_size = file_size - 128;
  option_strings = (char *)malloc_or_fatal(strings_size);
  if ( !read_fully((char *)&options_block, 0x80u, 1u, options_stream)
    || !read_fully(option_strings, 1u, strings_size, options_stream) )
  {
    report_fatal_error(str_bad_options_file);
    return 0;
  }
  close_stream_slot((int *)&options_stream);
  if ( opt_7c_magic != 322376978 )
  {
    report_fatal_error(str_bad_options_file);
    return 0;
  }
  ccm1q_options_end = option_strings + strings_size;
  option_cursor = (int)option_strings;
  output_file_name = next_option_string();
  listing_file_name = (char *)next_option_string();
  target_spec = next_option_string();
  output_file_given = output_file_name != 0;
  if ( target_spec )
    parse_target_spec(86, target_spec);
  else
    trgt_init(0, -1);
  while ( (const char *)option_cursor < ccm1q_options_end && *(_BYTE *)option_cursor )
  {
    letter_cursor = (_BYTE *)option_cursor++;
    switch ( *letter_cursor )
    {
      case 'L':
        upper_l_option_text = (char *)next_option_string();
        region_name_option(76, upper_l_option_text);
        break;
      case 'M':
        upper_m_option_text = (char *)next_option_string();
        if ( !upper_m_option_text )
        {
          report_fatal_error(str_bad_options_file);
          return 0;
        }
        read_memory_option(77, upper_m_option_text);
        break;
      case 'a':
        a_option_text = next_option_string();
        header_line_option(97, a_option_text);
        break;
      case 'l':
        home_frames_wanted = 1;
        next_option_string();
        break;
      case 'r':
        r_option_text = (char *)next_option_string();
        reserve_register_option(114, r_option_text);
        break;
      default:
        report_fatal_error(str_bad_options_file);
        return 0;
    }
  }
  if ( ccm1q_options_end - 1 != (const char *)option_cursor )
  {
    report_fatal_error(str_bad_options_file);
    return 0;
  }
  if ( opt_1e )
    set_word_4b59c4();
  keep_output_flag = opt_35;
  opt_14_copy = opt_14;
  opt_15_copy = opt_15;
  options_warning_mask = options_block;
  enabled_warning_classes = opt_04;
  result = opt_08;
  if ( opt_08 )
  {
    symbol_length_limit = opt_08;
    symbol_length_set = 1;
    result = opt_08;
    if ( (unsigned __int16)opt_08 >= 0xFFu )
      symbol_length_limit = 254;
  }
  return result;
}
