struct Root { int value; };
struct Left : virtual Root {};
struct Right : virtual Root {};
struct Diamond : Left, Right {};
int use(Diamond *obj) { Root *root = obj; return root ? root->value : 0; }
