#ifndef CCM1Q_DRIVER_MEMORY_H
#define CCM1Q_DRIVER_MEMORY_H

#include "memory_options.h"

void __cdecl read_memory_option(int letter, char *text);

extern long __cdecl lib_strtol(const char *, char **, int);
extern int *__cdecl power_of_two(int);
extern int __cdecl parse_memory_bytes(const char *, char **, int);
extern int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *);
extern void __cdecl resize_virtual_pool_options(int);
extern void __cdecl read_option_list(int, char *, const SdsMultiOptionGroup *);

extern SdsVirtualPoolOptions *virtual_pool_options;
extern SdsVirtualPoolOptions fixed_virtual_pool_options[];
extern const SdsMultiOptionGroup memory_option_groups[];
extern short pool_disk_disabled;
extern short pool_disk_option;
extern int minimum_pool_scale;
extern int requested_virtual_memory_limit;
extern int virtual_memory_limit;
extern char minimum_memory_selected;

extern char memory_number_suffix_error[];
extern char memory_scale_separator_error[];
extern char memory_scale_suffix_error[];
extern char explicit_memory_scale_power_error[];
extern char memory_scale_power_error[];
extern char minimum_scale_option_name[];
extern char memory_limit_too_low[];

#endif
