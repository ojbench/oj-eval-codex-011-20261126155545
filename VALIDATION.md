# Validation

Implemented a leftist heap with O(log n) push, pop, and merge, O(1) top
and size, and O(n) copying and destruction. Comparator exceptions are
converted to `sjtu::runtime_error` before any heap links are changed.

All 12 provided test drivers matched their expected output when compiled
with `g++ -std=c++14 -O2 -fwrapv -Isrc`.

The additional regression test checks exceptions at every comparison depth
in push, pop, and merge, self-assignment, self-merge, empty access, and
copying/destruction of a 200,000-element left chain. It passed with:

```sh
g++ -std=c++14 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
    -Isrc tests/exception_safety.cpp -o /tmp/priority_queue_test
/tmp/priority_queue_test
```

The supplied submission client was repaired to add its missing
`submit_code` method.

## Online Judge

- Problem: 2623
- Submission ID: 879402
- Submitted source: `src/priority_queue.hpp`
- Submitted revision: `e0ca7f6a9be47fd3c9b9fefedd0df044bbd4ed40`
- Result: Accepted
- Score: 100/100; all 10 judge groups accepted, including memory checks
- Attempts used: 1 of 2

The source revision was pushed and verified against `git ls-remote` before
submission. No repository modifications or pushes occurred while judging.
