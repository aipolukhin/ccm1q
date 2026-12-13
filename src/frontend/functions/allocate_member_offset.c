#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern short data_pointer_width;
extern int nominal_record_unflagged();
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_type_has_outermost_scope(void *descriptor, void *reference_record);
extern int cxx_class_depth;
extern int __cdecl argument_promotion_code(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(unsigned char *);
extern short ccm_type_widths[];
extern int __cdecl low_part_offset(SdsTypeHeader *source_type, SdsTypeHeader *target_type);
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern int stack_alignment;
extern SdsAction *__cdecl add_param_decl(unsigned int, int);
extern SdsAction *__cdecl add_home_arg(int offset, const char *home_name);
extern FILE *asm_output;
extern char home_frames_wanted;
extern int home_frames_off;
int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);

int __cdecl allocate_member_offset(
        int *byte_count,
        SdsTypeHeader *type_header,
        int allocation_mode,
        void **diagnostic_context)
{
  void *function_descriptor;
  int member_size;
  int actual_type_kind;
  int promoted_kind;
  SdsTypeHeader target_type;
  char *parameter_record;
  int member_offset;
  int alignment_or_low_offset;

  if ( allocation_mode == 6 )
  {
    member_offset = 0;
    member_size = backend_type_size_bytes(type_header);
    if ( *byte_count < member_size )
      *byte_count = member_size;
  }
  else if ( allocation_mode == 5 )
  {
    alignment_or_low_offset = type_alignment(type_header);
    if ( compiler_options.word_align_aggregates && alignment_or_low_offset == 4 )
      alignment_or_low_offset = 2;
    --alignment_or_low_offset;
    while ( (*byte_count & alignment_or_low_offset) != 0 )
      ++*byte_count;
    member_offset = *byte_count;
    *byte_count += backend_type_size_bytes(type_header);
  }
  else
  {
    member_offset = *byte_count;
    if ( compiler_options.dialect
      && nominal_record_unflagged()
      && is_struct_or_union_type(type_header)
      && (function_descriptor = (void *)ccm_function_descriptor(type_header), cxx_type_has_outermost_scope(function_descriptor, &cxx_class_depth)) )
    {
      *byte_count += data_pointer_width;
    }
    else
    {
      *byte_count += backend_type_size_bytes(type_header);
    }
    promoted_kind = argument_promotion_code(type_header) & 0xF;
    if ( promoted_kind )
    {
      actual_type_kind = type_base_code(type_header);
      if ( actual_type_kind != promoted_kind )
      {
        if ( actual_type_kind != 9 || (actual_type_kind = enum_kind_code(type_header) & 0xF, actual_type_kind != promoted_kind) )
        {
          *byte_count += ccm_type_widths[promoted_kind] - ccm_type_widths[actual_type_kind];
          target_type.kind_qualifiers = promoted_kind;
          target_type.derivation_count = 0;
          alignment_or_low_offset = low_part_offset(type_header, &target_type);
          if ( alignment_or_low_offset == -1 )
            member_offset = -member_offset;
          else
            member_offset += alignment_or_low_offset;
        }
      }
    }
    while ( ((stack_alignment - 1) & *byte_count) != 0 )
      ++*byte_count;
    if ( !home_frames_off && allocation_mode == 3 && diagnostic_context )
    {
      add_param_decl((unsigned int)*diagnostic_context, abs32(member_offset));
    }
    else if ( !home_frames_off )
    {
      if ( home_frames_wanted )
      {
        if ( asm_output )
        {
          if ( diagnostic_context )
          {
            parameter_record = (char *)*diagnostic_context;
            if ( (parameter_record[8] & 0x40) != 0 )
            {
              if ( parameter_record[48] )
                add_home_arg(abs32(member_offset), parameter_record + 48);
            }
          }
        }
      }
    }
  }
  return member_offset;
}
