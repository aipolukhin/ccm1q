#ifndef CCM1Q_MEMORY_OPTIONS_H
#define CCM1Q_MEMORY_OPTIONS_H
/* Pool configuration read by vopen. */
typedef struct {
  unsigned short block_size;
  unsigned short buffers_per_set;
  unsigned char set_count;
  unsigned char reserved;
} SdsVirtualPoolOptions;

enum SdsVirtualPoolKind {
  SDS_POOL_TOKEN,
  SDS_POOL_SYMBOL,
  SDS_POOL_EXPRESSION,
  SDS_POOL_TYPE_PART,
  SDS_POOL_BLOCK_PART,
  SDS_POOL_SAVED_TOKEN,
  SDS_POOL_ACTION_PART,
  SDS_POOL_PREDECESSOR,
  SDS_POOL_INDEX,
  SDS_POOL_ASSIGNMENT,
  SDS_POOL_BITMAP,
  SDS_POOL_LOOP,
  SDS_POOL_MEMBER,
  SDS_POOL_OWNER,
  SDS_POOL_OBJECT_REFERENCE,
  SDS_POOL_TAIL_MERGE,
  SDS_POOL_COUNT
};

typedef void (*SdsVirtualPoolLimitHandler)(void);

/* vopen builds this 40-byte descriptor. Each group points to one buffer-pointer
 * array. current_slot identifies a buffer in that group's array. */
typedef struct SdsVirtualPool {
  char tag;
  unsigned char pool_flags;
  unsigned char buffer_shift;
  unsigned char group_shift;
  unsigned char buffer_index_mask;
  unsigned char index_mask_padding;
  unsigned short buffer_offset_mask;
  unsigned char buffers_per_group;
  unsigned char group_size_padding;
  unsigned short group_capacity;
  unsigned short buffer_bytes;
  unsigned short group_limit_mask;
  unsigned short allocated_groups;
  unsigned short group_cursor_storage;
  unsigned short current_group;
  unsigned short used_bytes;
  unsigned char current_buffer;
  unsigned char cursor_flags;
  unsigned short cursor_alignment;
  char **current_slot;
  char ***groups;
  SdsVirtualPoolLimitHandler on_limit;
} SdsVirtualPool;

SdsVirtualPool *vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit);
int bufd_ptrs(SdsVirtualPool *pool, short requested_bytes);
int vfree(SdsVirtualPool *pool, unsigned int address);
void free_virtual_space(SdsVirtualPool *pool);

_Static_assert(sizeof(SdsVirtualPool) == 40
               && __builtin_offsetof(SdsVirtualPool, group_capacity) == 0x0a
               && __builtin_offsetof(SdsVirtualPool, current_group) == 0x14
               && __builtin_offsetof(SdsVirtualPool, current_buffer) == 0x18
               && __builtin_offsetof(SdsVirtualPool, current_slot) == 0x1c
               && __builtin_offsetof(SdsVirtualPool, groups) == 0x20
               && __builtin_offsetof(SdsVirtualPool, on_limit) == 0x24, "SDS virtual pool");


/* Configuration for a group of options with a common syntax. */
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
  char *(*find_separator)(char *);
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

void *malloc_or_fatal(unsigned int size);

#endif
