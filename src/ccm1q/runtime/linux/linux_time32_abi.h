#ifndef CCM1Q_LINUX_TIME32_ABI_H
#define CCM1Q_LINUX_TIME32_ABI_H

/* The compiler's CRT uses these 32-bit Windows layouts at the ABI boundary. */
typedef struct SdsCrtTimeb32 {
    int seconds;
    unsigned short milliseconds;
    short timezone_minutes;
    short daylight;
} SdsCrtTimeb32;

typedef struct SdsCrtTm32 {
    int second, minute, hour, day, month, year;
    int weekday, year_day, daylight;
} SdsCrtTm32;

_Static_assert(sizeof(SdsCrtTimeb32) == 12 &&
               __builtin_offsetof(SdsCrtTimeb32, milliseconds) == 4 &&
               __builtin_offsetof(SdsCrtTimeb32, daylight) == 8,
               "MSVC _timeb32 layout");
_Static_assert(sizeof(SdsCrtTm32) == 36, "MSVC tm layout");

#endif
