int a32 = 1 << 32;
int a33 = 1 << 33;
int a40 = 5 << 40;
int a63 = 3 << 63;
int a64 = 7 << 64;
int a100 = 9 << 100;
int r33 = 12345 >> 33;
int rneg = -12345 >> 40;
unsigned int ru = 0x80000000u >> 35;
long l40 = 1L << 40;
int ok = 1 << 31;
int f(void) { return (2 << 36) + (-1 >> 32); }
