/**
 * UVa1672/LA6280
 * 不相交的正规表达式
 * NEERC 2012
 */

#include <iostream>
#include <cstring>
using namespace std;

#define N 201
#define L 101
char s[L]; struct {char c; int l, r;} bt[N]; struct {char c; int s;} op[L]; int st[L];

int gen_tree() {
    int a = 0, n = 0;
    for (int i=0; s[i]; ++i) if (s[i] == ')') {
        int r = 0, t = 0;
        while (op[--a].c != '(') if (op[a].c == '|') {
            st[t++] = r; r = 0;
        } else if (r) {
            int l = op[a].s;
            if (op[a].c) bt[l = ++n] = {op[a].c, 0, 0};
            bt[++n] = {'+', l, r}; r = n;
        } else {
            r = op[a].s;
            if (op[a].c) bt[r = ++n] = {op[a].c, 0, 0};
        }
        while (t--) bt[++n] = {'|', r, st[t]}, r = n;
        op[a++] = {0, r};
    } else if (s[i] == '*') {
        if (op[--a].c) bt[++n] = {op[a].c, 0, 0}, op[a] = {0, n};
        bt[++n] = {'*', op[a].s, 0}; op[a++] = {0, n};
    } else op[a++] = {s[i], 0};
    int r = 0, t = 0;
    while (a--) if (op[a].c == '|') {
        st[t++] = r; r = 0;
    } else if (r) {
        int l = op[a].s;
        if (op[a].c) bt[l = ++n] = {op[a].c, 0, 0};
        bt[++n] = {'+', l, r}; r = n;
    } else {
        r = op[a].s;
        if (op[a].c) bt[r = ++n] = {op[a].c, 0, 0};
    }
    while (t--) bt[++n] = {'|', r, st[t]}, r = n;
    return n;
}

int r[N][N], m[N]; bool f[N][26][N], vis[N][N];

struct eNFA {
    struct {char c; int s;} g[N][N]; int c[N], t;
    int build(int cur, int r, int tail = -1) {
        if (bt[r].c == '*') {
            if (cur == tail) return build(cur, bt[r].l, cur);
            int e = ++t;
            g[cur][c[cur]++] = {0, e}; build(e, bt[r].l, e);
            if (tail < 0) return e;
            g[e][c[e]++] = {0, tail};
            return tail;
        } else if (bt[r].c == '|') {
            int e = tail < 0 ? ++t : tail;
            build(cur, bt[r].l, e); build(cur, bt[r].r, e);
            return e;
        } else if (bt[r].c == '+') {
            return build(build(cur, bt[r].l), bt[r].r, tail);
        } else {
            int e = tail < 0 ? ++t : tail;
            g[cur][c[cur]++] = {bt[r].c, e};
            return e;
        }
    }
    int build() {
        memset(c, 0, sizeof(c));
        return build(t = 0, gen_tree());
    }
    void get_closure(int s) const {
        if (m[s] > 0) return;
        vis[s][s] = true;
        for (int i=0; i<c[s]; ++i) if (!g[s][i].c) {
            int x = g[s][i].s; get_closure(x);
            for (int j=0; j<m[x]; ++j) vis[s][r[x][j]] = true;
        }
        for (int x=0; x<=t; ++x) if (vis[s][x]) r[s][m[s]++] = x;
    }
} a, b;

struct NFA {
    int g[N][26][N], c[N][26], s[N], n, term;
    void build(const eNFA& e, int t) {
        memset(f, 0, sizeof(f)); memset(vis, 0, sizeof(vis)); memset(m, 0, sizeof(m));
        for (int i=0; i<=e.t; ++i) e.get_closure(i);
        for (int i=0; i<=e.t; ++i) for (int j=0; j<e.c[i]; ++j) if (e.g[i][j].c)
            for (int k=0, c=e.g[i][j].c-'a', x=e.g[i][j].s; k<m[x]; ++k) f[i][c][r[x][k]] = true;
        memset(c, 0, sizeof(c)); memcpy(s, r[0], sizeof(s)); n = m[0]; term = t;
        for (int i=0; i<=e.t; ++i) for (int j=0; j<26; ++j) for (int k=0; k<=e.t; ++k)
            if (f[i][j][k]) g[i][j][c[i][j]++] = k;
    }
} c, d;

struct {int s1, s2, p; char c;} q[N*N]; int t;

void print(char c, int p) {
    if (!c) return;
    print(q[p].c, q[p].p);
    cout << c;
}

void solve() {
    c.build(a, a.build()); cin >> s; d.build(b, b.build()); memset(vis, 0, sizeof(vis));
    for (int i=t=0; i<c.n; ++i) for (int j=0; j<d.n; ++j) q[t++] = {c.s[i], d.s[j], 0, 0}, vis[c.s[i]][d.s[j]] = true;
    for (int h=0; h<t; ++h) {
        int s1 = q[h].s1, s2 = q[h].s2;
        for (int i=0; i<26; ++i) for (int j=0; j<c.c[s1][i]; ++j) for (int k=0; k<d.c[s2][i]; ++k) {
            int x1 = c.g[s1][i][j], x2 = d.g[s2][i][k];
            if (x1 == c.term && x2 == d.term) {
                cout << "Wrong" << endl; print('a'+i, h); cout << endl;
                return;
            } else if (!vis[x1][x2]) q[t++] = {x1, x2, h, 'a'+i}, vis[x1][x2] = true;
        }
    }
    cout << "Correct" << endl;
}

int main() {
    // freopen("in.txt", "r", stdin);
    // freopen("ou.txt", "w", stdout);
    while (cin >> s) solve();
    return 0;
}