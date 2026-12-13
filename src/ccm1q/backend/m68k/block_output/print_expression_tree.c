#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char expression_open_parenthesis[];
extern char *__cdecl rule_kind_name(int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char ccm1q_ref_text_s_0[];
extern char expression_close_parenthesis[];
extern char conditional_open_parenthesis[];
extern char conditional_then_separator[];
extern char conditional_else_separator[];
extern char conditional_close_parenthesis[];
extern unsigned int __cdecl operator_name(unsigned int, unsigned int, unsigned int);
extern char ccm1q_ref_text_s_1[];
extern char str_enone[];
extern char str_econd[];
extern char *branch_condition_names;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char *__cdecl constant_text(char *Buffer, SdsTypeHeader *type_header, int);
extern char ccm1q_ref_text_s_2[];
extern char str_ereg_unchosen[];
extern char *__cdecl ccm_register_text(unsigned char);
extern char ccm1q_ref_text_pc[];
extern unsigned char *__cdecl ccm_symbol_text(int);
extern char ccm1q_ref_text_ld_0[];
extern char ccm1q_ref_text_estk[];
extern int __cdecl hex_byte_text(char *Buffer, int);
void __cdecl print_expression_tree(FILE *Stream, int node);

void __cdecl print_expression_tree(FILE *Stream, int node)
{
  char *rule_text;
  const char *operator_text;
  char *register_text;
  const char *symbol_text;
  const char *byte_text;
  char Buffer[32];

  if ( node )
  {
    if ( (backend_opcode_class_flags[*(char *)(node + 10)] & EXPR_CLASS_BINARY) != 0 )
    {
      lib_fputs(expression_open_parenthesis, Stream);
      print_expression_tree(Stream, *(unsigned int *)(node + 28));
      rule_text = rule_kind_name(*(char *)(node + 10));
      lib_fprintf(Stream, ccm1q_ref_text_s_0, rule_text);
      print_expression_tree(Stream, *(unsigned int *)(node + 32));
      lib_fputs(expression_close_parenthesis, Stream);
    }
    else if ( *(unsigned char *)(node + 10) == 96 || *(unsigned char *)(node + 10) == 97 )
    {
      lib_fputs(conditional_open_parenthesis, Stream);
      print_expression_tree(Stream, *(unsigned int *)(node + 28));
      lib_fputs(conditional_then_separator, Stream);
      print_expression_tree(Stream, *(unsigned int *)(node + 32));
      lib_fputs(conditional_else_separator, Stream);
      print_expression_tree(Stream, *(unsigned int *)(node + 36));
      lib_fputs(conditional_close_parenthesis, Stream);
    }
    else if ( (backend_opcode_class_flags[*(char *)(node + 10)] & EXPR_CLASS_UNARY) != 0 )
    {
      operator_text = (const char *)operator_name(*(char *)(node + 10), *(unsigned short *)(node + 8), *(unsigned int *)(node + 36));
      lib_fprintf(Stream, ccm1q_ref_text_s_1, operator_text);
      print_expression_tree(Stream, *(unsigned int *)(node + 28));
    }
    else
    {
      switch ( *(unsigned char *)(node + 10) )
      {
        case 4:
          lib_fputs(str_enone, Stream);
          break;
        case 5:
          lib_fputs(str_econd, Stream);
          if ( *(unsigned int *)(node + 28) )
          {
            lib_fputs((&branch_condition_names)[*(unsigned int *)(node + 28)], Stream);
          }
          else if ( --Stream->_cnt < 0 )
          {
            lib_flsbuf(48, Stream);
          }
          else
          {
            *Stream->_ptr++ = 48;
          }
          break;
        case 8:
          constant_text(Buffer, (SdsTypeHeader *)node, 0);
          lib_fputs(Buffer, Stream);
          break;
        case 9:
          lib_fprintf(Stream, ccm1q_ref_text_s_2, (const char *)(*(unsigned int *)(node + 28) + 48));
          break;
        case 0xA:
          if ( *(unsigned int *)(node + 28) == -1 )
          {
            lib_fputs(str_ereg_unchosen, Stream);
          }
          else
          {
            register_text = ccm_register_text(*(unsigned int *)(node + 28));
            lib_fputs(register_text, Stream);
          }
          break;
        case 0xC:
          goto print_symbol_with_offset;
        case 0xD:
          lib_fputs(ccm1q_ref_text_pc, Stream);
print_symbol_with_offset:
          if ( --Stream->_cnt < 0 )
            lib_flsbuf(95, Stream);
          else
            *Stream->_ptr++ = 95;
          symbol_text = ccm_symbol_text(*(unsigned int *)(node + 28));
          lib_fputs(symbol_text, Stream);
          if ( *(int *)(node + 32) >= 0 )
          {
            if ( --Stream->_cnt < 0 )
              lib_flsbuf(43, Stream);
            else
              *Stream->_ptr++ = 43;
          }
          lib_fprintf(Stream, ccm1q_ref_text_ld_0, *(unsigned int *)(node + 32));
          break;
        case 0xE:
          lib_fputs(ccm1q_ref_text_estk, Stream);
          break;
        default:
          byte_text = (const char *)hex_byte_text(Buffer, *(char *)(node + 10));
          lib_fputs(byte_text, Stream);
          break;
      }
    }
  }
}
