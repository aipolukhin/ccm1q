/* 00488640 parse_type_specifiers (READ: type specifier keywords into a type header: 0x80 volatile, 0x40 const, 0x20 unsigned, 0x10 no signedness keyword, the base kind) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int cxx_declaration_seen __asm__("DAT_004bc3f4");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_not_followed_by_identifier[] __asm__("s_::_not_followed_by_identifier_004a5288");
extern int unget_token() __asm__("FUN_0041a869");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int __cdecl find_typedef_symbol(int) __asm__("FUN_004897c9");
extern int cxx_access_symbol __asm__("DAT_004bc44c");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern int __cdecl make_tagged_type(int a1, int a2) __asm__("FUN_0045528d");
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **) __asm__("FUN_00431d90");
extern int cxx_pending_names __asm__("DAT_004bcc88");
extern int cxx_pending_names_count __asm__("DAT_004bcc8c");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int cxx_access_scope_kind __asm__("DAT_004bc448");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern int cxx_access_scope_names[17] __asm__("DAT_004bc400");
extern int cxx_class_depth[] __asm__("DAT_004bcc30");
extern char opt_50_dialect __asm__("DAT_004be690");
extern char str_invalid_type_combination[] __asm__("s_invalid_type_combination_004b4c78");
extern int char_kind_code __asm__("DAT_004b4b3c");
extern int cxx_access_scope_found __asm__("DAT_004bc450");
extern int specifiers_declared_tag __asm__("DAT_004bc444");
extern SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char a2, int a3) __asm__("FUN_00485e81");
extern char str_storage_class_not_combinable_wit[] __asm__("s_storage_class_not_combinable_wit_004b4d74");
extern int cxx_linkage_specification(void) __asm__("FUN_00429f60");
extern char str_unrecognized_linkage_type_specif[] __asm__("s_unrecognized_linkage_type_specif_004b4d50");
extern char str_linkage_specifier_not_valid_in_t[] __asm__("s_linkage_specifier_not_valid_in_t_004b4d24");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int cxx_class_flags __asm__("DAT_004bc3f8");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int __cdecl find_declared_symbol(int, int) __asm__("FUN_00489843");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_use_of_type_004b4cb0[] __asm__("s_invalid_use_of_type_'%s'_004b4cb0");
extern char str_tag_already_defined[] __asm__("s_tag_'%s'_already_defined_004b4c94");
extern char str_type_already_defined[] __asm__("s_type_'%s'_already_defined_004a52a8");
extern BOOL __cdecl cxx_tag_conflicts_with_typedef(void) __asm__("FUN_0042b481");
extern int *__cdecl ccm_create_internal_symbol(int *a1, char *Source, char a3, int a4) __asm__("FUN_004291f5");
extern int member_access_current __asm__("DAT_004bcc7c");
extern SdsNominalRecordCandidate *__cdecl cxx_new_nested_tag(char) __asm__("FUN_0042b4ec");
extern int *__cdecl new_scoped_symbol(int *a1, char *Source, char a3) __asm__("FUN_00429400");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int last_declared_tag __asm__("DAT_004bc3ec");
extern char tag_mark_name_a[4] __asm__("DAT_004b4ccc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl ccm_find_internal_symbol(char a1) __asm__("FUN_0047b644");
extern char str_invalid_use_of_type_004b4cec[] __asm__("s_invalid_use_of_type_'%s'_004b4cec");
extern char str_redefinition_of_tag[] __asm__("s_redefinition_of_tag_'%s'_004b4cd0");
extern int __cdecl expect_token(int a1) __asm__("FUN_0045519a");
extern char opt_76 __asm__("DAT_004be6b6");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int allocation_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern __int16 push_new_scope() __asm__("FUN_0047b2d8");
extern _DWORD __cdecl parse_enum_body(int) __asm__("FUN_0043779a");
extern int __cdecl parse_member_declarations(int allocation_mode, SdsNominalRecordCandidate *a2, int a3, int a4, int a5) __asm__("FUN_00474afb");
extern void advance_scope_stack() __asm__("FUN_0047b303");
extern char tag_mark_name_b[4] __asm__("DAT_004b4d08");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern char opt_36 __asm__("DAT_004be676");
extern char str_illegal_use_of_inline[] __asm__("s_illegal_use_of_'inline'_004b4d0c");
extern char str_template_preceded_by_illegal_s[] __asm__("s_'template'_preceded_by_illegal_s_004b4da0");
extern int cxx_skip_unsupported_template(void) __asm__("FUN_0042bdc3");
int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *storage_class_out, _BYTE *inline_out, _BYTE *linkage_out) __asm__("FUN_00488640");

int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *storage_class_out, _BYTE *inline_out, _BYTE *linkage_out)
{
  int new_tag_created; // [esp+30h] [ebp-A4h]
  int base_keyword; // [esp+34h] [ebp-A0h]
  int scope_prefixed; // [esp+38h] [ebp-9Ch]
  int class_keyword; // [esp+3Ch] [ebp-98h]
  int qualifier_derived_mask; // [esp+40h] [ebp-94h]
  int typedef_found; // [esp+44h] [ebp-90h]
  int signedness_keyword; // [esp+48h] [ebp-8Ch]
  int aggregate_keyword; // [esp+4Ch] [ebp-88h]
  int symbol_tail_before; // [esp+50h] [ebp-84h]
  int volatile_keyword; // [esp+54h] [ebp-80h]
  int struct_alignment; // [esp+58h] [ebp-7Ch]
  _WORD saved_class_lookup[34]; // [esp+5Ch] [ebp-78h] BYREF
  int token_value; // [esp+A0h] [ebp-34h]
  int defines_type; // [esp+A4h] [ebp-30h]
  SdsNominalRecordCandidate *cursor; // [esp+A8h] [ebp-2Ch] BYREF
  SdsNominalRecordCandidate *outer_tag; // [esp+ACh] [ebp-28h] BYREF
  SdsNominalRecordCandidate *tag_record; // [esp+B0h] [ebp-24h]
  int saved_allocation_size; // [esp+B4h] [ebp-20h]
  int saved_registers_taken; // [esp+B8h] [ebp-1Ch]
  char member_symbol_class[4]; // [esp+BCh] [ebp-18h]
  int const_keyword; // [esp+C0h] [ebp-14h]
  int tag_symbol; // [esp+C4h] [ebp-10h] BYREF
  int qualifier_bits; // [esp+C8h] [ebp-Ch]
  int size_keyword; // [esp+CCh] [ebp-8h]
  char tag_symbol_class[4]; // [esp+D0h] [ebp-4h]

  *storage_class_out = 0;
  *inline_out = 0;
  if ( linkage_out )
    *linkage_out = 1;
  base_keyword = 0;
  size_keyword = 0;
  volatile_keyword = 0;
  const_keyword = 0;
  signedness_keyword = 0;
  defines_type = 0;
  class_keyword = 0;
  scope_prefixed = 0;
  typedef_found = 0;
  new_tag_created = 0;
  identifier_pending = 0;
  if ( cxx_declaration_seen )
    goto LABEL_118;
  while ( 2 )
  {
    token_value = next_token();
    switch ( token_value )
    {
      case '5':
        if ( next_token() != 57 )
        {
          ccm_raw_template_message(str_not_followed_by_identifier);
          unget_token();
          goto LABEL_167;
        }
        scope_prefixed = 1;
LABEL_111:
        if ( !base_keyword && (signedness_keyword || size_keyword) )
          base_keyword = 82;
        if ( base_keyword )
        {
LABEL_116:
          unget_token();
          goto LABEL_167;
        }
        copy_token_name();
LABEL_118:
        cxx_declaration_seen = 0;
        tag_symbol = find_typedef_symbol(scope_prefixed);
        if ( tag_symbol )
        {
          typedef_found = 1;
          cxx_access_symbol = tag_symbol;
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
          base_keyword = 90;
          tag_record = (SdsNominalRecordCandidate *)tag_symbol;
          if ( *(_BYTE *)(tag_symbol + 20) == 99 )
            copy_words8(type_header, &tag_record->type_header_18.kind_qualifiers);
          else
            make_tagged_type((int)type_header, tag_symbol);
          if ( cxx_pending_names_count )
            cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
          continue;
        }
        identifier_pending = 1;
        if ( opt_50_dialect )
        {
          cxx_explicit_scope = cxx_access_scope_kind;
          if ( cxx_access_scope_kind )
            cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_access_scope_names));
          else
            cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_class_depth));
        }
LABEL_167:
        if ( base_keyword != 90 )
        {
          type_header->kind_qualifiers = 0;
          type_header->derivation_count = 0;
        }
        qualifier_derived_mask = 0;
        qualifier_bits = 0;
        if ( volatile_keyword == 96 )
        {
          qualifier_bits |= 0x80u;
          qualifier_derived_mask = 2;
        }
        if ( const_keyword == 70 )
        {
          qualifier_bits |= 0x40u;
          qualifier_derived_mask |= 1u;
        }
        if ( signedness_keyword == 94 )
          qualifier_bits |= 0x20u;
        switch ( base_keyword )
        {
          case 0:
            if ( size_keyword || qualifier_bits || signedness_keyword )
            {
              if ( !signedness_keyword )
                qualifier_bits |= 0x10u;
              if ( size_keyword )
              {
                if ( size_keyword == 83 )
                {
                  type_header->kind_qualifiers = qualifier_bits | 5;
                }
                else if ( size_keyword == 86 )
                {
                  type_header->kind_qualifiers = qualifier_bits | 3;
                }
              }
              else
              {
                type_header->kind_qualifiers = qualifier_bits | 4;
              }
            }
            goto LABEL_235;
          case 69:
            if ( size_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            if ( !signedness_keyword )
              qualifier_bits |= 0x10u;
            type_header->kind_qualifiers = qualifier_bits | 2;
            goto LABEL_235;
          case 74:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~0x20u;
            }
            if ( !size_keyword )
              goto LABEL_221;
            if ( size_keyword == 83 )
            {
              type_header->kind_qualifiers = 8;
            }
            else
            {
              ccm_raw_template_message(str_invalid_type_combination);
LABEL_221:
              type_header->kind_qualifiers = 7;
            }
            type_header->kind_qualifiers |= qualifier_bits;
LABEL_235:
            if ( base_keyword != 90 && !signedness_keyword && !type_header->derivation_count && (type_header->kind_qualifiers & 0xF) == 2 )
              type_header->kind_qualifiers |= char_kind_code;
            cxx_access_scope_found = typedef_found;
            specifiers_declared_tag = new_tag_created;
            return defines_type;
          case 78:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~0x20u;
            }
            if ( size_keyword )
            {
              if ( size_keyword == 83 )
              {
                type_header->kind_qualifiers = 7;
              }
              else if ( size_keyword == 86 )
              {
                type_header->kind_qualifiers = 6;
                ccm_raw_template_message(str_invalid_type_combination);
              }
            }
            else
            {
              type_header->kind_qualifiers = 6;
            }
            type_header->kind_qualifiers |= qualifier_bits;
            goto LABEL_235;
          case 82:
            if ( !signedness_keyword )
              qualifier_bits |= 0x10u;
            if ( size_keyword )
            {
              if ( size_keyword == 83 )
              {
                type_header->kind_qualifiers = 5;
              }
              else if ( size_keyword == 86 )
              {
                type_header->kind_qualifiers = 3;
              }
            }
            else
            {
              type_header->kind_qualifiers = 4;
            }
            type_header->kind_qualifiers |= qualifier_bits;
            goto LABEL_235;
          case 90:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~0x20u;
            }
            if ( size_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            if ( qualifier_bits )
              add_type_qualifier(type_header, qualifier_bits, qualifier_derived_mask);
            goto LABEL_235;
          case 95:
            if ( size_keyword || signedness_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            type_header->kind_qualifiers = qualifier_bits | 1;
            goto LABEL_235;
          default:
            goto LABEL_235;
        }
      case '9':
        goto LABEL_111;
      case 'B':
      case 'T':
        if ( *inline_out )
          ccm_raw_template_message(str_storage_class_not_combinable_wit);
        goto LABEL_154;
      case 'E':
      case 'J':
      case 'N':
      case 'R':
      case '_':
        if ( base_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        base_keyword = token_value;
        continue;
      case 'F':
        if ( const_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        const_keyword = token_value;
        continue;
      case 'L':
        *(_DWORD *)tag_symbol_class = 120;
        *(_DWORD *)member_symbol_class = 121;
        goto LABEL_24;
      case 'M':
        if ( opt_50_dialect && peek_token() == 58 )
        {
          next_token();
          if ( linkage_out )
          {
            *linkage_out = cxx_linkage_specification();
            if ( *linkage_out == 1 )
              ccm_raw_template_message(str_unrecognized_linkage_type_specif);
          }
          else
          {
            ccm_raw_template_message(str_linkage_specifier_not_valid_in_t);
          }
        }
        goto LABEL_154;
      case 'S':
      case 'V':
        if ( size_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        size_keyword = token_value;
        continue;
      case 'W':
      case '^':
        if ( signedness_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        signedness_keyword = token_value;
        continue;
      case 'Y':
      case 's':
      case '~':
LABEL_154:
        if ( *storage_class_out )
          ccm_raw_template_message(str_invalid_type_combination);
        *storage_class_out = token_value;
        continue;
      case 'Z':
        goto LABEL_21;
      case '\\':
        cxx_class_flags = internal_symbol_tail;
        if ( *storage_class_out && (*storage_class_out != 77 || !linkage_out || *linkage_out == 1) )
          ccm_raw_template_message(str_invalid_type_combination);
        *storage_class_out = token_value;
        continue;
      case ']':
        *(_DWORD *)tag_symbol_class = 118;
        *(_DWORD *)member_symbol_class = 119;
        goto LABEL_24;
      case '`':
        if ( volatile_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        volatile_keyword = token_value;
        continue;
      case 'q':
        class_keyword = 1;
        token_value = 90;
LABEL_21:
        *(_DWORD *)tag_symbol_class = 116;
        *(_DWORD *)member_symbol_class = 117;
LABEL_24:
        if ( base_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        base_keyword = 90;
        aggregate_keyword = token_value;
        outer_tag = nullptr;
        token_value = next_token();
        if ( token_value == 57 )
        {
          copy_token_name();
          token_value = next_token();
          if ( token_value != 39 && (!opt_50_dialect || *(_DWORD *)tag_symbol_class == 120 || token_value != 43) )
          {
            unget_token();
            tag_symbol = find_declared_symbol(token_value, (char)*storage_class_out);
            if ( tag_symbol )
            {
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              tag_record = (SdsNominalRecordCandidate *)tag_symbol;
              if ( *(char *)(tag_symbol + 20) == *(_DWORD *)tag_symbol_class )
              {
                if ( opt_50_dialect && (tag_record->flags_08 & 0x4000) != 0 )
                  report_error_with_text(str_invalid_use_of_type_004b4cb0, (int)&identifier_text);
              }
              else
              {
                report_error_with_text(str_tag_already_defined, (int)&identifier_text);
              }
            }
            else
            {
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              if ( opt_50_dialect && cxx_tag_conflicts_with_typedef() )
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
              if ( nominal_record_unflagged() && token_value == 32 )
              {
                tag_record = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(&tag_symbol, &identifier_text, tag_symbol_class[0], 0);
                if ( member_access_current )
                  tag_record->flags_08 |= member_access_current;
              }
              else if ( opt_50_dialect )
              {
                tag_symbol = (int)cxx_new_nested_tag(tag_symbol_class[0]);
                tag_record = (SdsNominalRecordCandidate *)tag_symbol;
              }
              else
              {
                tag_record = (SdsNominalRecordCandidate *)*new_scoped_symbol(&tag_symbol, &identifier_text, tag_symbol_class[0]);
              }
              *(_DWORD *)&tag_record->flags_04 = 0;
              new_tag_created = 1;
              last_declared_tag = tag_symbol;
              *(_DWORD *)(*ccm_create_internal_symbol((int *)&cursor, tag_mark_name_a, member_symbol_class[0], 0) + 4) = 0;
            }
            make_tagged_type((int)type_header, tag_symbol);
            continue;
          }
          if ( nominal_record_unflagged() )
            tag_symbol = (int)cxx_find_nested_tag(cxx_current_class, 1);
          else
            tag_symbol = ccm_find_internal_symbol(5);
          if ( tag_symbol )
          {
            tag_record = (SdsNominalRecordCandidate *)tag_symbol;
            if ( *(char *)(tag_symbol + 8) >= 0 )
            {
              if ( opt_50_dialect && (tag_record->flags_08 & 0x4000) != 0 )
                report_error_with_text(str_invalid_use_of_type_004b4cec, (int)&identifier_text);
              else
                outer_tag = (SdsNominalRecordCandidate *)tag_symbol;
            }
            else
            {
              report_error_with_text(str_redefinition_of_tag, (int)&identifier_text);
            }
          }
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
        }
        else
        {
          identifier_text = 0;
          if ( !opt_50_dialect || token_value != 43 )
          {
            unget_token();
            token_value = 39;
            expect_token(39);
          }
        }
        if ( opt_50_dialect && identifier_text && !tag_symbol && !outer_tag && cxx_tag_conflicts_with_typedef() )
          report_error_with_text(str_type_already_defined, (int)&identifier_text);
        symbol_tail_before = internal_symbol_tail;
        if ( nominal_record_unflagged() )
        {
          tag_record = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(&tag_symbol, &identifier_text, tag_symbol_class[0], 0);
          if ( member_access_current )
            tag_record->flags_08 |= member_access_current;
        }
        else
        {
          tag_record = (SdsNominalRecordCandidate *)*new_scoped_symbol(&tag_symbol, &identifier_text, tag_symbol_class[0]);
        }
        *(_DWORD *)&tag_record->flags_04 = 0;
        tag_record->flags_08 |= 0x80u;
        if ( opt_76 != 1 )
        {
          if ( opt_76 == 3 )
          {
            tag_record->flags_08 |= 0x2000000u;
          }
          else if ( opt_76 == 4 )
          {
            tag_record->flags_08 |= 0x4000000u;
          }
        }
        make_tagged_type((int)type_header, tag_symbol);
        if ( outer_tag )
        {
          tag_record = outer_tag;
          copy_words8(&outer_tag->type_header_18.kind_qualifiers, type_header);
          tag_record->flags_08 |= 8u;
          *(_DWORD *)(tag_symbol + 8) |= tag_record->flags_08 & 0x6000000;
          next_member_record(&cursor, &outer_tag);
          if ( cursor )
            cursor->flags_08 |= 8u;
        }
        saved_allocation_size = allocation_size;
        saved_registers_taken = registers_taken;
        allocation_size = 0;
        push_new_scope();
        if ( aggregate_keyword == 76 )
        {
          parse_enum_body(tag_symbol);
        }
        else
        {
          saved_class_lookup[0] = 0;
          if ( !nominal_record_unflagged() && cxx_current_class )
          {
            cxx_copy_lookup_state((void *)(saved_class_lookup), (const void *)(cxx_class_depth));
            LOWORD(cxx_class_depth[0]) = 0;
          }
          parse_member_declarations(6 - (aggregate_keyword == 90), (SdsNominalRecordCandidate *)tag_symbol, symbol_tail_before, class_keyword, token_value == 43);
          if ( saved_class_lookup[0] )
            cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(saved_class_lookup));
        }
        advance_scope_stack();
        defines_type = 1;
        *(_DWORD *)(*ccm_create_internal_symbol((int *)&cursor, tag_mark_name_b, member_symbol_class[0], 0) + 4) = 0;
        if ( opt_50_dialect && cxx_current_class )
          make_tagged_type((int)&cursor->type_header_18, (int)cxx_current_class);
        if ( aggregate_keyword != 76 )
        {
          tag_record = (SdsNominalRecordCandidate *)tag_symbol;
          *(_DWORD *)(tag_symbol + 4) = allocation_size;
          struct_alignment = type_alignment(type_header);
          if ( struct_alignment )
          {
            while ( allocation_size % struct_alignment )
              ++allocation_size;
          }
          if ( opt_36 && (allocation_size & 1) != 0 )
            ++allocation_size;
        }
        tag_record = (SdsNominalRecordCandidate *)tag_symbol;
        *(_DWORD *)(tag_symbol + 4) = allocation_size;
        allocation_size = saved_allocation_size;
        registers_taken = saved_registers_taken;
        expect_token(40);
        continue;
      case 't':
        if ( *storage_class_out && *storage_class_out != 89 && *storage_class_out != 126 && *storage_class_out != 115 )
          ccm_raw_template_message(str_illegal_use_of_inline);
        *inline_out = token_value;
        continue;
      case 'z':
        if ( *storage_class_out || *inline_out || base_keyword || size_keyword || signedness_keyword || const_keyword || volatile_keyword )
          ccm_raw_template_message(str_template_preceded_by_illegal_s);
        *storage_class_out = token_value;
        volatile_keyword = 0;
        const_keyword = 0;
        signedness_keyword = 0;
        size_keyword = 0;
        base_keyword = 0;
        cxx_skip_unsupported_template();
        continue;
      default:
        goto LABEL_116;
    }
  }
}
