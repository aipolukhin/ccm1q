/* List lifetime bindings awaiting allocation and already allocated. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
extern int __cdecl dump_lifetime_binding(const SdsSourceBinding *);
extern SdsSourceBinding *ccm1q_cost_head;
extern SdsSourceBinding *allocation_list_head;
int dump_binding_allocations(void);

int dump_binding_allocations(void)
{
    lib_printf("\n\n============   Lifetime list - consider ===============\n");
    for (const SdsSourceBinding *binding = ccm1q_cost_head; binding; binding = binding->next_in_cost_order) {
        if (!(binding->binding_flags & 1))
            dump_lifetime_binding(binding);
    }
    lib_printf("\n\n============   Lifetime list - allocated ===============\n");
    for (const SdsSourceBinding *binding = allocation_list_head; binding; binding = binding->pending_next)
        dump_lifetime_binding(binding);
    return lib_printf("====== Lifetime list - end =======\n");
}
