#ifndef CCM1Q_STORAGE_H
#define CCM1Q_STORAGE_H
/* Win32/i386 widths only. Raw words do not assign semantics to Node slots. */
typedef unsigned int ccm1q_u32;
typedef unsigned char ccm1q_u8;
typedef char ccm1q_u32_width_check[(sizeof(ccm1q_u32) == 4) ? 1 : -1];
typedef char ccm1q_pointer_width_check[(sizeof(void *) == 4) ? 1 : -1];
/* These are storage extents, not declarations of universal polymorphic fields. */
typedef struct ccm1q_storage48 { ccm1q_u32 words[12]; } ccm1q_storage48;
typedef struct ccm1q_storage8 { ccm1q_u32 words[2]; } ccm1q_storage8;
typedef char ccm1q_storage48_size_check[(sizeof(ccm1q_storage48) == 48) ? 1 : -1];
typedef char ccm1q_storage8_size_check[(sizeof(ccm1q_storage8) == 8) ? 1 : -1];
#endif
