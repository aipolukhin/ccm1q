#include "compiler_abi.h"
#include "declarator_types.h"
#include "driver_streams.h"
#include "type_queries.h"
#include "symbol_kinds.h"
#include "cxx_parse_state.h"
#include "options_file.h"

extern short data_pointer_width;
int nominal_record_unflagged(void);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int cxx_type_has_outermost_scope(void *descriptor, void *reference_record);
extern SdsClassLookupState cxx_class_depth;
int argument_promotion_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
int low_part_offset(SdsTypeHeader *source_type, SdsTypeHeader *target_type);
int enum_kind_code(SdsTypeHeader *type_header);
extern int stack_alignment;
SdsAction *add_param_decl(SdsSourceVariableAnalysis *, int);
SdsAction *add_home_arg(int offset, const char *home_name);
extern char home_frames_wanted;
extern int home_frames_off;

int allocate_member_offset(
        int *byte_count,
        SdsTypeHeader *type_header,
        enum SdsMemberLayout layout,
        SdsSymbol *parameter)
{
  void *function_descriptor;
  int member_size;
  int actual_type_kind;
  int promoted_kind;
  SdsTypeHeader target_type;
  int member_offset;
  int alignment_or_low_offset;

  if ( layout == SDS_LAYOUT_UNION_MEMBER )
  {
    member_offset = 0;
    member_size = backend_type_size_bytes(type_header);
    if ( *byte_count < member_size )
      *byte_count = member_size;
  }
  else if ( layout == SDS_LAYOUT_STRUCT_MEMBER )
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
    promoted_kind = argument_promotion_code(type_header) & CCM1Q_TYPE_BASE_MASK;
    if ( promoted_kind )
    {
      actual_type_kind = type_base_code(type_header);
      if ( actual_type_kind != promoted_kind )
      {
        if ( actual_type_kind != CCM1Q_TYPE_KIND_ENUM || (actual_type_kind = enum_kind_code(type_header) & CCM1Q_TYPE_BASE_MASK, actual_type_kind != promoted_kind) )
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
    if (!home_frames_off && parameter) {
      if (layout == SDS_LAYOUT_PARAMETER) {
        add_param_decl((SdsSourceVariableAnalysis *)parameter, abs32(member_offset));
      } else if (home_frames_wanted && asm_output &&
                 (parameter->flags & SDS_SYMBOL_HAS_TYPE_RECORD) && parameter->name[0]) {
        add_home_arg(abs32(member_offset), parameter->name);
      }
    }
  }
  return member_offset;
}
