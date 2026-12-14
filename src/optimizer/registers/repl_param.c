#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "function_codegen.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

extern char str_repl_param[];
extern int frame_link_bytes;
void get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);
extern char str_repl_param_2[];
int argument_promotion_code(SdsTypeHeader *type_header);
void repl_param(SdsAction *parameter_context)
{
  SdsExpression *parameter_address;
  SdsExpression *register_assignment;
  SdsExpression *parameter_home_address;
  SdsExpression *passed_address;
  SdsExpression *passed_value;
  SdsExpression *promoted_assignment;
  SdsTypeHeader promoted_type = {0};
  SdsExpression *parameter_target;
  SdsTypeHeader target_type;
  SdsExpression *converted_value;
  SdsExpression *register_target;
  SdsExpression *parameter_read;
  SdsAction *context;
  signed char location_class[4];
  struct SdsAction *entry_action;
  SdsSourceVariableAnalysis *parameter_analysis;
  SdsSourceVariableAnalysis *source_analysis;
  unsigned int location_value;
  struct SdsAction *next;

  context = parameter_context;
  source_analysis = (SdsSourceVariableAnalysis *)parameter_context->payload;
  if ( !source_analysis )
    report_internal_error(str_repl_param);
  if ( frame_pointer_mode == SDS_FRAME_STACK_BYTE_DISPLACEMENT || frame_pointer_mode == SDS_FRAME_STACK_WORD_DISPLACEMENT )
    source_analysis->parameter_offset -= frame_link_bytes;
  if ( source_analysis->storage_class == 102 )
  {
    get_local_data(source_analysis, 0, location_class, &location_value);
  }
  else
  {
    location_class[0] = source_analysis->storage_class;
    location_value = source_analysis->storage_value;
  }
  parameter_analysis = source_analysis;
  next = context->next;
  if ( !next )
    report_internal_error(str_repl_param_2);
  entry_action = next;
  next->source_statement = 0;
  if ( location_class[0] )
  {
    if ( entry_action->kind == SDS_ACTION_NO_OP )
    {
      if ( location_class[0] == 97 )
      {
        entry_action->kind = SDS_ACTION_ASSIGN_PARAMETER;
        register_target = make_register_node(location_value, &parameter_analysis->type_header);
        parameter_address = frame_off(parameter_analysis->parameter_offset, &parameter_analysis->type_header);
        parameter_read = make_indirection(parameter_address);
        register_assignment = make_assignment(EXPR_ASSIGN, register_target, parameter_read);
        entry_action->payload = (unsigned int)register_assignment;
      }
    }
    else if ( entry_action->kind == SDS_ACTION_CONVERT_PARAMETER )
    {
      copy_type_header(&target_type, &parameter_analysis->type_header.kind_qualifiers);
      promoted_type.kind_qualifiers = argument_promotion_code(&target_type);
      if ( location_class[0] == 97 )
      {
        parameter_target = make_register_node(location_value, &target_type);
      }
      else
      {
        parameter_home_address = frame_off(source_analysis->parameter_offset, &target_type);
        parameter_target = make_indirection(parameter_home_address);
      }
      passed_address = frame_off(source_analysis->parameter_offset, &promoted_type);
      passed_value = make_indirection(passed_address);
      converted_value = backend_convert_expression_type(passed_value, &target_type);
      entry_action->kind = SDS_ACTION_ASSIGN_PARAMETER;
      promoted_assignment = make_assignment(EXPR_ASSIGN, parameter_target, converted_value);
      entry_action->payload = (unsigned int)promoted_assignment;
    }
  }
  else
  {
    entry_action->kind = SDS_ACTION_NO_OP;
  }
}
