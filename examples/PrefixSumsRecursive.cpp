// Task: with N numbers, can you get sum S by summing any of the N numbers, except number i?
// This is what prefix/suffix sums let's you answer

#include <iostream>
#include <vector>
#include <bitset>
using namespace std;

#define MAXS 1000
typedef bitset<MAXS + 1> sumfix;

vector<bool> ans;

// sequence [l, r]; outer = reachable sums without any numbers inside [l, r]
// S = needed sum
void solve(const vector<int> v, int l, int r, sumfix outer, const int S) {
    if (l == r) { // single number, check if sum S is reachable
        ans[l] = outer[S] == 1;
        return;
    }

    int m = (l + r) / 2; // get mid

    // Add numbers outside [m+1, r] and solve [m+1, r]
    sumfix next = outer;
    for (int i = l; i <= m; i++) next |= next << v[i];
    solve(v, m + 1, r, next, S);

    // Add numbers outside [l, m] and solve [l, m]
    next = outer;
    for (int i = m + 1; i <= r; i++) next |= next << v[i];
    solve(v, l, m, next, S);
}

int main () {
    int n, S;
    cin >> n >> S;
    vector<int> v(n);
    for (auto& x : v) cin >> x;
    ans.resize(n);
    sumfix init;
    init[0] = 1;
    solve(v, 0, n - 1, init, S);
    for (int i = 0; i < n; i++) {
        cout << v[i] << " : " << (ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
