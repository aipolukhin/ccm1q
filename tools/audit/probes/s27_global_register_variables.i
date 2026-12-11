register int counter;
register char *cursor;
register long total;
int bump(int step) { counter += step; total += counter; return counter; }
char next_char(void) { return *cursor++; }
long sum_text(const char *text) { cursor = (char *)text; while (*cursor) total += *cursor++; return total; }
