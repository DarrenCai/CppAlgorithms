/**
 * 后缀自动机 https://oi-wiki.org/string/sam/
 */
namespace SAM {
    #include <cstring>
    using namespace std;

    #define N 100010
    #define C 26
    int len[N<<1];
    int ch[N<<1][C];        // 转移边
    int fa[N<<1];           // 后缀链接
    int sz, root, last;

    void insert(int x) {
        int pre = last;     // 找到代表全串的节点
        len[last = ++sz] = len[pre]+1;    // 建一个新节点, 更新len
        for (; pre && !ch[pre][x]; pre = fa[pre]) ch[pre][x] = last;     // 找后缀链接上有没有这个节点
        if (pre) {
            int q = ch[pre][x];     // 找到了一个祖先
            if (len[q] != len[pre]+1) {     // len变了
                int p = ++sz;
                len[p] = len[pre]+1;        // 新建一个结点，更新len
                memcpy(ch[p], ch[q], sizeof(ch[q])); fa[p] = fa[q];     // 先把所有q的信息都过继到新节点上
                fa[last] = fa[q] = p;                                   // 然后更新后缀链接
                for (; pre && ch[pre][x]==q; pre = fa[pre]) ch[pre][x] = p;      // 更新与冲突节点有关的转移
            } else fa[last]=q;       // len没变
        } else fa[last] = root;      // 没有的话后缀链接直接定成初始节点
    }

    // int main() {
    //     char s[30];
    //     cin >> s;
    //     memset(fa, 0, sizeof(fa)); memset(ch, 0, sizeof(ch)); len[last = root = sz = 1] = 0;
    //     for (int i=0; s[i]; ++i) insert(s[i]-'a');
    // }
}


/**
 * 后缀数组 https://oi-wiki.org/string/sa/
 */
namespace SA {
    #define L 102000
    char s[L]; int sa[L], rk1[L], rk2[L], c[L], height[L], n;

    bool eq(const int *y, int i, int j, int w) {
        return y[i]==y[j] && max(i, j) + w < n && y[i+w]==y[j+w];
    }

    void build() {
        int m = 128, *x = rk1, *y = rk2;     // m需要根据字符的实际范围初始化
        for (int i=0; i<m; ++i) c[i] = 0;
        for (int i=0; i<n; ++i) ++c[x[i] = s[i]];  // s[i]可能需要转化（压缩范围）
        for (int i=1; i<m; ++i) c[i] += c[i-1];
        for (int i=n-1; i>=0; --i) sa[--c[x[i]]] = i;
        for (int k=1; k<n; k<<=1) {
            int p = 0;
            for (int i=n-k; i<n; ++i) y[p++] = i;
            for (int i=0; i<n; ++i) if (sa[i] >= k) y[p++] = sa[i]-k;
            for (int i=0; i<m; ++i) c[i] = 0;
            for (int i=0; i<n; ++i) ++c[x[y[i]]];
            for (int i=1; i<m; ++i) c[i] += c[i-1];
            for (int i=n-1; i>=0; --i) sa[--c[x[y[i]]]] = y[i];
            int *z = x; x = y; y = z;
            p = 1; x[sa[0]] = 0;
            for (int i=1; i<n; ++i) x[sa[i]] = eq(y, sa[i-1], sa[i], k) ? p-1 : p++;
            if (p == n) break;
            m = p;
        }
        for (int i=0, k=0; i<n; ++i) {
            if (x[i] == 0) continue;
            if (k) --k;
            int j = sa[x[i]-1];
            while (max(i, j) + k < n && s[i+k] == s[j+k]) ++k;
            height[x[i]] = k;
        }
    }
}