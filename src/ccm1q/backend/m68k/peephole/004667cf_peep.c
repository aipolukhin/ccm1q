/* 004667cf peep (BINARY_PREFIX: strings peep - ...) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *region_directive __asm__("PTR_s_REGION_004ae7c8");
extern int peep_reset(void) __asm__("FUN_00481f10");
extern char *section_names __asm__("DAT_004be5e0");
extern char peep_pending_label __asm__("DAT_004b89a8");
extern char peep_pending_text __asm__("DAT_004b88a8");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern char peep_input_line[256] __asm__("DAT_004b8aa8");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_peep_comment_start[] __asm__("s_peep:_comment_start_004ab8fc");
extern char str_peep_comment_end[] __asm__("s_peep:_comment_end_004ab914");
extern char str_peep_compiler_comments[] __asm__("s_peep:_compiler_comments_004ab92c");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char str_compiler_comment_line[] __asm__("DAT_004ab928");
extern char str_compiler_comment_end[] __asm__("DAT_004ab910");
extern char str_compiler_comment_start[] __asm__("DAT_004ab8f8");
extern int peep_flush_pending_label(void) __asm__("FUN_00466f53");
extern int __cdecl peeplab(char *Source, size_t Count) __asm__("FUN_00481f2c");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fgetc(FILE *Stream) __asm__("_fgetc");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern _DWORD __cdecl peep_subst_registers(char *) __asm__("FUN_00466fd7");
extern char str_peeper[] __asm__("s_peeper_004ab944");
extern int __cdecl lib_filbuf(FILE *File) __asm__("__filbuf");
extern int __cdecl peepcmts(char *Source) __asm__("FUN_004826fc");
extern _DWORD __cdecl peepcmtc(char) __asm__("FUN_00482891");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_empty[4] __asm__("DAT_004ab94c");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char shift_registers __asm__("DAT_004bd6a0");
extern int __cdecl peepins(char *Source, char *Str1) __asm__("FUN_00482a3a");
extern char *__cdecl lib_fgets(char *Buffer, int MaxCount, FILE *Stream) __asm__("_fgets");
extern int peep_flush_pending_text(void) __asm__("FUN_00466f95");
extern int peep_finish() __asm__("FUN_00483484");
int __cdecl peep(FILE *assembly_input) __asm__("FUN_004667cf");

int __cdecl peep(FILE *assembly_input)
{
  char *flushed_char; // [esp+Ch] [ebp-30h]
  char label_not_held; // [esp+10h] [ebp-2Ch]
  char *code_section_name; // [esp+14h] [ebp-28h]
  size_t code_section_name_length; // [esp+18h] [ebp-24h]
  size_t region_directive_length; // [esp+1Ch] [ebp-20h]
  int raw_line_open; // [esp+20h] [ebp-1Ch]
  int first_char; // [esp+24h] [ebp-18h]
  int discarded_char; // [esp+24h] [ebp-18h]
  int comment_char; // [esp+24h] [ebp-18h]
  int raw_char; // [esp+24h] [ebp-18h]
  int label_char; // [esp+24h] [ebp-18h]
  int after_label_char; // [esp+24h] [ebp-18h]
  BOOL line_complete; // [esp+28h] [ebp-14h]
  char in_compiler_comment; // [esp+2Ch] [ebp-10h]
  char *pending_label_end; // [esp+30h] [ebp-Ch]
  BOOL in_code_section; // [esp+34h] [ebp-8h]
  char *scan_cursor; // [esp+38h] [ebp-4h]
  char *copy_cursor; // [esp+38h] [ebp-4h]
  char *comment_end_cursor; // [esp+38h] [ebp-4h]
  char *instruction_text; // [esp+38h] [ebp-4h]

  region_directive_length = lib_strlen(region_directive);
  in_code_section = 1;
  raw_line_open = 0;
  in_compiler_comment = 0;
  peep_reset();
  code_section_name = section_names;
  code_section_name_length = lib_strlen(section_names);
  peep_pending_label = 0;
  peep_pending_text = 0;
  while ( lib_fgets(peep_input_line, 256, assembly_input) )
  {
    if ( (unsigned int)++poll_break_counter >= 5 )
      poll_break();
    scan_cursor = peep_input_line;
    if ( peep_input_line[0] != 10 )
    {
      line_complete = peep_input_line[lib_strlen(peep_input_line) - 1] == 10;
      if ( peep_input_line[0] == 46 )
      {
        if ( !lib_strncmp(peep_input_line, str_compiler_comment_start, 3u) )
        {
          if ( in_compiler_comment )
            ccm_template_error(str_peep_comment_start);
          in_compiler_comment = 1;
        }
        else if ( !lib_strncmp(peep_input_line, str_compiler_comment_end, 3u) )
        {
          if ( !in_compiler_comment )
            ccm_template_error(str_peep_comment_end);
          in_compiler_comment = 0;
        }
        else if ( lib_strncmp(peep_input_line, str_compiler_comment_line, 2u) )
        {
          ccm_template_error(str_peep_compiler_comments);
        }
      }
      else if ( !in_compiler_comment )
      {
        if ( peep_input_line[0] == 33 )
        {
          peep_flush_pending_label();
          peeplab(nullptr, 0);
          raw_line_open = 1;
          copy_cursor = &peep_input_line[1];
LABEL_58:
          while ( *copy_cursor && *copy_cursor != 10 )
          {
            if ( --asm_output->_cnt < 0 )
            {
              flushed_char = copy_cursor++;
              lib_flsbuf(*flushed_char, asm_output);
            }
            else
            {
              *asm_output->_ptr++ = *copy_cursor++;
            }
          }
          if ( !*copy_cursor )
          {
            while ( 1 )
            {
              raw_char = lib_fgetc(assembly_input);
              if ( raw_char == -1 || raw_char == 10 )
                break;
              if ( --asm_output->_cnt < 0 )
                lib_flsbuf(raw_char, asm_output);
              else
                *asm_output->_ptr++ = raw_char;
            }
          }
          if ( !raw_line_open )
          {
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf(10, asm_output);
            else
              *asm_output->_ptr++ = 10;
          }
          check_output_stream((int)asm_output);
        }
        else if ( peep_input_line[0] == 61 )
        {
          if ( raw_line_open )
          {
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf(10, asm_output);
            else
              *asm_output->_ptr++ = 10;
            raw_line_open = 0;
          }
        }
        else
        {
          if ( peep_input_line[0] == 63 )
          {
            peep_input_line[0] = 9;
            peep_subst_registers(peep_input_line);
          }
          if ( raw_line_open )
          {
            if ( peep_input_line[0] == 59 )
              peep_pending_text = 0;
            else
              ccm_template_error(str_peeper);
          }
          do
          {
            do
              first_char = *scan_cursor++;
            while ( first_char == 32 );
          }
          while ( first_char == 9 );
          if ( first_char == 59 )
          {
            if ( raw_line_open )
            {
              if ( !line_complete )
              {
                do
                {
                  if ( --assembly_input->_cnt < 0 )
                    discarded_char = lib_filbuf(assembly_input);
                  else
                    discarded_char = *(unsigned __int8 *)assembly_input->_ptr++;
                }
                while ( discarded_char != -1 && discarded_char != 10 );
              }
            }
            else
            {
              if ( !peepcmts(peep_input_line) )
                goto LABEL_57;
              for ( comment_end_cursor = peep_input_line; *comment_end_cursor && *comment_end_cursor != 10; ++comment_end_cursor )
                ;
              if ( !*comment_end_cursor )
              {
                while ( 1 )
                {
                  comment_char = lib_fgetc(assembly_input);
                  if ( comment_char == -1 || comment_char == 10 )
                    break;
                  peepcmtc(comment_char);
                }
                peepcmtc(10);
              }
            }
          }
          else
          {
            instruction_text = scan_cursor - 1;
            if ( instruction_text == peep_input_line )
            {
              peep_flush_pending_label();
              if ( !in_code_section )
                goto LABEL_57;
              do
                label_char = *instruction_text++;
              while ( label_char != 32 && label_char != 9 && label_char != 10 );
              label_not_held = peeplab(peep_input_line, instruction_text - peep_input_line - 1);
              if ( label_char != 10 )
              {
                do
                {
                  do
                    after_label_char = *instruction_text++;
                  while ( after_label_char == 32 );
                }
                while ( after_label_char == 9 );
                --instruction_text;
                goto LABEL_96;
              }
              if ( label_not_held )
                lib_strcpy(&peep_pending_label, peep_input_line);
            }
            else
            {
              if ( !lib_strncmp(instruction_text - 1, region_directive, region_directive_length) )
              {
                peep_flush_pending_label();
                peeplab(str_empty, 0);
                in_code_section = !lib_strncmp(&instruction_text[region_directive_length - 1], code_section_name, code_section_name_length) && instruction_text[code_section_name_length - 1 + region_directive_length] == 10;
                goto LABEL_57;
              }
              if ( !in_code_section )
              {
                peep_flush_pending_label();
LABEL_57:
                copy_cursor = peep_input_line;
                goto LABEL_58;
              }
              if ( peep_pending_label )
              {
                pending_label_end = lib_strchr(&peep_pending_label, 10);
                lib_strcpy(pending_label_end, peep_input_line);
                lib_strcpy(peep_input_line, &peep_pending_label);
                peep_pending_label = 0;
                instruction_text += pending_label_end - &peep_pending_label;
              }
LABEL_96:
              if ( !line_complete )
              {
                peeplab(nullptr, 0);
                goto LABEL_57;
              }
              if ( shift_registers )
                peep_subst_registers(instruction_text);
              peepins(peep_input_line, instruction_text);
            }
          }
        }
      }
    }
  }
  if ( raw_line_open )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  peep_flush_pending_label();
  peep_flush_pending_text();
  return peep_finish();
}
