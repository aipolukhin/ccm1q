/* 00486713 type_alignment (READ: a type's alignment: function DAT_004bc7d0, arrays the element's, pointers by ptrf/unit, base kinds by width, aggregates the largest member's, clamped) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int function_alignment __asm__("DAT_004bc7d0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern char alignment_table[4] __asm__("DAT_004ac120");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char opt_36 __asm__("DAT_004be676");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int alignment_ceiling __asm__("DAT_004bd60c");
extern int alignment_floor __asm__("DAT_004bd594");
int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");

int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header)
{
  int derivation; // [esp+Ch] [ebp-2Ch]
  int base_alignment; // [esp+18h] [ebp-20h]
  int member_alignment; // [esp+18h] [ebp-20h]
  SdsTypeHeaderCandidate destination; // [esp+1Ch] [ebp-1Ch] BYREF
  SdsNominalRecordCandidate *member; // [esp+24h] [ebp-14h]
  int base_kind; // [esp+28h] [ebp-10h]
  SdsNominalRecordCandidate *descriptor; // [esp+2Ch] [ebp-Ch]
  SdsNominalRecordCandidate *record; // [esp+30h] [ebp-8h] BYREF
  int alignment; // [esp+34h] [ebp-4h]

  derivation = ccm_derivation_kind(type_header);
  if ( derivation )
  {
    if ( derivation == 2 )
    {
      alignment = function_alignment;
    }
    else if ( derivation == 3 )
    {
      ccm_header_base_step(type_header, &destination);
      alignment = type_alignment(&destination);
    }
    else if ( derivation_kind_at(type_header, 1) == 2 )
    {
      alignment = alignment_table[ptrf_option];
    }
    else
    {
      alignment = alignment_table[ccm_internal_object_unit];
    }
  }
  else
  {
    base_kind = type_header->kind_qualifiers & 0xF;
    if ( ccm_type_widths[base_kind] < 0 )
    {
      if ( base_kind == 9 )
      {
        alignment = alignment_table[ccm_type_widths[enum_kind_code(type_header) & 0xF]];
      }
      else if ( base_kind == 11 )
      {
        alignment = alignment_table[ccm_type_widths[bit_field_kind_code(type_header) & 0xF]];
      }
      else
      {
        alignment = 1;
        record = (SdsNominalRecordCandidate *)complete_struct_descriptor(type_header);
        if ( *(_DWORD *)&record->flags_04 )
        {
          if ( opt_50_dialect && base_kind == 10 )
          {
            descriptor = record;
            while ( 1 )
            {
              record = next_base_class_record(record);
              if ( !record )
                break;
              copy_words8(&destination, &record->type_header_18.kind_qualifiers);
              base_alignment = type_alignment(&destination);
              if ( (record->flags_08 & 0x2000000) != 0 && alignment_table[ccm_internal_object_unit] > base_alignment )
                base_alignment = alignment_table[ccm_internal_object_unit];
              if ( opt_36 && base_alignment == 4 )
                base_alignment = 2;
              if ( base_alignment > alignment )
                alignment = base_alignment;
            }
            record = descriptor;
          }
          while ( 1 )
          {
            member = *next_member_record(&record, &record);
            if ( member->record_class_14 != 98 )
              break;
            if ( !opt_50_dialect || (member->flags_08 & 0x2000000) == 0 && !header_is_function(&member->type_header_18) )
            {
              copy_words8(&destination, &member->type_header_18.kind_qualifiers);
              member_alignment = type_alignment(&destination);
              if ( opt_36 && member_alignment == 4 )
                member_alignment = 2;
              if ( member_alignment > alignment )
                alignment = member_alignment;
            }
          }
        }
      }
    }
    else
    {
      alignment = alignment_table[ccm_type_widths[base_kind]];
    }
  }
  if ( alignment_ceiling < alignment )
    alignment = alignment_ceiling;
  if ( alignment_floor > alignment )
    return alignment_floor;
  return alignment;
}
