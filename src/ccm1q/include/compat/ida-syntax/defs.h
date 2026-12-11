#ifndef CCM1Q_DECOMPILER_TYPES_H
#define CCM1Q_DECOMPILER_TYPES_H

/* C types used by the recovered PE32 translation units. */
typedef unsigned char _BYTE;
typedef unsigned short _WORD;
typedef unsigned int _DWORD;
typedef unsigned long long _QWORD;
typedef char _UNKNOWN;
typedef int bool;

#define __noreturn __attribute__((noreturn))
#ifndef NULL
#define NULL 0
#endif

/* Part accesses are assignable and follow the little-endian host layout.
 * The highest part's offset depends on the width of the whole object. */
#define CCM1Q_PART(type, object, index) (((type *)&(object))[index])
#define CCM1Q_LAST_PART(type, object) (sizeof(object) / sizeof(type) - 1)
#define LOBYTE(object) CCM1Q_PART(unsigned char, object, 0)
#define LOWORD(object) CCM1Q_PART(unsigned short, object, 0)
#define LODWORD(object) CCM1Q_PART(unsigned int, object, 0)
#define HIBYTE(object) CCM1Q_PART(unsigned char, object, CCM1Q_LAST_PART(unsigned char, object))
#define HIWORD(object) CCM1Q_PART(unsigned short, object, CCM1Q_LAST_PART(unsigned short, object))
#define HIDWORD(object) CCM1Q_PART(unsigned int, object, CCM1Q_LAST_PART(unsigned int, object))
#define BYTE1(object) CCM1Q_PART(unsigned char, object, 1)
#define BYTE2(object) CCM1Q_PART(unsigned char, object, 2)
#define SBYTE2(object) CCM1Q_PART(char, object, 2)
#define SLOBYTE(object) CCM1Q_PART(char, object, 0)
#define SLOWORD(object) CCM1Q_PART(short, object, 0)
#define SHIBYTE(object) CCM1Q_PART(char, object, CCM1Q_LAST_PART(char, object))
#define SHIWORD(object) CCM1Q_PART(short, object, CCM1Q_LAST_PART(short, object))
#define SHIDWORD(object) CCM1Q_PART(int, object, CCM1Q_LAST_PART(int, object))

/* Pair the two 32-bit halves, as in EDX:EAX on i386. */
#define __PAIR64__(high, low) (((unsigned long long)(unsigned int)(high) << 32) | (unsigned int)(low))

/* Preserve the low 32 bits of the absolute value, including INT_MIN. */
static inline int abs32(int value)
{
    return value < 0 ? (int)(0U - (unsigned int)value) : value;
}

#endif
