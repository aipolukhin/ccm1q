extern void f1(long);
extern void f3(long, long, long);
extern void f5(long, long, long, long, long);
void many1(void) { f1(1); f1(2); f1(3); f1(4); f1(5); f1(6); f1(7); f1(8); f1(9); f1(10); f1(11); f1(12); f1(13); f1(14); f1(15); f1(16); f1(17); f1(18); f1(19); f1(20); f1(21); f1(22); }
void many3(void) { f3(1, 2, 3); f3(4, 5, 6); f3(7, 8, 9); f3(1, 2, 3); f3(4, 5, 6); f3(7, 8, 9); f3(1, 2, 3); f3(4, 5, 6); }
void many5(void) { f5(1, 2, 3, 4, 5); f5(1, 2, 3, 4, 5); f5(1, 2, 3, 4, 5); f5(1, 2, 3, 4, 5); f5(1, 2, 3, 4, 5); f5(1, 2, 3, 4, 5); }
