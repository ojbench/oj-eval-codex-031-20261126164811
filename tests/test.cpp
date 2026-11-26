#include "src.hpp"
#include <cassert>
#include <sstream>

std::string repr(const pylist &value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

int main() {
    pylist a;
    a.append(3);
    pylist b = a;
    b.append(7);
    assert(repr(a) == "[3, 7]");
    assert(a[0] + a[1] == 10);
    assert(2 * a[0] == 6 && (a[1] << 1) == 14);
    assert(-a[0] == -3 && +a[1] == 7);
    assert((a[1] / a[0]) == 2 && (a[1] % a[0]) == 1);
    assert((a[0] & a[1]) == 3 && (a[0] | a[1]) == 7);
    assert((a[0] ^ a[1]) == 4 && (a[1] >> 1) == 3);
    assert(a[0] < a[1] && a[1] > a[0]);
    assert(a[0] <= 3 && a[1] >= 7 && a[0] != a[1]);
    a.append(a[0]);
    assert(a.pop() == 3);
    pylist outer;
    outer.append(a);
    outer.append(a);
    assert(repr(outer) == "[[3, 7], [3, 7]]");
    a.append(outer);
    assert(repr(outer) == "[[3, 7, [...]], [3, 7, [...]]]");
    a.pop();
    a.append(a);
    assert(repr(a) == "[3, 7, [...]]");
    assert(repr(a.pop()) == "[3, 7]");
    outer = outer[0];
    assert(repr(outer) == "[3, 7]");
    a[0] = pylist();
    a[0].append(9);
    assert(repr(b) == "[[9], 7]");
    a[0] = 5;
    a = a;
    assert(repr(a) == "[5, 7]");
    pylist stress;
    for (int i = 0; i < 1000000; ++i) stress.append(i);
    for (int i = 999999; i >= 0; --i) assert(stress.pop() == i);
    // Leave unreachable cycles for the registry to reclaim at shutdown.
    pylist cycle;
    cycle.append(cycle);
    pylist first, second;
    first.append(second);
    second.append(first);
}
