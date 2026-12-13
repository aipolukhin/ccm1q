#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern int function_alignment;
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char type_alignment_by_size[16];
extern short function_pointer_width;
extern short data_pointer_width;
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern short ccm_type_widths[];
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int alignment_ceiling;
extern int alignment_floor;
int __cdecl type_alignment(SdsTypeHeader *type_header);

int __cdecl type_alignment(SdsTypeHeader *type_header)
{
  int derivation;
  int base_alignment;
  int member_alignment;
  SdsTypeHeader destination;
  SdsSymbol *member;
  int base_kind;
  SdsSymbol *descriptor;
  SdsSymbol *record;
  int alignment;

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
      alignment = type_alignment_by_size[function_pointer_width];
    }
    else
    {
      alignment = type_alignment_by_size[data_pointer_width];
    }
  }
  else
  {
    base_kind = type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    if ( ccm_type_widths[base_kind] < 0 )
    {
      if ( base_kind == 9 )
      {
        alignment = type_alignment_by_size[ccm_type_widths[enum_kind_code(type_header) & 0xF]];
      }
      else if ( base_kind == 11 )
      {
        alignment = type_alignment_by_size[ccm_type_widths[bit_field_kind_code(type_header) & 0xF]];
      }
      else
      {
        alignment = 1;
        record = (SdsSymbol *)complete_struct_descriptor(type_header);
        if ( record->payload )
        {
          if ( compiler_options.dialect && base_kind == 10 )
          {
            descriptor = record;
            while ( 1 )
            {
              record = next_base_class_record(record);
              if ( !record )
                break;
              copy_words8(&destination, &record->type_header.kind_qualifiers);
              base_alignment = type_alignment(&destination);
              if ( (record->flags & 0x2000000) != 0 && type_alignment_by_size[data_pointer_width] > base_alignment )
                base_alignment = type_alignment_by_size[data_pointer_width];
              if ( compiler_options.word_align_aggregates && base_alignment == 4 )
                base_alignment = 2;
              if ( base_alignment > alignment )
                alignment = base_alignment;
            }
            record = descriptor;
          }
          while ( 1 )
          {
            member = *next_member_record(&record, &record);
            if ( member->record_class != SDS_SYMBOL_MEMBER )
              break;
            if ( !compiler_options.dialect || (member->flags & 0x2000000) == 0 && !header_is_function(&member->type_header) )
            {
              copy_words8(&destination, &member->type_header.kind_qualifiers);
              member_alignment = type_alignment(&destination);
              if ( compiler_options.word_align_aggregates && member_alignment == 4 )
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
      alignment = type_alignment_by_size[ccm_type_widths[base_kind]];
    }
  }
  if ( alignment_ceiling < alignment )
    alignment = alignment_ceiling;
  if ( alignment_floor > alignment )
    return alignment_floor;
  return alignment;
}
