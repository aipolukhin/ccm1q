#include "driver_registers.h"

int __cdecl global_register_number(const char *variable_name)
{
    for (const ReservedRegister *entry = reserved_register_specs; entry->register_index >= 0; ++entry) {
        if (entry->name && !lib_strcmp(entry->name, variable_name)) {
            return entry->register_index;
        }
    }
    return -1;
}
