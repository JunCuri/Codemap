// Class, struct and union records, plus a const method.
class Widget {
public:
    void draw() const {}
};

struct Point {
    int x;
    int y;
};

union Number {
    int i;
    float f;
};
