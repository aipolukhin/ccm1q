/* 004805d8 cxx_rebind_initializer_symbols (READ: IDA. Retargets symbol leaves in queued initializer or destructor expressions before emission.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int current_block_scope __asm__("DAT_004be878");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl cxx_rebind_initializer_symbols(SdsNodeCandidate *expression) __asm__("FUN_004805d8");

void __cdecl cxx_rebind_initializer_symbols(SdsNodeCandidate *expression)
{
  int symbol_address;
  _DWORD *replacement_words;
  int node_opcode;
  int replacement_symbol;

  if ( expression )
  {
    node_opcode = (signed char)expression->opcode;
    if ( (backend_opcode_class_flags[node_opcode] & 0x10) != 0 )
    {
      if ( node_opcode == 9 )
      {
        symbol_address = expression->value_or_left_1c;
        if ( (*(_DWORD *)(symbol_address + 8) & 0x100) != 0 )
        {
          for ( replacement_symbol = (int)current_function_symbol; replacement_symbol && lib_strcmp((const char *)(replacement_symbol + 48), (const char *)(symbol_address + 48)); replacement_symbol = *(_DWORD *)replacement_symbol )
            ;
          if ( !replacement_symbol )
          {
            ccm_create_internal_symbol(&replacement_symbol, (char *)(symbol_address + 48), 96, 0);
            replacement_words = (_DWORD *)replacement_symbol;
            *(_DWORD *)(replacement_symbol + 8) = 330;
            replacement_words[2] |= *(_DWORD *)(symbol_address + 8) & 0x400400;
            copy_words8(replacement_words + 6, (const _DWORD *)(symbol_address + 24));
            replacement_words[11] = current_block_scope;
          }
          expression->value_or_left_1c = replacement_symbol;
        }
      }
    }
    else
    {
      cxx_rebind_initializer_symbols((SdsNodeCandidate *)expression->value_or_left_1c);
      if ( (backend_opcode_class_flags[node_opcode] & 0x20) == 0 )
        cxx_rebind_initializer_symbols((SdsNodeCandidate *)expression->value_hi_or_right_20);
      if ( node_opcode == 96 || node_opcode == 97 )
        cxx_rebind_initializer_symbols((SdsNodeCandidate *)expression->flags_or_third_24);
    }
  }
}
