int stride4(int x) { switch (x) { case 0: return 1; case 4: return 2; case 8: return 3; case 12: return 4; case 16: return 5; case 20: return 6; case 24: return 7; } return 0; }
int stride2(short x) { switch (x) { case 2: return 1; case 4: return 2; case 6: return 3; case 8: return 4; case 10: return 5; case 12: return 6; } return 0; }
int stride8(unsigned char x) { switch (x) { case 8: return 1; case 16: return 2; case 24: return 3; case 32: return 4; case 40: return 5; } return 0; }
long stride16(long x) { switch (x) { case 16: return 1; case 32: return 2; case 48: return 3; case 64: return 4; case 80: return 5; case 96: return 6; } return 0; }
