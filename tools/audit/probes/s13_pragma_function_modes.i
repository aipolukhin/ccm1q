#pragma function(CALLING)
extern int keeps(int, int);
#pragma function(Called)
#pragma function()
#pragma function(calling)
#pragma function(called)
#pragma function()
#pragma function()
#pragma function()
#pragma function()
int user(int a, int b) { return keeps(b, a) + implicit_one(a); }
#pragma function(Calling)
int user2(int a) { return implicit_one(a) + implicit_two(a); }
