double edge_doubles[] = { (double)0, (double)-1, (double)2147483647, (double)(-2147483647 - 1), (double)4294967295u, (double)2147483648u,
                          (double)'a', (double)(short)-5, (double)(unsigned char)200, 1, -7, (double)16777217L, (double)-16777217L };
float edge_floats[] = { -3, (float)(-2147483647 - 1), 1024, (float)16777216L };
long double edge_long_double = 123456789;
double edge_function(int i) { return i * 3 + (double)-2 + (float)7u; }
