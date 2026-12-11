unsigned char uc;
signed char sc;
unsigned short us;
short ss;
int ii;
unsigned int ui;
long ll;
int x, y;
int g(int k);
void f0(void)
{
  switch ( uc )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f1(void)
{
  switch ( uc )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f2(void)
{
  switch ( uc )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f3(void)
{
  switch ( uc )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f4(void)
{
  switch ( uc )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f5(void)
{
  switch ( sc )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f6(void)
{
  switch ( sc )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f7(void)
{
  switch ( sc )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f8(void)
{
  switch ( sc )
  {
case 2: x = 3; break;
case 4: x = 5; break;
case 6: x = 7; break;
case 8: x = 9; break;
case 10: x = 11; break;
  default: y = 1;
  }
}
void f9(void)
{
  switch ( sc )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f10(void)
{
  switch ( sc )
  {
case -3: x = -2; break;
case -2: x = -1; break;
case -1: x = 0; break;
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
  default: y = 1;
  }
}
void f11(void)
{
  switch ( sc )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f12(void)
{
  switch ( us )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f13(void)
{
  switch ( us )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f14(void)
{
  switch ( us )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f15(void)
{
  switch ( us )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f16(void)
{
  switch ( us )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f17(void)
{
  switch ( ss )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f18(void)
{
  switch ( ss )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f19(void)
{
  switch ( ss )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f20(void)
{
  switch ( ss )
  {
case 2: x = 3; break;
case 4: x = 5; break;
case 6: x = 7; break;
case 8: x = 9; break;
case 10: x = 11; break;
  default: y = 1;
  }
}
void f21(void)
{
  switch ( ss )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f22(void)
{
  switch ( ss )
  {
case -3: x = -2; break;
case -2: x = -1; break;
case -1: x = 0; break;
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
  default: y = 1;
  }
}
void f23(void)
{
  switch ( ss )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f24(void)
{
  switch ( ii )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f25(void)
{
  switch ( ii )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f26(void)
{
  switch ( ii )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f27(void)
{
  switch ( ii )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f28(void)
{
  switch ( ii )
  {
case -3: x = -2; break;
case -2: x = -1; break;
case -1: x = 0; break;
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
  default: y = 1;
  }
}
void f29(void)
{
  switch ( ii )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f30(void)
{
  switch ( ui )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f31(void)
{
  switch ( ui )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f32(void)
{
  switch ( ui )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f33(void)
{
  switch ( ui )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f34(void)
{
  switch ( ui )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
void f35(void)
{
  switch ( ll )
  {
case 1: x = 2; break;
case 3: x = 4; break;
  default: y = 1;
  }
}
void f36(void)
{
  switch ( ll )
  {
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
  default: y = 1;
  }
}
void f37(void)
{
  switch ( ll )
  {
case 1: x = 2; break;
case 5: x = 6; break;
case 9: x = 10; break;
  default: y = 1;
  }
}
void f38(void)
{
  switch ( ll )
  {
case 1: x = 2; break;
case 2: x = 3; break;
case 3: x = 4; break;
case 4: x = 5; break;
case 5: x = 6; break;
case 6: x = 7; break;
case 7: x = 8; break;
case 8: x = 9; break;
case 9: x = 10; break;
case 10: x = 11; break;
case 11: x = 12; break;
case 12: x = 13; break;
  default: y = 1;
  }
}
void f39(void)
{
  switch ( ll )
  {
case -3: x = -2; break;
case -2: x = -1; break;
case -1: x = 0; break;
case 0: x = 1; break;
case 1: x = 2; break;
case 2: x = 3; break;
  default: y = 1;
  }
}
void f40(void)
{
  switch ( ll )
  {
case 100: x = 101; break;
case 101: x = 102; break;
case 102: x = 103; break;
case 103: x = 104; break;
  default: y = 1;
  }
}
