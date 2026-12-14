/* Encode formal parameter types into the object-file name suffix. */
#include "compiler_abi.h"
#include "declarator_types.h"
#include "object_type_encoding.h"
#include "type_queries.h"
#include "record_copy.h"
#include "options_file.h"
#include "symbol_kinds.h"

SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int lib_strcmp(const char *first, const char *second);
extern char encoded_argument_object_name[];

enum {
  ARGUMENT_CODE_DERIVED_TYPE = 0x10,
  ARGUMENT_CODE_VARIADIC = 0x20,
  ARGUMENT_CODE_IMPLICIT_OBJECT = 0x0b,
  ARGUMENT_CODE_COMPLEX_DERIVATION = 1,
  ARGUMENT_ARRAY_LENGTH_BYTES = 4,
  ARGUMENT_ARRAY_LENGTH_SHIFT = 7,
  ARGUMENT_ARRAY_LENGTH_MASK = (1 << ARGUMENT_ARRAY_LENGTH_SHIFT) - 1
};

static int encode_parameter_derivations(SdsTypeHeader *type, unsigned char *buffer,
                                        int offset, int capacity, int require_formals)
{
  int include_array_extent = 0;
  int kind;

  while ((kind = ccm_derivation_kind(type)) != 0) {
    if (kind & (SDS_DERIVATION_REFERENCE | SDS_DERIVATION_MEMBER_POINTER)) {
      if (offset >= capacity)
        return -1;
      buffer[offset++] = ARGUMENT_CODE_COMPLEX_DERIVATION;
    }
    if (offset >= capacity)
      return -1;
    buffer[offset++] = kind;

    if (kind & SDS_DERIVATION_POINTER) {
      include_array_extent = 1;
    } else if (kind == SDS_DERIVATION_ARRAY) {
      unsigned int extent = 0;
      SdsTypeHeader element;
      int shift;

      if (offset + ARGUMENT_ARRAY_LENGTH_BYTES > capacity)
        return -1;
      ccm_header_base_step(type, &element);
      if (include_array_extent) {
        int bytes = ccm_header_mode_word(type);
        extent = bytes / backend_type_size_bytes(&element);
      }
      for (shift = (ARGUMENT_ARRAY_LENGTH_BYTES - 1) * ARGUMENT_ARRAY_LENGTH_SHIFT;
           shift >= 0; shift -= ARGUMENT_ARRAY_LENGTH_SHIFT)
        buffer[offset++] = (extent >> shift) & ARGUMENT_ARRAY_LENGTH_MASK;
      include_array_extent = 1;
    } else if (kind & SDS_DERIVATION_REFERENCE) {
      if (offset >= capacity)
        return -1;
      buffer[offset++] = 0;
      include_array_extent = 1;
    } else if (kind & SDS_DERIVATION_MEMBER_POINTER) {
      SdsSymbol *owner = (SdsSymbol *)struct_descriptor(type);

      offset = encode_class_name(owner, (char *)buffer, offset, capacity);
      if (offset < 0)
        return -1;
      include_array_extent = 1;
    } else {
      SdsFunctionDescriptor *function = (SdsFunctionDescriptor *)ccm_function_descriptor(type);

      offset = encode_argument_types(function, buffer, offset, capacity, require_formals);
      if (offset < 0)
        return -1;
      include_array_extent = 0;
    }
    ccm_header_base_step(type, type);
  }

  if (offset >= capacity)
    return -1;
  buffer[offset++] = 0;
  return offset;
}

int encode_argument_types(const SdsFunctionDescriptor *function, unsigned char *buffer,
                          int offset, int capacity, int require_formals)
{
  const SdsSymbol *implicit_object = 0;
  SdsSymbol *cursor;
  unsigned int ending = 0;

  if (offset < 0)
    return -1;
  if (function->flags_and_parameter_count & SDS_FUNCTION_UNCHECKED_PARAMETERS) {
    if (require_formals || offset >= capacity)
      return -1;
    buffer[offset++] = 0;
    return offset;
  }

  cursor = (SdsSymbol *)function;
  for (;;) {
    int code;
    int base_kind;

    next_parameter_record(&cursor, &cursor);
    if (!cursor)
      return -1;
    if (cursor->record_class == SDS_SYMBOL_FORMAL_END)
      break;
    if (compiler_options.dialect && !lib_strcmp(cursor->name, encoded_argument_object_name)) {
      implicit_object = cursor;
      continue;
    }

    code = cursor->type_header.kind_qualifiers;
    if ((code & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS) &&
        (code & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR)
      code ^= CCM1Q_TYPE_BASE_MASK;
    if (cursor->type_header.derivation_count)
      code |= ARGUMENT_CODE_DERIVED_TYPE;
    else
      code &= ~ARGUMENT_CODE_DERIVED_TYPE;
    if (offset >= capacity)
      return -1;
    buffer[offset++] = code;

    base_kind = code & CCM1Q_TYPE_BASE_MASK;
    if (base_kind == CCM1Q_TYPE_KIND_ENUM || base_kind == CCM1Q_TYPE_KIND_STRUCT ||
        base_kind == CCM1Q_TYPE_KIND_UNION) {
      SdsTypeHeader base;
      SdsSymbol *tag;

      copy_type_header(&base, &cursor->type_header);
      while (base.derivation_count)
        ccm_header_base_step(&base, &base);
      tag = (SdsSymbol *)struct_descriptor(&base);
      offset = encode_class_name(tag, (char *)buffer, offset, capacity);
      if (offset < 0)
        return -1;
    }
    if (code & ARGUMENT_CODE_DERIVED_TYPE) {
      SdsTypeHeader derived;

      copy_type_header(&derived, &cursor->type_header);
      offset = encode_parameter_derivations(&derived, buffer, offset, capacity, require_formals);
      if (offset < 0)
        return -1;
    }
  }

  if (offset >= capacity)
    return -1;
  if (implicit_object) {
    ending = implicit_object->type_header.kind_qualifiers & (CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE);
    if (ending)
      ending |= ARGUMENT_CODE_IMPLICIT_OBJECT;
  }
  if (cursor->formal_parameter_flags & SDS_FORMAL_VARIADIC)
    ending |= ARGUMENT_CODE_VARIADIC;
  buffer[offset++] = ending;
  return offset;
}
