/* 004345e8 allocate_member_offset (READ: a member or parameter offset by mode: 6 a union (the largest size), 5 a struct (aligned, then the size), else a parameter (promoted width difference, low part offset, stack alignment) with its declaration (add_param_decl) or home argument) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern char opt_36 __asm__("DAT_004be676");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern char opt_50_dialect __asm__("DAT_004be690");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_type_has_outermost_scope(void *descriptor, void *reference_record) __asm__("FUN_0042f113");
extern int cxx_class_depth __asm__("DAT_004bcc30");
extern int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487e73");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int __cdecl low_part_offset(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00434431");
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern int stack_alignment __asm__("DAT_004bc810");
extern SdsCompilerActionCandidate *__cdecl add_param_decl(unsigned int a1, int a2) __asm__("FUN_00409b1b");
extern SdsCompilerActionCandidate *__cdecl add_home_arg(int offset, const char *home_name) __asm__("FUN_00409a4c");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char home_frames_wanted __asm__("DAT_004be700");
extern int home_frames_off __asm__("DAT_004be754");
int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");

int __cdecl allocate_member_offset(
        int *byte_count,
        SdsTypeHeaderCandidate *type_header,
        int allocation_mode,
        void **diagnostic_context)
{
  void *function_descriptor; // eax
  int member_size; // [esp+Ch] [ebp-20h]
  int actual_type_kind; // [esp+10h] [ebp-1Ch]
  int promoted_kind; // [esp+14h] [ebp-18h]
  SdsTypeHeaderCandidate target_type; // [esp+18h] [ebp-14h] BYREF
  char *parameter_record; // [esp+20h] [ebp-Ch]
  int member_offset; // [esp+24h] [ebp-8h]
  int alignment_or_low_offset; // [esp+28h] [ebp-4h]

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
    if ( opt_36 && alignment_or_low_offset == 4 )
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
    if ( opt_50_dialect
      && nominal_record_unflagged()
      && is_struct_or_union_type(type_header)
      && (function_descriptor = (void *)ccm_function_descriptor(type_header), cxx_type_has_outermost_scope(function_descriptor, &cxx_class_depth)) )
    {
      *byte_count += ccm_internal_object_unit;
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
