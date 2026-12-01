#include <iostream>
#include <cstring>
using namespace std;

#define N 250010 
#define C 26
int a[N<<1], d[N<<1], f[N<<1], ch[N<<1][C], sz, last, t; char s[N];

void insert(int x) {
    int pre = last;
    d[last = ++sz] = d[pre]+1;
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
    memset(f, 0, sizeof(f)); memset(ch, 0, sizeof(ch)); d[last = sz = 1] = 0;
    cin >> s;
    for (int i=0; s[i]; ++i) insert(s[i]-'a');
    cin >> s;
    int u = 1, l = 0, ans = 0;
    for (int i=0; s[i]; ++i) {
        int c = s[i]-'a';
        while (!ch[u][c] && u!=1) u = f[u], l = d[u];
        if (ch[u][c]) ans = max(ans, ++l), u = ch[u][c];
    }
    cout << ans << endl;
}