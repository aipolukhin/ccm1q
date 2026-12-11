/* 004387f5 parse_declarator (READ: a declarator into derivation rows (8 bytes: kind, word): pointers with const/volatile (and C++ references and member pointers) kept as prefix rows, the name or a parenthesized declarator, then array (3, dimension) and function (2, descriptor) rows; the prefixes appended last) */
/* IDA 004387f5. The declarator scratch node tests bits 1 and 2 at +0x0b and accumulates token qualifiers in the
 * low byte at +0x18. These are parser uses of expression storage. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int next_token() __asm__("FUN_0041a750");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_in_declarator_not_followed_by_i_004a614c[] __asm__("s_~_in_declarator_not_followed_by_i_004a614c");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_abstract_declarator_contains[] __asm__("s_abstract_declarator_contains_'%s_004a6290");
extern char str_not_followed_by_identifier[] __asm__("s_::_not_followed_by_identifier_004a5288");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern int cxx_class_depth[] __asm__("DAT_004bcc30");
extern int __cdecl cxx_lookup_scope_name(void *, int *, int) __asm__("FUN_0042a0e1");
extern char str_identifier_not_followed_by[] __asm__("s_identifier_'%s'_not_followed_by_:_004a6178");
extern char str_specified_tmptr_single_but_tmp_004a61d8[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a61d8");
extern char str_specified_tmptr_single_but_tmp_004a6214[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a6214");
extern char str_specified_tmptr_multiple_but_t[] __asm__("s_specified_-Tmptr=multiple_but_-T_004a6250");
extern char opt_76 __asm__("DAT_004be6b6");
extern void __cdecl cxx_incomplete_member_pointer(SdsNominalRecordCandidate *owner) __asm__("FUN_0045bd42");
extern char str_type_declaration_nested_too_deep[] __asm__("s_type_declaration_nested_too_deep_004a6028");
extern char str_in_declarator_not_followed_by_i_004a61ac[] __asm__("s_~_in_declarator_not_followed_by_i_004a61ac");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern char str_operator_not_valid_in_this_decla[] __asm__("s_operator_not_valid_in_this_decla_004a62b4");
extern void __cdecl cxx_parse_operator_name(int *, SdsTypeHeaderCandidate *) __asm__("FUN_00463880");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern char cxx_operator_type __asm__("DAT_004bdbb0");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int unget_token() __asm__("FUN_0041a869");
extern int peek_token() __asm__("FUN_0041a8b7");
extern BOOL cxx_lookahead_member_pointer_declarator(void) __asm__("FUN_00432bb6");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int variable_dimension __asm__("DAT_004bdba8");
extern int __cdecl save_function_name(_DWORD *) __asm__("FUN_0043941c");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern SdsNodeCandidate *__cdecl parse_expression(int) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern char str_dimension_too_large[] __asm__("s_dimension_too_large_004a6344");
extern char str_dimension_must_be_positive_use_l[] __asm__("s_dimension_must_be_positive_(use_l_004a631c");
extern char str_dimension_must_be_integral_const[] __asm__("s_dimension_must_be_integral_const_004a62f8");
extern char str_dimension_must_be_integral[] __asm__("s_dimension_must_be_integral_004a62dc");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
extern int __cdecl restore_function_name(int) __asm__("FUN_004394bb");
extern SdsNominalRecordCandidate *__cdecl cxx_member_function_scope(const SdsDerivationEntryCandidate *, int) __asm__("FUN_004384da");
extern int __cdecl begin_parameter_scope(SdsNominalRecordCandidate *) __asm__("FUN_00437afd");
extern int cxx_constructor_initializer __asm__("DAT_004bdc10");
extern int cxx_paren_is_initializer(void) __asm__("FUN_00432955");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsFunctionDescriptorCandidate *__cdecl parse_parameter_list(char *diagnostic_context, SdsNominalRecordCandidate *) __asm__("FUN_004683b0");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern char str_old_style_function_definition_il[] __asm__("s_old-style_function_definition_il_004a6384");
extern char __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_old_style_function_definition_is[] __asm__("s_old-style_function_definition_is_004a6358");
extern char str_missing_identifier_in_declarator[] __asm__("s_missing_identifier_in_declarator_004a63b8");
void __cdecl parse_declarator(int derivation_rows, _DWORD *row_count, int row_capacity, int declarator_flags) __asm__("FUN_004387f5");

void __cdecl parse_declarator(int derivation_rows, _DWORD *row_count, int row_capacity, int declarator_flags)
{
  SdsNodeCandidate *dimension_expression; // eax
  int peeked_token_offset; // [esp+Ch] [ebp-DCh]
  SdsNodeCandidate *dimension_mark; // [esp+14h] [ebp-D4h] BYREF
  char member_pointer_mode; // [esp+18h] [ebp-D0h]
  SdsNominalRecordCandidate *saved_class; // [esp+1Ch] [ebp-CCh]
  int prefix_rows; // [esp+20h] [ebp-C8h]
  int dimension; // [esp+24h] [ebp-C4h]
  _DWORD saved_lookup[17]; // [esp+28h] [ebp-C0h] BYREF
  int token_value; // [esp+6Ch] [ebp-7Ch]
  SdsNodeCandidate *scratch_node; // [esp+70h] [ebp-78h]
  SdsTypeHeaderCandidate *dimension_type; // [esp+74h] [ebp-74h]
  SdsFunctionNameState saved_name_state; // [esp+78h] [ebp-70h] BYREF
  int token_or_qualifier; // [esp+D8h] [ebp-10h] BYREF
  int prefix_row_kind; // [esp+DCh] [ebp-Ch]
  SdsFunctionDescriptorCandidate *parameters_descriptor; // [esp+E0h] [ebp-8h]
  char reported; // [esp+E4h] [ebp-4h]

  prefix_rows = 0;
  reported = 0;
  if ( !identifier_pending )
  {
    token_value = next_token();
    cxx_explicit_scope = 0;
    goto LABEL_16;
  }
  if ( (declarator_flags & 8) != 0 )
    return;
  identifier_pending = 0;
  if ( identifier_text )
  {
    token_value = 57;
    goto LABEL_81;
  }
  token_value = next_token();
  if ( token_value == 118 )
    goto LABEL_16;
  if ( token_value == 41 || cxx_lookup_pending && token_value == 57 )
  {
    if ( token_value != 57 && next_token() != 57 )
    {
      ccm_raw_template_message(str_in_declarator_not_followed_by_i_004a614c);
      goto LABEL_16;
    }
    copy_token_name();
    cxx_lookup_pending = 1;
LABEL_81:
    if ( (declarator_flags & 2) != 0 )
    {
      report_error_with_text(str_abstract_declarator_contains, (int)&identifier_text);
      identifier_text = 0;
    }
    goto LABEL_95;
  }
  ccm_raw_template_message(str_not_followed_by_identifier);
  while ( 1 )
  {
LABEL_16:
    if ( token_value != 7 && (!opt_50_dialect || token_value != 5 && token_value != 57) )
      goto LABEL_66;
    if ( token_value != 57 )
    {
      if ( token_value == 7 )
        prefix_row_kind = 4;
      else
        prefix_row_kind = 8;
      goto LABEL_40;
    }
    cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(cxx_class_depth));
    copy_token_name();
    cxx_explicit_scope = cxx_lookup_scope_name(saved_lookup, &token_or_qualifier, 0);
    if ( !cxx_explicit_scope || token_or_qualifier != 53 )
    {
      if ( (declarator_flags & 8) != 0 )
      {
        reported = 1;
        report_error_with_text(str_identifier_not_followed_by, (int)&identifier_text);
      }
      goto LABEL_66;
    }
    token_value = next_token();
    if ( token_value != 7 )
      break;
    cxx_explicit_scope = 0;
    prefix_row_kind = 16;
LABEL_40:
    while ( 1 )
    {
      token_value = next_token();
      if ( token_value != 70 && token_value != 96 )
        break;
      if ( token_value == 70 )
        prefix_row_kind |= 1u;
      else
        prefix_row_kind |= 2u;
    }
    if ( prefix_rows + *row_count < row_capacity )
    {
      ++prefix_rows;
      *(_DWORD *)(derivation_rows + 8 * (row_capacity - prefix_rows)) = prefix_row_kind;
      if ( (prefix_row_kind & 0x10) != 0 )
      {
        scratch_node = (SdsNodeCandidate *)saved_lookup[SLOWORD(saved_lookup[0])];
        *(_DWORD *)(derivation_rows + 8 * (row_capacity - prefix_rows) + 4) = scratch_node;
        if ( scratch_node->type_header.derivation_table )
        {
          if ( (scratch_node->unknown_0b & 2) != 0 )
          {
            member_pointer_mode = 3;
          }
          else if ( (scratch_node->unknown_0b & 4) != 0 )
          {
            member_pointer_mode = 4;
          }
          else
          {
            member_pointer_mode = 2;
          }
          if ( opt_76 == 2 && (member_pointer_mode == 3 || member_pointer_mode == 4) )
          {
            if ( member_pointer_mode == 3 )
              report_error_with_text(str_specified_tmptr_single_but_tmp_004a61d8, (int)&scratch_node[1]);
            else
              report_error_with_text(str_specified_tmptr_single_but_tmp_004a6214, (int)&scratch_node[1]);
          }
          else if ( opt_76 == 3 && member_pointer_mode == 4 )
          {
            report_error_with_text(str_specified_tmptr_multiple_but_t, (int)&scratch_node[1]);
          }
        }
        else
        {
          cxx_incomplete_member_pointer((SdsNominalRecordCandidate *)scratch_node);
        }
      }
      else
      {
        *(_DWORD *)(derivation_rows + 8 * (row_capacity - prefix_rows) + 4) = 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
    }
  }
  if ( (declarator_flags & 8) == 0 )
  {
    if ( (declarator_flags & 2) == 0 && token_value != 118 )
    {
      if ( token_value == 41 )
      {
        if ( next_token() == 57 )
        {
          copy_token_name();
          token_value = 57;
          cxx_lookup_pending = 1;
          goto LABEL_66;
        }
        ccm_raw_template_message(str_in_declarator_not_followed_by_i_004a61ac);
      }
      else
      {
        ccm_raw_template_message(str_not_followed_by_identifier);
      }
    }
    cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
LABEL_66:
    if ( (declarator_flags & 8) == 0 )
    {
      if ( opt_50_dialect && token_value == 57 )
        cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
      else
        identifier_text = 0;
      if ( token_value != 13 )
      {
        if ( token_value != 57 )
        {
          if ( token_value == 118 )
          {
            if ( (declarator_flags & 1) == 0 )
              ccm_raw_template_message(str_operator_not_valid_in_this_decla);
            if ( !cxx_explicit_scope )
              cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_class_depth));
            token_or_qualifier = cxx_explicit_scope;
            cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(name_lookup_cache));
            cxx_parse_operator_name(&cxx_operator_symbol, (SdsTypeHeaderCandidate *)&cxx_operator_type);
            cxx_scope_qualifier = 1;
            if ( !cxx_operator_symbol )
            {
              cxx_explicit_scope = token_or_qualifier;
              cxx_lookup_pending = 0;
              cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
            }
          }
          else
          {
            unget_token();
          }
          goto LABEL_95;
        }
        if ( !opt_50_dialect )
          copy_token_name();
        goto LABEL_81;
      }
      peeked_token_offset = peek_token() - 14;
      switch ( peeked_token_offset )
      {
        case 0:
        case 39:
        case 55:
        case 56:
        case 60:
        case 62:
        case 64:
        case 68:
        case 69:
        case 70:
        case 72:
        case 76:
        case 79:
        case 80:
        case 81:
        case 82:
          goto LABEL_97;
        case 43:
          if ( (declarator_flags & 2) != 0 && (!opt_50_dialect || !cxx_lookahead_member_pointer_declarator()) )
            goto LABEL_97;
          break;
        default:
          break;
      }
      parse_declarator(derivation_rows, row_count, row_capacity - prefix_rows, declarator_flags & 0xFFFFFFFB);
      expect_token(14);
      while ( 1 )
      {
LABEL_95:
        token_value = next_token();
        if ( token_value != 13 && token_value != 15 )
          break;
LABEL_97:
        if ( token_value == 15 )
        {
          dimension = 0;
          if ( !*row_count )
            variable_dimension = 0;
          token_value = next_token();
          if ( token_value != 16 )
          {
            unget_token();
            save_function_name((_DWORD *)&saved_name_state);
            node_allocate(&dimension_mark);
            dimension_expression = parse_expression(0);
            scratch_node = decay_operand(dimension_expression);
            dimension_type = &scratch_node->type_header;
            if ( scratch_node->opcode == 8 && ccm_header_is_integer(dimension_type) )
            {
              if ( (int)dimension_type[3].derivation_table >= 0 )
              {
                dimension = (int)dimension_type[3].derivation_table & 0xFFFFFFF;
                if ( dimension_type[3].derivation_table != (SdsDerivationEntryCandidate *)dimension )
                {
                  dimension = 1;
                  ccm_raw_template_message(str_dimension_too_large);
                }
              }
              else
              {
                ccm_raw_template_message(str_dimension_must_be_positive_use_l);
              }
            }
            else if ( (declarator_flags & 0x10) == 0 || *row_count )
            {
              ccm_raw_template_message(str_dimension_must_be_integral_const);
            }
            else if ( ccm_header_is_integer(dimension_type) )
            {
              variable_dimension = (int)scratch_node;
            }
            else
            {
              ccm_raw_template_message(str_dimension_must_be_integral);
            }
            if ( *row_count || !variable_dimension )
              vfree((char *)node_pool, (unsigned int)dimension_mark);
            restore_function_name((int)&saved_name_state);
            expect_token(16);
          }
          if ( prefix_rows + *row_count < row_capacity )
          {
            *(_DWORD *)(derivation_rows + 8 * *row_count) = 3;
            *(_DWORD *)(derivation_rows + 8 * (*row_count)++ + 4) = dimension;
            continue;
          }
        }
        else
        {
          if ( (declarator_flags & 0x20) != 0 )
            break;
          scratch_node = nullptr;
          if ( opt_50_dialect )
            scratch_node = (SdsNodeCandidate *)cxx_member_function_scope((const SdsDerivationEntryCandidate *)derivation_rows, *row_count);
          token_value = next_token();
          if ( token_value == 14 )
          {
            parameters_descriptor = (SdsFunctionDescriptorCandidate *)begin_parameter_scope((SdsNominalRecordCandidate *)scratch_node);
          }
          else
          {
            unget_token();
            if ( opt_50_dialect && (declarator_flags & 4) != 0 && cxx_paren_is_initializer() )
            {
              cxx_constructor_initializer = 1;
              break;
            }
            push_numbered_scope();
            save_function_name((_DWORD *)&saved_name_state);
            if ( opt_50_dialect && cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
            {
              saved_class = cxx_current_class;
              cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(cxx_class_depth));
              cxx_current_class = (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])];
              cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(name_lookup_cache));
            }
            parameters_descriptor = parse_parameter_list(saved_name_state.identifier, (SdsNominalRecordCandidate *)scratch_node);
            restore_function_name((int)&saved_name_state);
            if ( opt_50_dialect && cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
            {
              cxx_current_class = saved_class;
              cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(saved_lookup));
            }
            advance_counter();
            if ( (parameters_descriptor->flags_and_argument_count_04 & 1) == 0 && opt_50_dialect )
            {
              if ( scratch_node )
                ccm_raw_template_message(str_old_style_function_definition_il);
              else
                report_message_0x12(str_old_style_function_definition_is);
            }
            expect_token(14);
          }
          if ( scratch_node )
          {
            for ( scratch_node = (SdsNodeCandidate *)parameters_descriptor->formal_records_or_unknown_00; ; LOBYTE(scratch_node->unknown_18) |= token_or_qualifier )
            {
              token_value = next_token();
              if ( token_value != 70 && token_value != 96 )
                break;
              if ( token_value == 70 )
                token_or_qualifier = 64;
              else
                token_or_qualifier = 128;
            }
            unget_token();
          }
          if ( prefix_rows + *row_count < row_capacity )
          {
            *(_DWORD *)(derivation_rows + 8 * *row_count) = 2;
            *(_DWORD *)(derivation_rows + 8 * (*row_count)++ + 4) = parameters_descriptor;
            continue;
          }
        }
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
    }
  }
  while ( prefix_rows )
  {
    *(_DWORD *)(derivation_rows + 8 * *row_count) = *(_DWORD *)(derivation_rows + 8 * (row_capacity - prefix_rows));
    prefix_row_kind = *(_DWORD *)(derivation_rows + 8 * *row_count);
    *(_DWORD *)(derivation_rows + 8 * (*row_count)++ + 4) = *(_DWORD *)(derivation_rows + 8 * (row_capacity - prefix_rows--) + 4);
  }
  if ( (declarator_flags & 1) != 0 && !identifier_text )
    ccm_raw_template_message(str_missing_identifier_in_declarator);
  if ( !cxx_constructor_initializer && !reported )
    unget_token();
}
