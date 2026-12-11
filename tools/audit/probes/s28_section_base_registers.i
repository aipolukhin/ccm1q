static const int table[4] = {1, 2, 3, 4};
static const char names[2][4] = {"ab", "cd"};
const long limits[3] = {10L, 20L, 30L};
static int state[4];
long counter_value;
int get(int i) { state[i & 3] += table[i & 3]; return state[i & 3] + names[i & 1][1]; }
long limit(int i) { counter_value += limits[i % 3]; return counter_value; }
const int *table_at(int i) { return &table[i & 3]; }
