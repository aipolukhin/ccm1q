/* 0047fe10 cxx_reinsert_deferred_parameters (READ: IDA. Reinsert the deferred definition parameter symbols into their saved hash scopes until the parameter-list sentinel.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *symbol) __asm__("FUN_0042ffa2");
extern short __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *symbol, short insertion_scope) __asm__("FUN_0042ff5d");
int __cdecl cxx_reinsert_deferred_parameters(SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fe10");

int __cdecl cxx_reinsert_deferred_parameters(SdsNominalRecordCandidate *function_record)
{
    SdsNominalRecordCandidate *parameter = (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_record->type_header_18);
    for (;;) {
        int record_class = (*next_parameter_record(&parameter, &parameter))->record_class_14;
        if (record_class == 's')
            return record_class;
        unlink_internal_symbol_from_hash(parameter);
        cxx_insert_symbol_at_scope(parameter, (short)cxx_symbol_scope_id(parameter));
    }
}
