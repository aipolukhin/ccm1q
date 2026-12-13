#pragma srcfile 1 1 "missing-outer.c"
#pragma srcfile 1 1 "header.c"
int drive_probe(int input) { return input + 7; }
#pragma srcfile 0 2 "missing-outer.c"
#pragma srcfile 0 3 "main.c"
