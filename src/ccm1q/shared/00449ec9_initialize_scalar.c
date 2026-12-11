/* 00449ec9 initialize_scalar (READ: a scalar's initializer (parse_initializer_element, decay_operand, convert_for_assignment): a constant as data (add_data_int; add_data_float for floating types), an address constant as its symbol text and offset (add_data_address), else 'invalid static initializer'; the node pool freed (vfree)) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int parse_initializer_element(void) __asm__("FUN_0044a58a");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *, SdsNodeCandidate *, int) __asm__("FUN_0042cd2e");
extern _DWORD __cdecl cxx_reference_to_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042fe27");
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int a3) __asm__("FUN_0040bcb5");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl cxx_record_const_value(SdsTypeHeaderCandidate *, unsigned int) __asm__("FUN_0042b2f0");
extern _DWORD __cdecl add_data_float(int, SdsDerivationEntryCandidate **, unsigned int) __asm__("FUN_00409fd3");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern SdsCompilerActionCandidate *__cdecl add_data_int(unsigned int a1, unsigned int a2, unsigned int a3) __asm__("FUN_00409f57");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_type_for_initialization[] __asm__("s_invalid_type_for_initialization_004a7350");
extern void *__cdecl cxx_emit_member_pointer_initializer(SdsNodeCandidate *value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0045d351");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char ccm1q_ref_004a7370[] __asm__("DAT_004a7370");
extern _BYTE *__cdecl ccm_symbol_text(int) __asm__("FUN_00454d09");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char ccm1q_ref_004a7374[] __asm__("DAT_004a7374");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_cannot_compute_initializer_at_co[] __asm__("s_Cannot_compute_initializer_at_co_004a7378");
extern char third_frame_used __asm__("DAT_004a2794");
extern char second_frame_used __asm__("DAT_004a2798");
extern int third_frame_register __asm__("DAT_004bc76c");
extern int second_frame_register __asm__("DAT_004bc7fc");
extern char str_invalid_static_initializer[] __asm__("s_invalid_static_initializer_004a72f8");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
extern int initializer_aggregate __asm__("DAT_004bdc38");
extern int __cdecl check_const_assignments(int a1) __asm__("FUN_00406bf0");
extern void __cdecl cxx_queue_static_initialization(SdsTypeHeaderCandidate *, SdsNodeCandidate *) __asm__("FUN_0042cc1f");
extern _DWORD __cdecl add_data_pad(int, unsigned int) __asm__("FUN_0040a059");
void __cdecl initialize_scalar(SdsTypeHeaderCandidate *declared_type) __asm__("FUN_00449ec9");

void __cdecl initialize_scalar(SdsTypeHeaderCandidate *declared_type)
{
  const char *symbol_text; // eax
  char *text_end; // eax
  int type_class; // eax
  unsigned int offset_word; // [esp-8h] [ebp-160h]
  int base_case; // [esp+Ch] [ebp-14Ch]
  unsigned int size_bytes; // [esp+1Ch] [ebp-13Ch]
  SdsDerivationEntryCandidate *frame_operand; // [esp+20h] [ebp-138h]
  SdsNodeCandidate *node_mark; // [esp+24h] [ebp-134h] BYREF
  SdsNodeCandidate *value_node; // [esp+28h] [ebp-130h]
  SdsTypeHeaderCandidate type_header; // [esp+2Ch] [ebp-12Ch] BYREF
  SdsTypeHeaderCandidate *value_header; // [esp+34h] [ebp-124h]
  char address_text[288]; // [esp+38h] [ebp-120h] BYREF

  size_bytes = backend_type_size_bytes(declared_type);
  node_allocate(&node_mark);
  value_node = (SdsNodeCandidate *)parse_initializer_element();
  copy_words8(&type_header, declared_type);
  if ( derivation_has_kind8(declared_type) )
  {
    value_node = (SdsNodeCandidate *)cxx_initialize_reference(declared_type, value_node, -1);
    cxx_reference_to_pointer_type(&type_header, &type_header);
  }
  else
  {
    value_node = (SdsNodeCandidate *)decay_operand(value_node);
  }
  value_node = convert_for_assignment(&type_header, value_node, 0);
  if ( !value_node )
    goto LABEL_47;
  value_header = &value_node->type_header;
  if ( value_node->opcode == 8 && (*(_WORD *)&value_header[1].kind_qualifiers & 8) == 0 )
  {
    base_case = type_base_code(&type_header) - 2;
    switch ( base_case )
    {
      case 0:
      case 1:
      case 2:
      case 3:
      case 7:
        if ( !opt_50_dialect
          || !ccm_qualifier_test(&type_header, 0x40u, 1u)
          || !cxx_record_const_value(&type_header, (unsigned int)value_header[3].derivation_table) )
        {
          goto LABEL_12;
        }
        break;
      case 4:
      case 5:
      case 6:
        add_data_float(initializer_space_kind, &value_header[3].derivation_table, size_bytes);
        break;
      case 254:
LABEL_12:
        if ( derivation_has_kind16(&type_header) )
          goto LABEL_13;
        add_data_int(initializer_space_kind, (unsigned int)value_header[3].derivation_table, size_bytes);
        break;
      default:
        ccm_raw_template_message(str_invalid_type_for_initialization);
        break;
    }
    goto LABEL_47;
  }
  if ( LOBYTE(value_header[1].derivation_index) == 12 )
  {
LABEL_19:
    if ( derivation_has_kind16(&type_header) )
    {
LABEL_13:
      cxx_emit_member_pointer_initializer(value_node, &type_header);
    }
    else
    {
      lib_strcpy(address_text, ccm1q_ref_004a7370);
      symbol_text = ccm_symbol_text((int)value_header[3].derivation_table);
      lib_strcat(address_text, symbol_text);
      if ( *(int *)&value_header[4].kind_qualifiers > 0 )
        lib_strcat(address_text, ccm1q_ref_004a7374);
      if ( *(_DWORD *)&value_header[4].kind_qualifiers )
      {
        offset_word = *(_DWORD *)&value_header[4].kind_qualifiers;
        text_end = lib_strchr(address_text, 0);
        format_number(text_end, offset_word, 1);
      }
      type_class = backend_type_class(value_header);
      add_data_address(initializer_space_kind, size_bytes, type_class, address_text);
    }
    goto LABEL_47;
  }
  if ( !opt_50_dialect )
  {
    if ( LOBYTE(value_header[1].derivation_index) == 13
      || (third_frame_used || second_frame_used)
      && LOBYTE(value_header[1].derivation_index) == 72
      && (frame_operand = value_header[3].derivation_table, BYTE2(frame_operand[1].kind_or_flags) == 10)
      && (third_frame_used && frame_operand[3].polymorphic_payload == third_frame_register
       || second_frame_used && frame_operand[3].polymorphic_payload == second_frame_register)
      && (value_header = *(SdsTypeHeaderCandidate **)&value_header[4].kind_qualifiers,
          LOBYTE(value_header[1].derivation_index) == 12)
      || LOBYTE(value_header[1].derivation_index) == 25
      && (value_header = (SdsTypeHeaderCandidate *)value_header[3].derivation_table,
          LOBYTE(value_header[1].derivation_index) == 12) )
    {
      report_message_0x12(str_cannot_compute_initializer_at_co);
      goto LABEL_19;
    }
    ccm_raw_template_message(str_invalid_static_initializer);
LABEL_47:
    if ( !opt_50_dialect || !initializer_aggregate )
      vfree((char *)node_pool, (unsigned int)node_mark);
    return;
  }
  value_node = (SdsNodeCandidate *)check_const_assignments((int)value_node);
  if ( derivation_has_kind16(&type_header) && value_node->opcode == 25 && *(_BYTE *)(value_node->value_or_left_1c + 10) == 12 )
  {
    cxx_emit_member_pointer_initializer(value_node, &type_header);
    return;
  }
  cxx_queue_static_initialization(&type_header, value_node);
  if ( initializer_space_kind != 3 )
    add_data_pad(initializer_space_kind, size_bytes);
}
