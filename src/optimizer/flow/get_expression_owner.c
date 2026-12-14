#include "expression_operands.h"
#include "flow_lists.h"
#include "instruction_rules.h"
#include "memory_options.h"
#include "object_uses.h"
#include "symbol_kinds.h"

char ccm_template_error(char *message);
unsigned int ccm_header_grouping_key(SdsTypeHeader *type);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int backend_type_class(SdsTypeHeader *type);
int ccm_source_lookup(SdsSourceVariableAnalysis *variable, int require_register_lookup, int force_policy);
extern SdsVirtualPool *ccm_owner_pool;
extern char ccm_missing_owner_source[];
extern char ccm_bad_owner_expression[];

static void classify_variable_owner(SdsSourceScopeOwner *owner, SdsSymbol *symbol)
{
  owner->owner_flags |= SDS_OWNER_MORTAL;
  if (owner->promotion_expression->opcode != EXPR_VARIABLE) {
    ccm_template_error(ccm_bad_owner_expression);
    return;
  }
  if (!symbol)
    ccm_template_error(ccm_missing_owner_source);
  if (symbol->flags & SDS_SYMBOL_FORMAL_PARAMETER) {
    owner->owner_flags |= SDS_OWNER_ARGUMENT;
    owner->argument_frame_offset = symbol->payload;
  }
  if (ccm_source_lookup(owner->source_analysis_or_payload, 0, 1)) {
    owner->memory_alias_class = 0;
    owner->grouping_key = ccm_header_grouping_key(&symbol->type_header);
  } else {
    SdsTypeHeader element_type = symbol->type_header;
    while (backend_type_class(&element_type) == M68K_TYPE_CLASS_ARRAY)
      ccm_header_base_step(&element_type, &element_type);
    owner->memory_alias_class = backend_type_class(&element_type);
    owner->grouping_key = 0;
  }
}

SdsSourceScopeOwner *get_expression_owner(SdsExpression *expression, signed char flags, void *source_record)
{
  unsigned int identity = ccm_expression_identity(expression);
  for (SdsSourceScopeOwner *owner = expression_owner_bucket(identity); owner;
       owner = owner->next_in_identity_bucket) {
    int compatible_flags = !owner->owner_flags || !flags ||
                           ((signed char)owner->owner_flags & flags) == flags;
    if (compatible_flags && owner->expression_identity == identity &&
        same_expression(expression, owner->promotion_expression))
      return owner;
  }

  SdsSourceScopeOwner *owner = allocate_expression_owner();
  owner->ordinal = assign_owner_ordinal(owner);
  if (owner->ordinal == (unsigned int)-1) {
    vfree(ccm_owner_pool, (unsigned int)owner);
    return 0;
  }
  if (flags & SDS_OWNER_VARIANT)
    owner->membership_index = assign_owner_membership(owner);
  owner->promotion_expression = expression;
  owner->owner_flags = flags;
  owner->expression_identity = identity;
  owner->source_analysis_or_payload = source_record;
  owner->location_event_index = (unsigned int)-1;
  owner->selected_register = -1;
  owner->first_binding = 0;
  owner->second_binding = 0;
  owner->reserved_owner_state = 0;
  owner->reserved_binding_state = 0;
  owner->related_records = 0;

  if (flags & SDS_OWNER_VARIANT) {
    classify_variable_owner(owner, source_record);
  } else {
    owner->grouping_key = ccm_header_grouping_key(&expression->type_header);
    owner->memory_alias_class = 0;
    owner->promotion_expression = copy_expression_tree(expression);
  }
  link_expression_owner(owner, identity);
  return owner;
}
