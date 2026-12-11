struct pt { int x, y; };
int g(int k);
int f(int k)
{
  int arr[3] = { 1, 2, 3 };
  char text[8] = "abc";
  struct pt p = { 4, 5 };
  struct pt q = p;
  int scalar = { 7 };
  const int ci = 9;
  int computed = g(k) + arr[k & 1];
  return arr[k] + text[1] + p.y + q.x + scalar + ci + computed;
}
