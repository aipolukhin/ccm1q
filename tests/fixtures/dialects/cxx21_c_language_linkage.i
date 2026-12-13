extern "C" int called_from_c(int value) { return value + 1; }
int called_from_cpp(int value) { return called_from_c(value) * 2; }
