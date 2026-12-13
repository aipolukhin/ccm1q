#include "compiler_abi.h"
#include "options_file.h"

enum { DECLARATOR_ROW_CAPACITY = 64 };

/* The final derivation row shares the source header during error recovery. */
typedef union SdsDeclaratorWorkspace {
  SdsDerivationEntry rows[DECLARATOR_ROW_CAPACITY + 1];
  struct {
    SdsDerivationEntry declarator_rows[DECLARATOR_ROW_CAPACITY];
    SdsTypeHeader source;
  } input;
} SdsDeclaratorWorkspace;

_Static_assert(__builtin_offsetof(SdsDeclaratorWorkspace, input.source) ==
               DECLARATOR_ROW_CAPACITY * sizeof(SdsDerivationEntry),
               "declarator recovery row layout");
_Static_assert(sizeof(SdsDeclaratorWorkspace) ==
               (DECLARATOR_ROW_CAPACITY + 1) * sizeof(SdsDerivationEntry),
               "declarator workspace layout");

extern int cxx_scope_qualifier;
extern int cxx_lookup_pending;
extern int cxx_destructor_seen;
void parse_declarator(SdsDerivationEntry *rows, int *row_count, int capacity, int flags);
int ccm_derivation_kind(SdsTypeHeader *type_header);
SdsSymbol *cxx_member_function_scope(const SdsDerivationEntry *, int);
void cxx_bind_member_function_type(SdsTypeHeader *, SdsSymbol *);
unsigned int unmark_parameters(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
int ccm_raw_template_message(char *Source);
extern char str_type_declaration_nested_too_deep[];
extern short ccm_type_widths[];
extern char str_functions_cannot_return_arrays[];
extern char str_functions_cannot_return_function[];
extern char str_total_array_size_is_too_large[];
extern char str_arrays_of_functions_not_allowed[];
extern char str_array_of_references_not_allowed[];
extern char str_pointer_to_reference_not_allowed[];
extern char str_reference_to_reference_not_allow[];
int member_function_pointer_bytes(const SdsTypeDescriptor *descriptor);
int member_pointer_bytes(SdsTypeDescriptor *descriptor);
extern short function_pointer_width;
extern short data_pointer_width;
int *allocate_derivation_table(int *, short);
extern void *derivation_cache[];
void *lib_memcpy(void *, const void *Src, size_t Size);
int slot_flag_or_empty(int);
int parse_declared_type(unsigned int *specifier_type, int declared_type, int declarator_flags)
{
  int derivation_kind;
  unsigned int function_descriptor_word;
  SdsTypeDescriptor *member_descriptor_word;
  unsigned int base_word;
  unsigned int base_kind;
  unsigned int bit_field_mode_word;
  SdsTypeDescriptor *aggregate_descriptor;
  int base_has_payload;
  int cache_key;
  int array_bytes;
  SdsTypeHeader destination;
  int row_count;
  int declarator_rows;
  SdsTypeDescriptor *descriptor;
  SdsDeclaratorWorkspace frame;
  const SdsTypeHeader *specifier = (const SdsTypeHeader *)specifier_type;
  SdsTypeHeader *declared = (SdsTypeHeader *)declared_type;
  int row_index;
  int element_bytes;

  row_count = 0;
  frame.input.source = *specifier;
  if ( compiler_options.dialect )
  {
    cxx_scope_qualifier = 0;
    cxx_lookup_pending = cxx_destructor_seen;
    cxx_destructor_seen = 0;
  }
  parse_declarator(frame.rows, &row_count, DECLARATOR_ROW_CAPACITY, declarator_flags);
  declarator_rows = row_count;
  while ( frame.input.source.derivation_count )
  {
    if ( row_count <= DECLARATOR_ROW_CAPACITY )
    {
      derivation_kind = ccm_derivation_kind(&frame.input.source);
      frame.rows[row_count].kind_or_flags = derivation_kind;
      if ( frame.rows[row_count].kind_or_flags == SDS_DERIVATION_FUNCTION )
      {
        if ( compiler_options.dialect && !row_count )
        {
          SdsSymbol *member_function_owner = cxx_member_function_scope(frame.rows, 0);
          if ( member_function_owner )
            cxx_bind_member_function_type(&frame.input.source, member_function_owner);
        }
        unmark_parameters(&frame.input.source);
        function_descriptor_word = ccm_function_descriptor(&frame.input.source);
        frame.rows[row_count].polymorphic_payload = function_descriptor_word;
      }
      else if ( (frame.rows[row_count].kind_or_flags & SDS_DERIVATION_MEMBER_POINTER) != 0 )
      {
        member_descriptor_word = struct_descriptor(&frame.input.source);
        frame.rows[row_count].polymorphic_payload = (unsigned int)(void *)member_descriptor_word;
      }
      else
      {
        if ( (frame.rows[row_count].kind_or_flags & SDS_DERIVATION_POINTER) != 0 )
        {
          ccm_header_base_step(&frame.input.source, &destination);
          base_word = ccm_function_descriptor(&destination);
        }
        else
        {
          base_word = ccm_header_mode_word(&frame.input.source);
        }
        frame.rows[row_count].polymorphic_payload = base_word;
      }
    }
    else
    {
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
      --row_count;
    }
    ccm_header_base_step(&frame.input.source, &frame.input.source);
    ++row_count;
  }
  declared->kind_qualifiers = specifier->kind_qualifiers;
  element_bytes = ccm_type_widths[specifier->kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
  base_kind = specifier->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  base_has_payload = base_kind >= CCM1Q_TYPE_KIND_ENUM && base_kind <= CCM1Q_TYPE_KIND_UNION;
  if ( base_has_payload )
  {
    if ( row_count > DECLARATOR_ROW_CAPACITY )
    {
      --row_count;
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
    }
    frame.rows[row_count].kind_or_flags = 0;
    if ( base_kind == CCM1Q_TYPE_KIND_BIT_FIELD )
    {
      bit_field_mode_word = ccm_header_mode_word(&frame.input.source);
      frame.rows[row_count].polymorphic_payload = bit_field_mode_word;
      element_bytes = 0;
    }
    else
    {
      aggregate_descriptor = struct_descriptor(&frame.input.source);
      frame.rows[row_count].polymorphic_payload = (unsigned int)(void *)aggregate_descriptor;
      if ( aggregate_descriptor )
        element_bytes = aggregate_descriptor->size;
      else
        element_bytes = 0;
    }
  }
  for ( row_index = row_count - 1; row_index >= 0; --row_index )
  {
    switch ( frame.rows[row_index].kind_or_flags )
    {
      case SDS_DERIVATION_FUNCTION:
        if ( row_index )
        {
          if ( frame.rows[row_index - 1].kind_or_flags == SDS_DERIVATION_ARRAY )
          {
            ccm_raw_template_message(str_functions_cannot_return_arrays);
            frame.rows[row_index - 1].kind_or_flags = 0;
          }
          else if ( frame.rows[row_index - 1].kind_or_flags == SDS_DERIVATION_FUNCTION )
          {
            element_bytes = 0;
            ccm_raw_template_message(str_functions_cannot_return_function);
          }
        }
        break;
      case SDS_DERIVATION_ARRAY:
        if ( row_index < declarator_rows )
        {
          array_bytes = element_bytes * frame.rows[row_index].polymorphic_payload;
          if ( array_bytes
            && (array_bytes < 0
             || element_bytes > array_bytes
             || (int)frame.rows[row_index].polymorphic_payload > array_bytes
             || frame.rows[row_index].polymorphic_payload != (unsigned int)(array_bytes / element_bytes)) )
          {
            ccm_raw_template_message(str_total_array_size_is_too_large);
            array_bytes = 1;
          }
          element_bytes = array_bytes;
          frame.rows[row_index].polymorphic_payload = array_bytes;
        }
        else
        {
          element_bytes = frame.rows[row_index].polymorphic_payload;
        }
        if ( row_index && frame.rows[row_index - 1].kind_or_flags == SDS_DERIVATION_FUNCTION )
          ccm_raw_template_message(str_arrays_of_functions_not_allowed);
        break;
      case SDS_DERIVATION_REFERENCE:
      case SDS_DERIVATION_REFERENCE | SDS_DERIVATION_CONST:
      case SDS_DERIVATION_REFERENCE | SDS_DERIVATION_VOLATILE:
      case SDS_DERIVATION_REFERENCE | SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE:
        if ( row_index )
        {
          if ( frame.rows[row_index - 1].kind_or_flags == SDS_DERIVATION_ARRAY )
          {
            ccm_raw_template_message(str_array_of_references_not_allowed);
            frame.rows[row_index].kind_or_flags ^= SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE;
          }
          else if ( (frame.rows[row_index - 1].kind_or_flags & (SDS_DERIVATION_POINTER | SDS_DERIVATION_MEMBER_POINTER)) != 0 )
          {
            ccm_raw_template_message(str_pointer_to_reference_not_allowed);
            frame.rows[row_index].kind_or_flags ^= SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE;
          }
          else if ( (frame.rows[row_index - 1].kind_or_flags & SDS_DERIVATION_REFERENCE) != 0 )
          {
            ccm_raw_template_message(str_reference_to_reference_not_allow);
            frame.rows[row_index].kind_or_flags ^= SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE;
            frame.rows[row_index - 1].kind_or_flags ^= SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE;
          }
        }
        goto select_pointer_width;
      case SDS_DERIVATION_MEMBER_POINTER:
      case SDS_DERIVATION_MEMBER_POINTER | SDS_DERIVATION_CONST:
      case SDS_DERIVATION_MEMBER_POINTER | SDS_DERIVATION_VOLATILE:
      case SDS_DERIVATION_MEMBER_POINTER | SDS_DERIVATION_CONST | SDS_DERIVATION_VOLATILE:
        descriptor = (SdsTypeDescriptor *)frame.rows[row_index].polymorphic_payload;
        if ( row_index + 1 < row_count && frame.rows[row_index + 1].kind_or_flags == SDS_DERIVATION_FUNCTION )
          element_bytes = member_function_pointer_bytes(descriptor);
        else
          element_bytes = member_pointer_bytes(descriptor);
        break;
      default:

select_pointer_width:
        if ( row_index + 1 < row_count && frame.rows[row_index + 1].kind_or_flags == SDS_DERIVATION_FUNCTION )
          element_bytes = function_pointer_width;
        else
          element_bytes = data_pointer_width;
        break;
    }
  }
  declared->derivation_count = row_count;
  declared->derivation_index = 0;
  row_index = base_has_payload + row_count;
  if ( base_has_payload + row_count )
  {
    if ( row_index <= 2 && slot_flag_or_empty((int)frame.rows) && (row_index == 1 || slot_flag_or_empty((int)&frame.rows[1])) )
    {
      cache_key = frame.rows[0].kind_or_flags;
      if ( row_index == 2 )
        cache_key = (16 * frame.rows[1].kind_or_flags) | frame.rows[0].kind_or_flags;
      if ( !derivation_cache[cache_key] )
      {
        allocate_derivation_table((int *)derivation_cache + cache_key, row_index);
        lib_memcpy(derivation_cache[cache_key], frame.rows, sizeof(frame.rows[0]) * row_index);
      }
      declared->derivation_table = derivation_cache[cache_key];
    }
    else
    {
      allocate_derivation_table((int *)&declared->derivation_table, row_index);
      lib_memcpy(declared->derivation_table, frame.rows, sizeof(frame.rows[0]) * row_index);
    }
  }
  return declarator_rows;
}
