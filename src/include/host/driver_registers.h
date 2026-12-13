#ifndef CCM1Q_DRIVER_REGISTERS_H
#define CCM1Q_DRIVER_REGISTERS_H

enum { TARGET_REGISTER_COUNT = 24, REGISTER_RESERVATION_LIMIT = 16 };

typedef struct {
    int register_index;
    const char *name;
} ReservedRegister;

extern ReservedRegister reserved_register_specs[REGISTER_RESERVATION_LIMIT + 1];

int __cdecl lib_strcmp(const char *left, const char *right);
int __cdecl global_register_number(const char *variable_name);

#endif
