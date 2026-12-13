#include "compiler_abi.h"
#include "compiler_operators.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char expression_open_parenthesis[];
char *rule_kind_name(int);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char binary_operator_format[];
extern char expression_close_parenthesis[];
extern char conditional_open_parenthesis[];
extern char conditional_then_separator[];
extern char conditional_else_separator[];
extern char conditional_close_parenthesis[];
unsigned int operator_name(unsigned int, unsigned int, unsigned int);
extern char unary_operator_format[];
extern char str_enone[];
extern char str_econd[];
extern char *branch_condition_names;
int lib_flsbuf(int Ch, FILE *File);
char *constant_text(char *Buffer, SdsTypeHeader *type_header, int);
extern char expression_variable_format[];
extern char str_ereg_unchosen[];
char *ccm_register_text(unsigned char);
extern char pc_relative_operand_prefix[];
unsigned char *ccm_symbol_text(int);
extern char symbol_addend_format[];
extern char stack_value_text[];
int hex_byte_text(char *Buffer, int);
void print_expression_tree(FILE *Stream, int node)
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
      lib_fprintf(Stream, binary_operator_format, rule_text);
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
      lib_fprintf(Stream, unary_operator_format, operator_text);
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
          lib_fprintf(Stream, expression_variable_format, (const char *)(*(unsigned int *)(node + 28) + 48));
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
          lib_fputs(pc_relative_operand_prefix, Stream);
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
          lib_fprintf(Stream, symbol_addend_format, *(unsigned int *)(node + 32));
          break;
        case 0xE:
          lib_fputs(stack_value_text, Stream);
          break;
        default:
          byte_text = (const char *)hex_byte_text(Buffer, *(char *)(node + 10));
          lib_fputs(byte_text, Stream);
          break;
      }
    }
  }
}
