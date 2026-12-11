/* 004026d3. List lifetime bindings awaiting allocation and already allocated. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
extern int __cdecl dump_lifetime_binding(const SdsSourceBindingCandidate *) __asm__("FUN_00402778");
extern SdsSourceBindingCandidate *ccm1q_cost_head __asm__("DAT_004b7094");
extern SdsSourceBindingCandidate *allocation_list_head __asm__("DAT_004b7090");
int dump_binding_allocations(void) __asm__("FUN_004026d3");

int dump_binding_allocations(void)
{
    lib_printf("\n\n============   Lifetime list - consider ===============\n");
    for (const SdsSourceBindingCandidate *binding = ccm1q_cost_head; binding; binding = binding->next_in_cost_order) {
        if (!(binding->binding_flags & 1))
            dump_lifetime_binding(binding);
    }
    lib_printf("\n\n============   Lifetime list - allocated ===============\n");
    for (const SdsSourceBindingCandidate *binding = allocation_list_head; binding; binding = binding->pending_next_10)
        dump_lifetime_binding(binding);
    return lib_printf("====== Lifetime list - end =======\n");
}
