/* 00471413 print_expression_tree (READ: infix dump of an expression tree: "( L op R )", "( c ) ? ( a ) : ( b )", "op(" operand, leaf texts) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004ad088[] __asm__("DAT_004ad088");
extern char *__cdecl rule_kind_name(int) __asm__("FUN_0047184d");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char ccm1q_ref_004ad08c[] __asm__("DAT_004ad08c");
extern char ccm1q_ref_004ad094[] __asm__("DAT_004ad094");
extern char ccm1q_ref_004ad098[] __asm__("DAT_004ad098");
extern char str_empty_004ad09c[] __asm__("s_)_?_(_004ad09c");
extern char str_empty_004ad0a4[] __asm__("s_)_:_(_004ad0a4");
extern char ccm1q_ref_004ad0ac[] __asm__("DAT_004ad0ac");
extern _DWORD __cdecl operator_name(_DWORD, _DWORD, _DWORD) __asm__("FUN_00471a88");
extern char ccm1q_ref_004ad0b0[] __asm__("DAT_004ad0b0");
extern char str_enone[] __asm__("s_ENONE_004ad0b4");
extern char str_econd[] __asm__("s_ECOND:_004ad0c4");
extern char *branch_condition_names __asm__("PTR_DAT_004abfe0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char *__cdecl constant_text(char *Buffer, SdsTypeHeaderCandidate *type_header, int a3) __asm__("FUN_00471302");
extern char ccm1q_ref_004ad0dc[] __asm__("DAT_004ad0dc");
extern char str_ereg_unchosen[] __asm__("s_EREG:unchosen_004ad0cc");
extern char *__cdecl ccm_register_text(unsigned __int8 a1) __asm__("FUN_00466793");
extern char ccm1q_ref_004ad0e4[] __asm__("DAT_004ad0e4");
extern _BYTE *__cdecl ccm_symbol_text(int a1) __asm__("FUN_00454d09");
extern char ccm1q_ref_004ad0ec[] __asm__("DAT_004ad0ec");
extern char ccm1q_ref_004ad0bc[] __asm__("DAT_004ad0bc");
extern int __cdecl hex_byte_text(char *Buffer, int) __asm__("FUN_00471825");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl print_expression_tree(FILE *Stream, int node) __asm__("FUN_00471413");

void __cdecl print_expression_tree(FILE *Stream, int node)
{
  char *rule_text; // eax
  const char *operator_text; // eax
  char *register_text; // eax
  const char *symbol_text; // eax
  const char *byte_text; // eax
  char Buffer[32]; // [esp+14h] [ebp-20h] BYREF

  if ( node )
  {
    if ( (backend_opcode_class_flags[*(char *)(node + 10)] & 0x40) != 0 )
    {
      lib_fputs(ccm1q_ref_004ad088, Stream);
      print_expression_tree(Stream, *(_DWORD *)(node + 28));
      rule_text = rule_kind_name(*(char *)(node + 10));
      lib_fprintf(Stream, ccm1q_ref_004ad08c, rule_text);
      print_expression_tree(Stream, *(_DWORD *)(node + 32));
      lib_fputs(ccm1q_ref_004ad094, Stream);
    }
    else if ( *(_BYTE *)(node + 10) == 96 || *(_BYTE *)(node + 10) == 97 )
    {
      lib_fputs(ccm1q_ref_004ad098, Stream);
      print_expression_tree(Stream, *(_DWORD *)(node + 28));
      lib_fputs(str_empty_004ad09c, Stream);
      print_expression_tree(Stream, *(_DWORD *)(node + 32));
      lib_fputs(str_empty_004ad0a4, Stream);
      print_expression_tree(Stream, *(_DWORD *)(node + 36));
      lib_fputs(ccm1q_ref_004ad0ac, Stream);
    }
    else if ( (backend_opcode_class_flags[*(char *)(node + 10)] & 0x20) != 0 )
    {
      operator_text = (const char *)operator_name(*(char *)(node + 10), *(unsigned __int16 *)(node + 8), *(_DWORD *)(node + 36));
      lib_fprintf(Stream, ccm1q_ref_004ad0b0, operator_text);
      print_expression_tree(Stream, *(_DWORD *)(node + 28));
    }
    else
    {
      switch ( *(_BYTE *)(node + 10) )
      {
        case 4:
          lib_fputs(str_enone, Stream);
          break;
        case 5:
          lib_fputs(str_econd, Stream);
          if ( *(_DWORD *)(node + 28) )
          {
            lib_fputs((&branch_condition_names)[*(_DWORD *)(node + 28)], Stream);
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
          constant_text(Buffer, (SdsTypeHeaderCandidate *)node, 0);
          lib_fputs(Buffer, Stream);
          break;
        case 9:
          lib_fprintf(Stream, ccm1q_ref_004ad0dc, (const char *)(*(_DWORD *)(node + 28) + 48));
          break;
        case 0xA:
          if ( *(_DWORD *)(node + 28) == -1 )
          {
            lib_fputs(str_ereg_unchosen, Stream);
          }
          else
          {
            register_text = ccm_register_text(*(_DWORD *)(node + 28));
            lib_fputs(register_text, Stream);
          }
          break;
        case 0xC:
          goto LABEL_23;
        case 0xD:
          lib_fputs(ccm1q_ref_004ad0e4, Stream);
LABEL_23:
          if ( --Stream->_cnt < 0 )
            lib_flsbuf(95, Stream);
          else
            *Stream->_ptr++ = 95;
          symbol_text = ccm_symbol_text(*(_DWORD *)(node + 28));
          lib_fputs(symbol_text, Stream);
          if ( *(int *)(node + 32) >= 0 )
          {
            if ( --Stream->_cnt < 0 )
              lib_flsbuf(43, Stream);
            else
              *Stream->_ptr++ = 43;
          }
          lib_fprintf(Stream, ccm1q_ref_004ad0ec, *(_DWORD *)(node + 32));
          break;
        case 0xE:
          lib_fputs(ccm1q_ref_004ad0bc, Stream);
          break;
        default:
          byte_text = (const char *)hex_byte_text(Buffer, *(char *)(node + 10));
          lib_fputs(byte_text, Stream);
          break;
      }
    }
  }
}
