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
  SWITCH_DISABLED_BY_OPT_39 = 2,
};

/* Five relocated 0x30-byte rows beginning at 004ae1e8.
 * Callback results are discarded here. Keep the individual C signatures
 * and use the argument words starting at 0x1c for both calls.
 */
typedef union SdsSwitchCostRoutine {
  unsigned int (__cdecl *linearu)(int, int, _DWORD *, _DWORD *, int *);
  int (__cdecl *direct)(_DWORD *, int, _DWORD *, _DWORD *, int);
  unsigned int (__cdecl *linears)(unsigned int, int, _DWORD *, _DWORD *, int *);
  _DWORD *(__cdecl *binary)(unsigned int, int, _DWORD *, _DWORD *, int *);
  unsigned int (__cdecl *search_direct)(_DWORD *, int, _DWORD *, _DWORD *, int);
} SdsSwitchCostRoutine;

typedef union SdsSwitchEmitRoutine {
  void (__cdecl *linearu)(int, _DWORD *, _DWORD *);
  void (__cdecl *direct)(int, int, _DWORD *);
  int (__cdecl *with_result)(unsigned int, _DWORD *, _DWORD *);
  int (__cdecl *search_direct)(_DWORD *, _DWORD *, _DWORD *);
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
