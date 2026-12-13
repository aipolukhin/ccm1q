#ifndef CCM1Q_M68K_REGISTER_MASK_H
#define CCM1Q_M68K_REGISTER_MASK_H

/* The save mask places FP0 through FP7 after the 16 integer registers. */
enum { M68K_FLOAT_REGISTER_MASK = 0x00ff0000u };

#endif
