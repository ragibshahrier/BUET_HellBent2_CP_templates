
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'

const int N = 100005;

// Change N according to the problem constraints.
using BS = bitset<N>;

void solve() {
    BS b;

    // =====================================
    // 1. SET BITS
    // =====================================

    b.set();          // Set ALL bits to 1
    b.set(5);         // Set bit at index 5 to 1
    b.set(5, 0);      // Set bit at index 5 to 0

    // =====================================
    // 2. RESET BITS
    // =====================================

    b.reset();        // Set ALL bits to 0
    b.reset(5);       // Set bit 5 to 0

    // =====================================
    // 3. FLIP BITS
    // =====================================

    b.flip();         // Flip ALL bits
    b.flip(5);        // Flip bit 5

    // =====================================
    // 4. CHECK BITS
    // =====================================

    bool x = b.test(5);   // Check bit 5
    bool y = b[5];        // Check bit 5 (no bounds check)

    bool all = b.all();   // Are all bits 1?
    bool any = b.any();   // Is at least one bit 1?
    bool none = b.none(); // Are all bits 0?

    // =====================================
    // 5. COUNT BITS
    // =====================================

    int cnt = b.count(); // Number of set bits (1s)
    int sz = b.size();   // Total number of bits

    // =====================================
    // 6. BITWISE OPERATIONS
    // =====================================

    BS a, c;

    a.set(1);
    a.set(3);

    c.set(2);
    c.set(3);

    BS AND = a & c;  // Intersection
    BS OR  = a | c;  // Union
    BS XOR = a ^ c;  // Different bits
    BS NOT = ~a;     // Complement

    a &= c;
    a |= c;
    a ^= c;

    // =====================================
    // 7. SHIFT OPERATIONS
    // =====================================

    BS left = a << 2;   // Shift left by 2
    BS right = a >> 2;  // Shift right by 2

    a <<= 2;
    a >>= 2;

    // =====================================
    // 8. COMPARISON
    // =====================================

    bool eq = (a == c);
    bool neq = (a != c);

    // =====================================
    // 9. CONVERSION
    // =====================================

    string s = a.to_string();
    unsigned long long num = a.to_ullong();
    unsigned long num2 = a.to_ulong();

    // =====================================
    // 10. PRINT BITSET
    // =====================================

    cout << a << endl;

    // =====================================
    // 11. ITERATE THROUGH SET BITS
    // =====================================

    for (int i = 0; i < N; i++) {
        if (a[i]) {
            cout << i << " ";
        }
    }
    cout << endl;

    // =====================================
    // 12. FIND FIRST SET BIT
    // =====================================

    int first = -1;
    for (int i = 0; i < N; i++) {
        if (a[i]) {
            first = i;
            break;
        }
    }

    // =====================================
    // 13. FIND LAST SET BIT
    // =====================================

    int last = -1;
    for (int i = N - 1; i >= 0; i--) {
        if (a[i]) {
            last = i;
            break;
        }
    }

    // =====================================
    // 14. SUBSET CHECK
    // =====================================

    BS p, q;

    // p is a subset of q if (p & q) == p
    bool isSubset = ((p & q) == p);

    // =====================================
    // 15. DISJOINT CHECK
    // =====================================

    bool disjoint = ((p & q).none());

    // =====================================
    // 16. CLEAR LOWEST SET BIT
    // =====================================

    // Standard bitset has no direct operation
    // Use a loop to locate and reset it.

    for (int i = 0; i < N; i++) {
        if (a[i]) {
            a.reset(i);
            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
