int edge_values[] = { (int)3.75, (int)-3.75, (int)0.5, (int)-0.5, (int)0.0, (int)-0.0, (int)1e-300, (int)1.0, (int)-1.0,
                      (int)2147483647.0, (int)-2147483648.0, (int)2147483648.0, (int)4294967295.0, (int)4294967295.75,
                      (int)4294967296.0, (int)1e300, (int)-1e300, (int)65535.5 };
unsigned int edge_unsigned[] = { (unsigned int)3000000000.0, (unsigned int)-1.0, (unsigned int)-3000000000.0 };
char edge_char[] = { (char)300.0, (char)-1.5 };
short edge_short = (short)-70000.25;
long edge_long = (long)123456.789;
int edge_function(void) { return (int)2.5 + (short)-7.9 + (int)(float)1.5e9; }
