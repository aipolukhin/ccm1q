#pragma srcfile 1 1 "header.c"
int drive_probe(int input) { return input + 7; }
#pragma srcfile 0 2 "main.c"
#pragma srcfile 1 1 "header.c"
int second_probe(int input) { return input + 7; }
#pragma srcfile 0 2 "main.c"
