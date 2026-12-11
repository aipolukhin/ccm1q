long use() { static const volatile union { int word; long wide; }; return wide; }
