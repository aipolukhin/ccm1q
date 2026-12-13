/* Reinsert the deferred definition parameter symbols into their saved hash scopes until the parameter-list sentinel. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *symbol);
extern short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *symbol, short insertion_scope);
int __cdecl cxx_reinsert_deferred_parameters(SdsSymbol *function_record);

int __cdecl cxx_reinsert_deferred_parameters(SdsSymbol *function_record)
{
    SdsSymbol *parameter = (SdsSymbol *)ccm_function_descriptor(&function_record->type_header);
    for (;;) {
        int record_class = (*next_parameter_record(&parameter, &parameter))->record_class;
        if (record_class == 's')
            return record_class;
        unlink_internal_symbol_from_hash(parameter);
        cxx_insert_symbol_at_scope(parameter, (short)cxx_symbol_scope_id(parameter));
    }
}
