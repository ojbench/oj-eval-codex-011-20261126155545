#include "priority_queue.hpp"
#include <cassert>
#include <vector>
#include <iostream>

struct Compare {
    static int remaining;
    bool operator()(int a, int b) const {
        if (remaining == 0) throw 42;
        if (remaining > 0) --remaining;
        return a < b;
    }
};
int Compare::remaining = -1;
using Queue = sjtu::priority_queue<int, Compare>;

std::vector<int> values(Queue q) {
    std::vector<int> result;
    while (!q.empty()) {
        result.push_back(q.top());
        q.pop();
    }
    return result;
}

int main() {
    Queue original, other;
    for (int i = 0; i < 2000; ++i) {
        original.push((i * 137) % 2003);
        other.push((i * 193) % 2011);
    }
    const auto before = values(original), before_other = values(other);
    for (int operation = 0; operation < 3; ++operation) {
        int failures = 0;
        for (int limit = 0; ; ++limit) {
            Queue a(original), b(other);
            Compare::remaining = limit;
            bool failed = false;
            try {
                if (operation == 0) a.push(-1);
                if (operation == 1) a.pop();
                if (operation == 2) a.merge(b);
            } catch (const sjtu::runtime_error &) {
                failed = true;
            }
            Compare::remaining = -1;
            if (!failed) break;
            ++failures;
            assert(a.size() == before.size());
            assert(b.size() == before_other.size());
            assert(values(a) == before);
            assert(values(b) == before_other);
        }
        assert(failures > 1);
    }
    original.merge(original);
    original = original;
    assert(values(original) == before);
    Queue chain;
    for (int i = 0; i < 200000; ++i) chain.push(i);
    Queue copy(chain);
    other = chain;
    assert(copy.size() == chain.size() && other.top() == chain.top());
    Queue empty;
    try { empty.pop(); assert(false); }
    catch (const sjtu::container_is_empty &) {}
    try { empty.top(); assert(false); }
    catch (const sjtu::container_is_empty &) {}
    std::cout << "Exception rollback and deep-copy tests passed\n";
}
