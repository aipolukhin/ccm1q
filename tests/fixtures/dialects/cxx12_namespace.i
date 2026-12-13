namespace Vendor { int adjust(int value) { return value + 2; } }
using Vendor::adjust;
int use(int n) { return adjust(n); }
