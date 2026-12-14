#ifndef CCM1Q_TYPE_QUERIES_H
#define CCM1Q_TYPE_QUERIES_H

#include "../compiler_records.h"
#include "../ccm1q_types.h"

enum {
  SDS_BASE_CODE_INDIRECT = 0x100,
  SDS_BASE_CODE_FUNCTION = 0x200,
  SDS_BASE_CODE_ARRAY = 0x300
};

/* The queries accept a type header or a record that begins with one. */
int ccm_derivation_kind(const void *record);
int header_is_void(const void *record);
int header_is_bit_field(const void *record);
int header_is_pointer(const void *record);
int is_struct_or_union_type(const void *record);
int ccm_header_is_floating(const void *record);
int ccm_header_is_integer(const void *record);
int type_base_code(const void *record);
int type_is_aggregate_or_function(const SdsTypeHeader *type);
SdsDerivationEntry *allocate_derivation_table(int entry_count);
SdsDerivationEntry *implicit_function_derivations(void);
int function_pointer_conversion_check(const SdsTypeHeader *target, const SdsTypeHeader *source,
                                      char **warning_out);
char narrow_comparison_type(unsigned char *qualifiers, int constant, int constant_unsigned, char other_kind);
int types_assignable(const void *target_header, const void *source_header, int mode);

void clear_qualifiers(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask);
void add_type_qualifier(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask);

#endif
