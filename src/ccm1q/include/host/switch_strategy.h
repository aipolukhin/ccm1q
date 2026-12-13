#ifndef CCM1Q_SWITCH_STRATEGY_H
#define CCM1Q_SWITCH_STRATEGY_H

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
