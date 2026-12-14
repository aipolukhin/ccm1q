#ifndef CCM1Q_M68K_CONDITIONS_H
#define CCM1Q_M68K_CONDITIONS_H

#include "../compiler_records.h"

int test_condition(SdsExpression *node, int *jump_labels);

int condition_code(SdsExpression *condition, int *jump_labels);

#endif
