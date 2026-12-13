template<class T> struct Box {
    T value;
    T get() const { return value; }
};
int use(int n) { Box<int> item; item.value = n; return item.get(); }
