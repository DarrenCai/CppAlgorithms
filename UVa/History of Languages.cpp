/**
 * UVa1671/LA4358
 * 语言的历史
 * Hangzhou 2008
 */

#include <iostream>
#include <cstring>
using namespace std;

#define T 26
#define N 2005
bool vis[N][N]; int t, kase = 0;
struct dfa {
    int s[N][T], f[N]; int n;
    void read() {
        f[0] = 0; cin >> n;
        for (int i=1; i<=n; ++i) {
            cin >> f[i];
            for (int j=0, u; j<t; ++j) cin >> u, s[i][j] = ++u;
        }
    }
} a, b;

bool dfs(int x = 1, int y = 1) {
    vis[x][y] = true;
    if (a.f[x] ^ b.f[y]) return true;
    for (int i=0; i<t; ++i) {
        int x1 = a.s[x][i], y1 = b.s[y][i];
        if (!vis[x1][y1] && dfs(x1, y1)) return true;
    }
    return false;
}

void solve() {
    a.read(); b.read(); memset(vis, 0, sizeof(vis));
    cout << "Case #" << ++kase << ": " << (dfs() ? "No" : "Yes") << endl;
}

int main() {
    // freopen("in.txt", "r", stdin);
    // freopen("ou.txt", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    while (cin >> t && t) solve();
    return 0;
}