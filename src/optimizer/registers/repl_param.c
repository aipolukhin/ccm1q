#include "compiler_abi.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_repl_param[];
extern int frame_link_bytes;
extern char frame_pointer_mode;
extern void __cdecl get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);
extern char str_repl_param_2[];
extern int __cdecl make_register_node(int, unsigned int *);
extern int __cdecl frame_off(int, int);
extern int __cdecl make_indirection(unsigned char *);
extern unsigned int __cdecl make_assignment(int, int, SdsExpression *node);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl argument_promotion_code(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
void __cdecl repl_param(SdsAction *parameter_context);

void __cdecl repl_param(SdsAction *parameter_context)
{
  unsigned char *parameter_address;
  unsigned int register_assignment;
  unsigned char *parameter_home_address;
  unsigned char *passed_address;
  SdsExpression *passed_value;
  unsigned int promoted_assignment;
  unsigned char promoted_type[8];
  int parameter_target;
  SdsTypeHeader target_type;
  SdsExpression *converted_value;
  int register_target;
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
    ccm_template_error(str_repl_param);
  if ( frame_pointer_mode == 1 || frame_pointer_mode == 2 )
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
    ccm_template_error(str_repl_param_2);
  entry_action = next;
  next->source_statement = 0;
  if ( location_class[0] )
  {
    if ( entry_action->kind == SDS_ACTION_NO_OP )
    {
      if ( location_class[0] == 97 )
      {
        entry_action->kind = SDS_ACTION_ASSIGN_PARAMETER;
        register_target = make_register_node(location_value, &parameter_analysis->type_header.kind_qualifiers);
        parameter_address = (unsigned char *)frame_off(parameter_analysis->parameter_offset, (int)&parameter_analysis->type_header);
        parameter_read = (SdsExpression *)make_indirection(parameter_address);
        register_assignment = make_assignment(EXPR_ASSIGN, register_target, parameter_read);
        entry_action->payload = register_assignment;
      }
    }
    else if ( entry_action->kind == SDS_ACTION_CONVERT_PARAMETER )
    {
      copy_words8(&target_type, &parameter_analysis->type_header.kind_qualifiers);
      promoted_type[0] = argument_promotion_code(&target_type);
      promoted_type[1] = 0;
      if ( location_class[0] == 97 )
      {
        parameter_target = make_register_node(location_value, &target_type);
      }
      else
      {
        parameter_home_address = (unsigned char *)frame_off(source_analysis->parameter_offset, (int)&target_type);
        parameter_target = make_indirection(parameter_home_address);
      }
      passed_address = (unsigned char *)frame_off(source_analysis->parameter_offset, (int)promoted_type);
      passed_value = (SdsExpression *)make_indirection(passed_address);
      converted_value = backend_convert_expression_type(passed_value, &target_type);
      entry_action->kind = SDS_ACTION_ASSIGN_PARAMETER;
      promoted_assignment = make_assignment(EXPR_ASSIGN, parameter_target, converted_value);
      entry_action->payload = promoted_assignment;
    }
  }
  else
  {
    entry_action->kind = SDS_ACTION_NO_OP;
  }
}
