#include <iostream>
#include <cstring>
using namespace std;

#define N 1000020
#define C 36
int a[N<<1], d[N<<1], f[N<<1], ch[N<<1][C], sz, last, n, t; char s[N];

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

int main() {
    // freopen("in.txt", "r", stdin);
    // freopen("ou.txt", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    memset(f, 0, sizeof(f)); memset(ch, 0, sizeof(ch)); d[last = sz = 1] = n = t = 0;
    while (cin >> s) {
        for (int i=0; s[i]; ++i) insert(s[i]-'a');
        insert(26 + n++);
    }
    memset(f, 0, sizeof(f));
    for (int i=1; i<=sz; ++i) ++f[d[i]];
    for (int i=1; i<=t; ++i) f[i] += f[i-1];
    for (int i=sz; i>=1; --i) a[--f[d[i]]] = i;
    for (int i=sz; i>=1; --i) {
        int u = a[i]; f[u] = 0;
        for (int j=0; j<n; ++j) if (ch[u][26+j]) f[u] |= 1<<j;
        for (int j=0; j<26; ++j) if (ch[u][j]) f[u] |= f[ch[u][j]];
        if (f[u] == (1<<n) - 1) {
            cout << d[u] << endl;
            return 0;
        }
    }
    cout << 0 << endl;
}