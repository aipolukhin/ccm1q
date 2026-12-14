#ifndef CCM1Q_TEMPLATE_OUTPUT_H
#define CCM1Q_TEMPLATE_OUTPUT_H

#include "../compiler_records.h"

enum {
    SDS_TEMPLATE_BUFFER_SIZE = 1024,
    SDS_TEMPLATE_TEMPORARY_LIMIT = 9,
    SDS_TEMPLATE_NAME_COUNT = 4
};

#ifndef CCM1Q_DATA_SECTION
extern char asm_template_buffer[SDS_TEMPLATE_BUFFER_SIZE];
extern char *asm_template_cursor;
extern char *branch_condition_text;
extern SdsExpression *ccm_current_node;
extern SdsInstructionRule *ccm_current_rule;
extern char *ccm_left_operand;
extern char *ccm_right_operand;
extern int ccm_temporary_count;
extern SdsInstructionRule **ccm_selected_temporaries;
extern int ccm_internal_name_ids[SDS_TEMPLATE_NAME_COUNT];
#endif

unsigned int backend_expand_rule_template(SdsInstructionRule *rule, SdsExpression *node,
                                          unsigned int excluded_mask, char *left, char *right);
char *sds_replace(const char *text, int target_region, int skip_quoted_text);
const char *ccm_skip_fragment(const char *text, int selector);
char *ccm_edit_displacement(unsigned int displacement, char *operand, char **end,
                            const char *limit);
void ccm_edit_address_fragment(const char *source, int source_length, char *operand, char **end,
                               const char *limit);

#endif
