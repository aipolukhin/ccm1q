#include "compiler_abi.h"
#include "driver_regions.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern char *region_directive;
extern int peep_reset(void);
extern char peep_pending_label;
extern char peep_pending_text;
extern int poll_break();
extern int poll_break_counter;
extern char peep_input_line[256];
extern int __cdecl ccm_template_error(char *Source);
extern char str_peep_comment_start[];
extern char str_peep_comment_end[];
extern char str_peep_compiler_comments[];
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char str_compiler_comment_line[];
extern char str_compiler_comment_end[];
extern char str_compiler_comment_start[];
extern int peep_flush_pending_label(void);
extern int __cdecl peeplab(char *Source, size_t Count);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl lib_fgetc(FILE *Stream);
extern int __cdecl check_output_stream(int);
extern unsigned int __cdecl peep_subst_registers(char *);
extern char str_peeper[];
extern int __cdecl lib_filbuf(FILE *File);
extern int __cdecl peepcmts(char *Source);
extern unsigned int __cdecl peepcmtc(char);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_empty[4];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char shift_registers;
extern int __cdecl peepins(char *Source, char *Str1);
extern char *__cdecl lib_fgets(char *Buffer, int MaxCount, FILE *Stream);
extern int peep_flush_pending_text(void);
extern int peep_finish();
int __cdecl peep(FILE *assembly_input);

int __cdecl peep(FILE *assembly_input)
{
  char *flushed_char;
  char label_not_held;
  const char *code_section_name;
  size_t code_section_name_length;
  size_t region_directive_length;
  int raw_line_open;
  int first_char;
  int discarded_char;
  int comment_char;
  int raw_char;
  int label_char;
  int after_label_char;
  int line_complete;
  char in_compiler_comment;
  char *pending_label_end;
  int in_code_section;
  char *scan_cursor;
  char *copy_cursor;
  char *comment_end_cursor;
  char *instruction_text;

  region_directive_length = lib_strlen(region_directive);
  in_code_section = 1;
  raw_line_open = 0;
  in_compiler_comment = 0;
  peep_reset();
  code_section_name = section_names[0];
  code_section_name_length = lib_strlen(code_section_name);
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
          peeplab(0, 0);
          raw_line_open = 1;
          copy_cursor = &peep_input_line[1];
copy_line_text:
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
                    discarded_char = *(unsigned char *)assembly_input->_ptr++;
                }
                while ( discarded_char != -1 && discarded_char != 10 );
              }
            }
            else
            {
              if ( !peepcmts(peep_input_line) )
                goto copy_unoptimized_input_line;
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
                goto copy_unoptimized_input_line;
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
                goto flush_partial_instruction;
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
                goto copy_unoptimized_input_line;
              }
              if ( !in_code_section )
              {
                peep_flush_pending_label();
copy_unoptimized_input_line:
                copy_cursor = peep_input_line;
                goto copy_line_text;
              }
              if ( peep_pending_label )
              {
                pending_label_end = lib_strchr(&peep_pending_label, 10);
                lib_strcpy(pending_label_end, peep_input_line);
                lib_strcpy(peep_input_line, &peep_pending_label);
                peep_pending_label = 0;
                instruction_text += pending_label_end - &peep_pending_label;
              }
flush_partial_instruction:
              if ( !line_complete )
              {
                peeplab(0, 0);
                goto copy_unoptimized_input_line;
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
