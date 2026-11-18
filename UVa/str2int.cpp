/**
 * UVa1673/LA6387
 * 数字子串的和
 * Tianjin 2012
 */

#include <iostream>
#include <cstring>
using namespace std;

#define M 2012
#define N 110000
#define C 11
int a[N<<1], d[N<<1], f[N<<1], ch[N<<1][C], sz, last, n, ans, t; char s[N];

void insert(int x) {
    int pre = last;
    d[last = ++sz] = d[pre]+1; ++t;
    for (; pre && !ch[pre][x]; pre = f[pre]) ch[pre][x] = last;
    if (pre) {
        int q = ch[pre][x];
        if (d[q] != d[pre]+1) {
            int p = ++sz;
            d[p] = d[pre]+1;
            memcpy(ch[p], ch[q], sizeof(ch[q]));
            f[p] = f[q]; f[last] = f[q] = p;
            for (; pre && ch[pre][x]==q; pre = f[pre]) ch[pre][x] = p;
        } else f[last]=q;
    } else f[last] = 1;
}

void solve() {
    memset(f, 0, sizeof(f)); memset(ch, 0, sizeof(ch)); d[last = sz = 1] = t = 0;
    for (int i=1; i<=n; ++i) {
        cin >> s;
        for (int j=0; s[j]; ++j) insert(s[j]-'0');
        if (i < n) insert(10);
    }
    memset(f, 0, sizeof(f));
    for (int i=1; i<=sz; ++i) ++f[d[i]];
    for (int i=1; i<=t; ++i) f[i] += f[i-1];
    for (int i=sz; i>=1; --i) a[--f[d[i]]] = i;
    memset(d, 0, sizeof(d)); memset(f, 0, sizeof(f)); d[1] = 1; ans = 0;
    for (int i=0; i<sz; ++i) {
        int x = a[i];
        if (d[x] == 0 && f[x] == 0) continue;
        ans = (ans + f[x]) % M;
        for (int j = x>1 ? 0 : 1; j<10; ++j) {
            int y = ch[x][j];
            if (y) d[y] = (d[x] + d[y]) % M, f[y] = (f[x]*10 + d[x]*j + f[y]) % M;
        }
    }
    cout << ans << endl;
}

int main() {
    // freopen("in.txt", "r", stdin);
    // freopen("ou.txt", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    while (cin >> n) solve();
}