#include <bits/stdc++.h>

using namespace std;

const int MAXN = 505050;

int n;
int a[MAXN], rb[MAXN], c[MAXN], rc[MAXN], now[MAXN], msk[MAXN], tmp[MAXN];

void unit_monge_multiply(int s, int e)
{
    if(e-s == 1) {
        c[s] = s;
        return;
    }

    int m = (s+e)/2;
    auto split = [](int a[], int tmp[], int s, int e) {
        int m = (s + e) / 2;
        vector<int> L, R; L.reserve(m-s), R.reserve(e-m);
        for(int i = s; i < e; i++) {
            tmp[i] = a[i];
            if(a[i] < m) L.push_back(i);
            else R.push_back(i);
        }
        for(int i = 0; i < L.size(); i++) a[i+s] = tmp[L[i]];
        for(int i = 0; i < R.size(); i++) a[i+m] = tmp[R[i]];
        return tuple(L, R);
    };

    auto [ail, air] = split(a, tmp, s, e);
    auto [bil, bir] = split(rb, tmp, s, e);

    unit_monge_multiply(s, m);
    unit_monge_multiply(m, e);

    for(int i = s; i < e; i++) msk[i] = 0, tmp[i] = c[i];

    for(int i = s; i < m; i++) {
        c[ail[i-s]] = bil[tmp[i]-s];
        rc[bil[tmp[i]-s]] = ail[i-s];
        msk[ail[i-s]] |= 1;
    }
    for(int i = m; i < e; i++) {
        c[air[i-m]] = bir[tmp[i]-m];
        rc[bir[tmp[i]-m]] = air[i-m];
        msk[air[i-m]] |= 2;
    }

    // compute delta(i+1, j) - delta(i, j)
    auto down_delta = [&](int i, int j) -> int {
        if(msk[i]&1) return j <= c[i];
        else if(msk[i]&2) return c[i] < j;
        return 0;
    };
    // compute delta(i, j+1) - delta(i, j)
    auto right_delta = [&](int i, int j) -> int {
        if(msk[rc[j]]&1) return i <= rc[j];
        else if(msk[rc[j]]&2) return rc[j] < i;
        return 0;
    };

    int i = s;
    int j = e;
    int sum = 0;
    while(j >= s) {
        while(/*i < e && */sum < 0) sum += down_delta(i++, j);
        if(j < e && i > s && right_delta(i, j) && down_delta(i-1, j+1)) c[i-1] = j;
        sum -= right_delta(i, --j);
    }
    return;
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

    unit_monge_multiply(0, n);
    for(int i = 0; i < n; i++) cout << c[i] + 1 << " ";
}