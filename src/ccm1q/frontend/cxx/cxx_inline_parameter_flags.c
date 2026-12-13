/* Returns statement flag 0x80 when the current return type, parameter list or options prevent inline treatment. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int return_in_memory;
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern SdsTypeHeader return_type;
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);

int __cdecl cxx_inline_parameter_flags(void);

int __cdecl cxx_inline_parameter_flags(void)
{
    if (!compiler_options.allow_inline_parameter_layout || return_in_memory)
        return 0x80;
    if (header_is_pointer(&return_type)
        && derivation_kind_at(&return_type, 1) == 2)
        return 0x80;

    SdsSymbol *cursor =
        (SdsSymbol *)ccm_function_descriptor(&function_type);
    for (;;) {
        SdsSymbol *parameter = *next_parameter_record(&cursor, &cursor);
        if (parameter->record_class == SDS_SYMBOL_FORMAL_END)
            return (parameter->formal_parameter_flags & 1) ? 0x80 : 0;
        if (is_struct_or_union_type(&parameter->type_header)
            || derivation_has_kind16(&parameter->type_header))
            return 0x80;
    }
}
