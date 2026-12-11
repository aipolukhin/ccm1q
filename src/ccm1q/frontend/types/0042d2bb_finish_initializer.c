/* 0042d2bb finish_initializer (READ: a pending aggregate initializer (DAT_004bdc38) finished: its data emitted or its assignments added) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int initializer_aggregate __asm__("DAT_004bdc38");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern int home_frames_off __asm__("DAT_004be754");
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *) __asm__("FUN_0043208d");
extern int initializer_pending_count __asm__("DAT_004bd624");
extern int ccm1q_ref_004bdc34 __asm__("DAT_004bdc34");
extern SdsNodeCandidate *__cdecl cxx_make_static_initializer_guard(SdsNominalRecordCandidate *) __asm__("FUN_0042c318");
extern int initializer_symbol __asm__("DAT_004bd630");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern void __cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
void finish_initializer() __asm__("FUN_0042d2bb");

void finish_initializer()
{
  unsigned int alignment; // eax
  SdsNodeCandidate *zero_constant; // eax
  SdsNodeCandidate *negated_flag; // eax
  SdsNodeCandidate *guarded_value; // eax
  unsigned int size_bytes; // [esp-8h] [ebp-34h]
  SdsNodeCandidate *converted_chain; // [esp-8h] [ebp-34h]
  char *data_name; // [esp-4h] [ebp-30h]
  SdsNodeCandidate *converted_zero; // [esp-4h] [ebp-30h]
  int *chunk; // [esp+Ch] [ebp-20h]
  SdsNodeCandidate *flag_value; // [esp+10h] [ebp-1Ch]
  int entry_index; // [esp+14h] [ebp-18h]
  SdsNodeCandidate *chain; // [esp+18h] [ebp-14h]
  _DWORD *chunk_head; // [esp+1Ch] [ebp-10h]
  SdsTypeHeaderCandidate aggregate_type; // [esp+20h] [ebp-Ch] BYREF
  int guarded; // [esp+28h] [ebp-4h]

  if ( initializer_aggregate )
  {
    copy_words8(&aggregate_type, (_DWORD *)(initializer_aggregate + 24));
    if ( home_frames_off )
    {
      statement_kinds_seen |= 0x80u;
    }
    else
    {
      data_name = gensym(*(_DWORD *)(initializer_aggregate + 12));
      size_bytes = backend_type_size_bytes(&aggregate_type);
      alignment = type_alignment(&aggregate_type);
      add_data_space(3u, 0, alignment, size_bytes, data_name);
    }
    initializer_aggregate = 0;
  }
  if ( initializer_pending_count )
  {
    chunk = (int *)reverse_symbol_list_blocks((SdsNameListBlock *)initializer_pending_count);
    guarded = 0;
    ccm1q_ref_004bdc34 = 0;
    if ( *(_BYTE *)(initializer_symbol + 48) )
    {
      guarded = 1;
      chain = (SdsNodeCandidate *)cxx_make_static_initializer_guard((SdsNominalRecordCandidate *)initializer_symbol);
    }
    do
    {
      chunk_head = chunk;
      for ( entry_index = 0; *((__int16 *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( guarded )
          chain = ccm1q_construct_49_50(49, chain, (SdsNodeCandidate *)chunk[entry_index + 2]);
        else
          add_or_note_expression(chunk[entry_index + 2]);
      }
      chunk = (int *)*chunk;
    }
    while ( *chunk_head );
    if ( guarded )
    {
      flag_value = make_symbol_value((SdsDerivationEntryCandidate *)ccm1q_ref_004bdc34, (SdsTypeHeaderCandidate *)(ccm1q_ref_004bdc34 + 24), 0);
      aggregate_type.kind_qualifiers = 1;
      aggregate_type.derivation_count = 0;
      zero_constant = make_int_constant(0);
      converted_zero = backend_convert_expression_type(zero_constant, &aggregate_type);
      converted_chain = backend_convert_expression_type(chain, &aggregate_type);
      negated_flag = make_logical_not(flag_value);
      guarded_value = make_conditional(negated_flag, converted_chain, converted_zero);
      add_or_note_expression((int)guarded_value);
    }
  }
}
