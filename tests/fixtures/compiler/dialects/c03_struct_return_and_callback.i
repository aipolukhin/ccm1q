struct Pair { int left; long right; };
struct Pair apply(struct Pair pair, long (*callback)(int, long))
{
    pair.right = callback(pair.left, pair.right);
    return pair;
}
