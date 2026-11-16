#include <iostream>

class C {
public:
    virtual void f() {}

    int x;
    int y;
    int z;
};

int main() {
    C c;

    std::cout
        << "&c = " << &c << std::endl
        << "&c.x = " << &c.x << std::endl
        << "&c.y = " << &c.y << std::endl
        << "&c.z = " << &c.z << std::endl;

    return 0;
}
