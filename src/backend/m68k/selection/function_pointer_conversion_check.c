#include "compiler_abi.h"
#include "type_queries.h"
#include "record_copy.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
unsigned int descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
int isfcncd(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char return_convention_mismatch_warning;
extern char differing_function_argument_size_warning;
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern char complete_source_argument_context[4];
extern char complete_target_argument_context[4];
extern char incomplete_function_argument_size_warning;
extern char empty_target_signature_context[4];
extern char empty_source_signature_context[8];
int function_pointer_conversion_check(const SdsTypeHeader *target_header, const SdsTypeHeader *source_header,
                                      char **warning_out)
{
  const SdsFunctionDescriptor *target_signature;
  const SdsFunctionDescriptor *source_signature;
  int source_has_prototype;
  SdsFunctionDescriptor *source_to_complete;
  SdsFunctionDescriptor *target_to_complete;
  SdsFunctionDescriptor *target_empty_signature;
  SdsFunctionDescriptor *source_empty_signature;
  unsigned int target_count;
  int source_kind;
  int target_kind;
  unsigned int source_count;
  int pointer_levels;
  int prototypes;
  SdsTypeHeader target_step;
  SdsTypeHeader source_step;

  copy_type_header(&target_step, target_header);
  copy_type_header(&source_step, source_header);
  pointer_levels = 2;
  while ( 1 )
  {
    if ( !target_step.derivation_count )
      return 0;
    target_kind = ccm_derivation_kind(&target_step);
    source_kind = ccm_derivation_kind(&source_step);
    if ( target_kind != source_kind && ((target_kind & SDS_DERIVATION_POINTER) == 0 || (source_kind & SDS_DERIVATION_POINTER) == 0) )
      return 0;
    if ( target_kind != SDS_DERIVATION_FUNCTION )
    {
      if ( target_kind == SDS_DERIVATION_ARRAY )
        return 0;
      if ( pointer_levels )
        --pointer_levels;
      goto descend_pointer_headers;
    }
    target_signature = (const SdsFunctionDescriptor *)ccm_function_descriptor(&target_step);
    target_count = descriptor_argument_count(target_signature);
    source_signature = (const SdsFunctionDescriptor *)ccm_function_descriptor(&source_step);
    source_count = descriptor_argument_count(source_signature);
    source_has_prototype = isfcncd(&source_step);
    prototypes = isfcncd(&target_step) + source_has_prototype;
    if ( !prototypes )
      return 0;
    if ( prototypes == 1 )
      break;
    if ( prototypes == 2 )
      goto compare_prototype_arguments;
descend_pointer_headers:
    ccm_header_base_step(&target_step, &target_step);
    ccm_header_base_step(&source_step, &source_step);
  }
  if ( source_count || target_count )
  {
    if ( !pointer_levels )
      return 0;
    *warning_out = &return_convention_mismatch_warning;
    return 3;
  }
compare_prototype_arguments:
  if ( target_count && source_count )
  {
    if ( !pointer_levels || source_count == target_count )
    {
      return 0;
    }
    else
    {
      *warning_out = &differing_function_argument_size_warning;
      return 3;
    }
  }
  else
  {
    if ( target_count )
    {
      source_to_complete = (SdsFunctionDescriptor *)ccm_function_descriptor(&source_step);
      ccm_set_descriptor_count(source_to_complete, target_count, complete_source_argument_context, 0);
    }
    else if ( source_count )
    {
      target_to_complete = (SdsFunctionDescriptor *)ccm_function_descriptor(&target_step);
      ccm_set_descriptor_count(target_to_complete, source_count, complete_target_argument_context, 0);
    }
    else
    {
      if ( prototypes == 2 )
      {
        *warning_out = &incomplete_function_argument_size_warning;
        return 3;
      }
      if ( isfcncd(&target_step) )
      {
        target_empty_signature = (SdsFunctionDescriptor *)ccm_function_descriptor(&target_step);
        ccm_set_descriptor_count(target_empty_signature, 0, empty_target_signature_context, 0);
      }
      else
      {
        source_empty_signature = (SdsFunctionDescriptor *)ccm_function_descriptor(&source_step);
        ccm_set_descriptor_count(source_empty_signature, 0, empty_source_signature_context, 0);
      }
    }
    return 0;
  }
}
