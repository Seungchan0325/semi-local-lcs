#include <bits/stdc++.h>

using namespace std;

const int MAXN = 505050;

int n;
unsigned char msk[MAXN];
int a[MAXN], rb[MAXN], ai[20][MAXN], bi[20][MAXN], c[MAXN], rc[MAXN], tmp[MAXN];

void unit_monge_multiply(int s, int e, int dep)
{
    if(e-s == 1) {
        c[s] = s;
        return;
    }

    int m = (s+e)/2;
    auto split = [](int a[], int ai[][MAXN], int tmp[], int s, int e, int dep) {
        int m = (s + e) / 2;
        int p = s, q = m;
        for(int i = s; i < e; i++) {
            tmp[i] = a[i];
            if(a[i] < m) ai[dep][p++] = i;
            else ai[dep][q++] = i;
        }
        for(int i = s; i < e; i++) a[i] = tmp[ai[dep][i]];
    };

    split(a, ai, tmp, s, e, dep);
    split(rb, bi, tmp, s, e, dep);

    unit_monge_multiply(s, m, dep+1);
    unit_monge_multiply(m, e, dep+1);

    for(int i = s; i < e; i++) tmp[i] = c[i];
    for(int i = s; i < e; i++) {
        c[ai[dep][i]] = bi[dep][tmp[i]];
        rc[bi[dep][tmp[i]]] = ai[dep][i];
        msk[ai[dep][i]] = i < m;
    }

    // compute delta(i+1, j) - delta(i, j)
    auto down_delta = [&](int i, int j) -> int {
        if(i < s || i >= e) return 0;
        if(msk[i]) return j <= c[i];
        else return c[i] < j;
    };
    // compute delta(i, j+1) - delta(i, j)
    auto right_delta = [&](int i, int j) -> int {
        if(j < s || j >= e) return 0;
        if(msk[rc[j]]) return i <= rc[j];
        else return rc[j] < i;
    };

    int i = s;
    int j = e;
    int sum = 0;
    while(j >= s) {
        while(sum < 0) sum += down_delta(i++, j);
        if(j < e && i > s && right_delta(i, j)) c[i-1] = j;
        sum -= right_delta(i, --j);
    }
    return;
}

vector<int> make_seaweed(vector<int> ra)
{
    if(ra.size() == 1) return {0};
    int n = ra.size();
    int m = n/2;

    vector<int> l, r, li, ri;
    for(int i = 0; i < n; i++) {
        if(ra[i] < m) l.push_back(ra[i]), li.push_back(i);
        else r.push_back(ra[i]-m), ri.push_back(i);
    }

    auto s1 = make_seaweed(l);
    auto s2 = make_seaweed(r);

    vector<int> p1(n, -1), p2(n, -1), chk1(n), chk2(n);
    for(int i = 0; i < ri.size(); i++) p1[ri[i]] = ri[i], chk1[ri[i]] = 1;
    for(int i = 0; i < li.size(); i++) p2[li[i]] = li[i], chk2[li[i]] = 1;
    for(int i = 0; i < s1.size(); i++) {
        if(s1[i] >= 0) {
            p1[li[i]] = li[s1[i]];
            chk1[li[s1[i]]] = 1;
        }
    }
    for(int i = 0; i < s2.size(); i++) {
        if(s2[i] >= 0) {
            p2[ri[i]] = ri[s2[i]];
            chk2[ri[s2[i]]] = 1;
        }
    }

    
}

int main()
{
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin >> n;
    for(int i = 0; i < n; i++) {
        cin >> a[i]; a[i]--;
    }
    for(int i = 0; i < n; i++) {
        int x; cin >> x;
        rb[x-1] = i;
    }

    unit_monge_multiply(0, n, 0);
    for(int i = 0; i < n; i++) cout << c[i] + 1 << " ";
}