#include <bits/stdc++.h>

using namespace std;

const int inf = 1e9;

vector<int> unit_monge_multiply(vector<int> a, vector<int> rb)
{
    int n = a.size();
    if(n == 1) return {0};

    int m = n/2;
    vector<int> al, ar, ail, air;
    for(int i = 0; i < n; i++) {
        if(a[i] < m) al.push_back(a[i]), ail.push_back(i);
        else ar.push_back(a[i]-m), air.push_back(i);
    }
    vector<int> rbl, rbr, rbil, rbir;
    for(int i = 0; i < n; i++) {
        if(rb[i] < m) rbl.push_back(rb[i]), rbil.push_back(i);
        else rbr.push_back(rb[i]-m), rbir.push_back(i);
    }

    vector<int> tcl = unit_monge_multiply(al, rbl);
    vector<int> tcr = unit_monge_multiply(ar, rbr);
    vector<int> cl(n, -inf), cr(n, -inf), rcl(n, -inf), rcr(n, -inf);
    for(int i = 0; i < tcl.size(); i++) {
        cl[ail[i]] = rbil[tcl[i]];
        rcl[rbil[tcl[i]]] = ail[i];
    }
    for(int i = 0; i < tcr.size(); i++) {
        cr[air[i]] = rbir[tcr[i]];
        rcr[rbir[tcr[i]]] = air[i];
    }

    // compute delta(i+1, j) - delta(i, j)
    auto down_delta = [&](int i, int j) {
        if(i >= n) return 0;
        return (0 <= cr[i] && cr[i] < j) + (j <= cl[i] && cl[i] < n);
    };
    // compute delta(i, j+1) - delta(i, j)
    auto right_delta = [&](int i, int j) {
        if(j >= n) return 0;
        return (0 <= rcr[j] && rcr[j] < i) + (i <= rcl[j] && rcl[j] < n);
    };
    int up = 0;
    int dw = 0;
    int j = n;
    int sumup = 0;
    int sumdw = 0;
    vector<int> ret(n, -inf);
    while(j >= 0) {
        while(up < n && sumup < 0) sumup += down_delta(up++, j);
        if(j < n && up > 0 && up == dw) ret[up-1] = j;
        while(dw <= n && sumdw <= 0) sumdw += down_delta(dw++, j);
        if(j > 0 && 0 <= rcl[j-1]+1 && rcl[j-1]+1 < dw) ret[rcl[j-1]] = j-1;
        if(j < n && up <= rcr[j] && rcr[j] <= n) ret[rcr[j]] = j;
        j--;
        sumup -= right_delta(up, j);
        sumdw -= right_delta(dw, j);
    }
    return ret;
}

int main()
{
    int n;
    cin >> n;
    vector<int> a(n), rb(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i]; a[i]--;
    }
    for(int i = 0; i < n; i++) {
        int b;
        cin >> b;
        rb[b-1] = i;
    }

    vector<int> c = unit_monge_multiply(a, rb);
    for(int i = 0; i < n; i++) cout << c[i]+1 << " ";
}