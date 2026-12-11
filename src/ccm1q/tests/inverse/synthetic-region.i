int before = 3;
#pragma region("code=synthcode")
int after = 4;
int f(int k)
{
  return k + before + after;
}
#pragma region("data = synthdata")
static int tail[4] = { 1, 2, 3, 4 };
int h(void)
{
  return tail[before];
}
