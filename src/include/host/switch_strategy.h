#ifndef CCM1Q_SWITCH_STRATEGY_H
#define CCM1Q_SWITCH_STRATEGY_H

typedef struct SdsSwitchCase {
  int value;
  int target;
} SdsSwitchCase;

typedef struct SdsSwitchCaseChunk {
  struct SdsSwitchCaseChunk *next;
  unsigned int count;
  SdsSwitchCase entries[];
} SdsSwitchCaseChunk;

typedef struct SdsSwitchCaseIterator {
  unsigned int case_index;
  SdsSwitchCaseChunk *chunk;
  unsigned int index_in_chunk;
  unsigned int table;
} SdsSwitchCaseIterator;

_Static_assert(sizeof(SdsSwitchCaseIterator) == 16, "switch case iterator size");
_Static_assert(__builtin_offsetof(SdsSwitchCaseChunk, entries) == 8, "switch case chunk header size");

SdsSwitchCaseIterator *__cdecl make_chunk_iterator(SdsSwitchCaseIterator *result,
    unsigned int table, unsigned int case_index);
SdsSwitchCaseIterator *__cdecl next_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator);
SdsSwitchCaseIterator *__cdecl previous_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator);
int __cdecl switch_case_value(const SdsSwitchCaseIterator *iterator);
int __cdecl switch_case_target(const SdsSwitchCaseIterator *iterator);
int __cdecl emit_binary_tree(unsigned int switch_info, const void *selector,
    SdsSwitchCaseIterator low, SdsSwitchCaseIterator high, int default_label,
    unsigned int low_bound, unsigned int high_bound, int shift);

enum SdsSwitchStrategyKind {
  SWITCH_LINEARU,
  SWITCH_DIRECT,
  SWITCH_LINEARS,
  SWITCH_BINARY,
  SWITCH_SEARCH_DIRECT,
  SWITCH_STRATEGY_COUNT,
};

enum {
  SWITCH_SUPPORTS_FREQUENCY_ORDER = 1,
  SWITCH_USES_DIRECT_TABLE = 2,
};

/* Five relocated 0x30-byte rows beginning at switch_strategies.
 * Callback results are discarded here. Keep the individual C signatures
 * and use the argument words starting at 0x1c for both calls.
 */
typedef union SdsSwitchCostRoutine {
  unsigned int (__cdecl *linearu)(int, int, unsigned int *, unsigned int *, int *);
  int (__cdecl *direct)(unsigned int *, int, unsigned int *, unsigned int *, int);
  unsigned int (__cdecl *linears)(unsigned int, int, unsigned int *, unsigned int *, int *);
  unsigned int *(__cdecl *binary)(unsigned int, int, unsigned int *, unsigned int *, int *);
  unsigned int (__cdecl *search_direct)(unsigned int *, int, unsigned int *, unsigned int *, int);
} SdsSwitchCostRoutine;

typedef union SdsSwitchEmitRoutine {
  void (__cdecl *linearu)(int, unsigned int *, unsigned int *);
  void (__cdecl *direct)(int, int, unsigned int *);
  int (__cdecl *with_result)(unsigned int, unsigned int *, unsigned int *);
  int (__cdecl *search_direct)(unsigned int *, unsigned int *, unsigned int *);
} SdsSwitchEmitRoutine;

typedef struct SdsSwitchStrategy {
  const char *name;
  SdsSwitchCostRoutine cost;
  SdsSwitchEmitRoutine emit;
  unsigned int flags;
  unsigned int space;
  unsigned int time;
  unsigned int score;
  int arguments[5];
} SdsSwitchStrategy;

_Static_assert(sizeof(SdsSwitchStrategy) == 0x30, "SDS switch strategy stride");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, space) == 0x10, "SDS switch space cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, time) == 0x14, "SDS switch time cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, arguments) == 0x1c, "SDS switch callback arguments");

#endif
