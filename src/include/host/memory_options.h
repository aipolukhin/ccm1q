#ifndef CCM1Q_MEMORY_OPTIONS_H
#define CCM1Q_MEMORY_OPTIONS_H

/* Original pool records at default_pool_options and fixed_pool_options, consumed by vopen. */
typedef struct {
  unsigned short block_size;
  unsigned short buffers_per_set;
  unsigned char set_count;
  unsigned char reserved;
} SdsVirtualPoolOptions;

/* vopen stores this callback at offset 0x24 in the x86 pool descriptor. */
typedef void (__cdecl *SdsVirtualPoolLimitHandler)(void);

/* vopen builds this 40-byte descriptor. Each group points to one buffer-pointer
 * array. current_slot identifies a buffer in that group's array. */
typedef struct SdsVirtualPool {
  char tag;
  unsigned char pool_flags;
  unsigned char buffer_shift;
  unsigned char group_shift;
  unsigned char buffer_index_mask;
  unsigned char unknown_05;
  unsigned short buffer_offset_mask;
  unsigned char buffers_per_group;
  unsigned char unknown_09;
  unsigned short group_capacity;
  unsigned short buffer_bytes;
  unsigned short group_limit_mask;
  unsigned short allocated_groups;
  unsigned short unknown_12;
  unsigned short current_group;
  unsigned short used_bytes;
  unsigned char current_buffer;
  unsigned char cursor_flags;
  unsigned short unknown_1a;
  char **current_slot;
  char ***groups;
  SdsVirtualPoolLimitHandler on_limit;
} SdsVirtualPool;

_Static_assert(sizeof(SdsVirtualPool) == 40
               && __builtin_offsetof(SdsVirtualPool, group_capacity) == 0x0a
               && __builtin_offsetof(SdsVirtualPool, current_group) == 0x14
               && __builtin_offsetof(SdsVirtualPool, current_buffer) == 0x18
               && __builtin_offsetof(SdsVirtualPool, current_slot) == 0x1c
               && __builtin_offsetof(SdsVirtualPool, groups) == 0x20
               && __builtin_offsetof(SdsVirtualPool, on_limit) == 0x24, "SDS virtual pool");


/* Original option-group table at memory_option_groups and its entries at memory_options. */
typedef struct {
  char *name;
  void *destination;
  char *specified;
  char *append_mode;
  unsigned short flags;
} SdsMultiOptionEntry;

typedef struct {
  char letter;
  char assignment_separator;
  char append_prefix;
  char list_separator;
  char *(__cdecl *find_separator)(char *);
  SdsMultiOptionEntry *entries;
} SdsMultiOptionGroup;

enum {
  SDS_OPTION_DEFAULT = 0x0001,
  SDS_OPTION_REPEATABLE = 0x0002,
  SDS_OPTION_VALUE_OPTIONAL = 0x0004,
  SDS_OPTION_BYTE = 0x0008,
  SDS_OPTION_WORD = 0x0010,
  SDS_OPTION_DWORD = 0x0020,
  SDS_OPTION_BOOLEAN = 0x0040,
  SDS_OPTION_KM_SUFFIX = 0x0080,
  SDS_OPTION_SPECIFIED = 0x8000
};

_Static_assert(sizeof(SdsVirtualPoolOptions) == 6, "SDS virtual pool record");
_Static_assert(sizeof(SdsMultiOptionEntry) == 20
               && __builtin_offsetof(SdsMultiOptionEntry, flags) == 16, "SDS option entry");
_Static_assert(sizeof(SdsMultiOptionGroup) == 12
               && __builtin_offsetof(SdsMultiOptionGroup, entries) == 8, "SDS option group");

#endif
