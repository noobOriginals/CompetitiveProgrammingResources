// Task: with N numbers, can you get sum S by summing any of the N numbers, except number i?
// This is what prefix/suffix sums let's you answer

#include <iostream>
#include <vector>
#include <bitset>
using namespace std;

#define MAXS 1000
typedef bitset<MAXS + 1> sumfix;

int main() {
    int n, S;
    cin >> n >> S;

    vector<int> v(n); // declare vector

    vector<sumfix> pre(n + 1); // need vector because prefix building is not reversible (adding a number to the prefix cannot be cleanly reversed)
    pre[0][0] = 1; // for first element, only sum 0 is reachable with the numbers inside the prefix (aka. empty prefix)
    for (int i = 0; i < n; i++) {
        cin >> v[i]; // read number
        pre[i + 1] = pre[i] | (pre[i] << v[i]); // build prefix -> add the number to the prefix
    }

    // pre[i][k] = 1 => sum k is reachable with numbers in the prefix of i
    // suf[k] = 1 => sum k is reachable with numbers in the suffix of current number
    // sum S is reachable without number i if pre[i][k] = 1 and suf[i][S - k] = 1 meaning there is a
    // reachable sum between the suffix and the prefix of i that results S

    sumfix suf; // now just one bitset for suffix, as it can be buit on the fly
    suf[S] = 1; // suffix is empty. We mark bit S with 1 because we store the prefix mirrored to the suffix, to use the & op
    for (int i = n - 1; i >= 0; i--) {
        cout << v[i] << " : " << ((pre[i] & suf).none() ? "NO\n" : "YES\n");
        suf |= suf >> v[i];
    }
}
