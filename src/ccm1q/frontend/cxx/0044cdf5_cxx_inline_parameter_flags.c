/* 0044cdf5 cxx_inline_parameter_flags (READ: IDA. Returns statement flag 0x80 when the current return type, parameter list or options prevent inline treatment.) */
#include "ccm1q_raw.h"
extern char opt_73 __asm__("DAT_004be6b3");
extern int return_in_memory __asm__("DAT_004bd68c");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");

int __cdecl cxx_inline_parameter_flags(void) __asm__("FUN_0044cdf5");

int __cdecl cxx_inline_parameter_flags(void)
{
    if (!opt_73 || return_in_memory)
        return 0x80;
    if (header_is_pointer(&return_type)
        && derivation_kind_at(&return_type, 1) == 2)
        return 0x80;

    SdsNominalRecordCandidate *cursor =
        (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_type);
    for (;;) {
        SdsNominalRecordCandidate *parameter = *next_parameter_record(&cursor, &cursor);
        if (parameter->record_class_14 == 's')
            return (parameter->flags_04 & 1) ? 0x80 : 0;
        if (is_struct_or_union_type(&parameter->type_header_18)
            || derivation_has_kind16(&parameter->type_header_18))
            return 0x80;
    }
}
