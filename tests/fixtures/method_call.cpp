// A call made inside a member function must produce a
// Widget::draw -> helper edge, just like a call inside a free function.
void helper() {}

class Widget {
public:
    void draw() const { helper(); }
};
