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
int header_is_byte_pointer(SdsTypeHeader *type_header);
int pointer_access_is_volatile(SdsTypeHeader *type_header);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask,
                       unsigned int derived_kind_mask);
int is_struct_or_union_type(const void *record);
int ccm_header_is_floating(const void *record);
int ccm_header_is_integer(const void *record);
int type_base_code(const void *record);
const char *describe_type_text(const SdsTypeHeader *type);
const char *describe_type_for_message(const SdsTypeHeader *type);
int type_is_aggregate_or_function(const SdsTypeHeader *type);
/* The current derivation holds a bound, encoded mode or record pointer. */
static inline const SdsDerivationEntry *current_type_derivation(const SdsTypeHeader *type)
{
  return &type->derivation_table[type->derivation_index];
}

static inline SdsSymbol *type_derivation_symbol(const SdsTypeHeader *type)
{
  return current_type_derivation(type)->symbol_record;
}

static inline SdsTypeDescriptor *type_derivation_record(const SdsTypeHeader *type)
{
  return current_type_derivation(type)->type_record;
}

static inline SdsFunctionDescriptor *function_type_descriptor(const SdsTypeHeader *type)
{
  return current_type_derivation(type)->function_descriptor;
}

unsigned int type_derivation_word(const SdsTypeHeader *type);
SdsDerivationEntry *allocate_derivation_table(int entry_count);
SdsDerivationEntry *implicit_function_derivations(void);
int function_pointer_conversion_check(const SdsTypeHeader *target, const SdsTypeHeader *source,
                                      char **warning_out);
char narrow_comparison_type(unsigned char *qualifiers, int constant, int constant_unsigned, char other_kind);
int types_assignable(const void *target_header, const void *source_header, int mode);

void clear_qualifiers(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask);
void add_type_qualifier(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask);

int backend_type_class(SdsTypeHeader *type_header);
int backend_type_size_bytes(SdsTypeHeader *type_header);
int type_alignment(SdsTypeHeader *type_header);
int backend_query_type_selector(SdsTypeHeader *type_header);
int base_type_is_array(const void *type_header);
int derivation_has_kind16(const void *type_header);
int header_is_scalar(SdsTypeHeader *type_header);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
int types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
int class_size_bytes(unsigned int type_class);
unsigned int ccm_adjust_constant_bits(int value, SdsTypeHeader *type_header);
void make_tagged_type(SdsTypeHeader *type, const SdsSymbol *tag);

int plain_tagged_type(const SdsTypeHeader *type);

void copy_derivations(SdsDerivationEntry *destination, const SdsDerivationEntry *source,
                      int entry_count);
int unset_or_equal(const SdsTypeDescriptor *left, const SdsTypeDescriptor *right);

#endif
