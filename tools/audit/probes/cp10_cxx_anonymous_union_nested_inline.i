struct C {
struct Before { struct Deeper { int get() { return 7; } }; };
union { struct Key { int value;
 int method0() { return value + 0; }
 int method1() { return value + 1; }
 int method2() { return value + 2; }
 int method3() { return value + 3; }
 int method4() { return value + 4; }
 int method5() { return value + 5; }
 int method6() { return value + 6; }
 int method7() { return value + 7; }
 int method8() { return value + 8; }
 int method9() { return value + 9; }
 int method10() { return value + 10; }
 int method11() { return value + 11; }
 int method12() { return value + 12; }
 int method13() { return value + 13; }
 int method14() { return value + 14; }
 int method15() { return value + 15; }
 int method16() { return value + 16; }
 int method17() { return value + 17; }
 }; Key key; int x; };
};
int use(C *p, C::Before::Deeper *d) { return p->key.method0() + p->key.method17() + d->get(); }
