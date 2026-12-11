long use(int a) { union { int word; long wide; unsigned char bytes[4]; }; word = a; bytes[1] = 4; return wide; }
