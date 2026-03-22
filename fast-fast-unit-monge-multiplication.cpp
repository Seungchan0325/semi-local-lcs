//구현 2. mmap/write 이용
#pragma GCC optimize("O3")
#pragma GCC target("avx2")
#include <bits/stdc++.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
using namespace std;

/////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Author : jinhan814
 * Date : 2021-05-06
 * Source : https://blog.naver.com/jinhan814/222266396476
 * Description : FastIO implementation for cin, cout. (mmap ver.)
 */
constexpr int SZ = 1 << 20;

class INPUT {
private:
    char* p;
    bool __END_FLAG__, __GETLINE_FLAG__;
public:
    explicit operator bool() { return !__END_FLAG__; }
    INPUT() {
        struct stat st; fstat(0, &st);
        p = (char*)mmap(0, st.st_size, PROT_READ, MAP_SHARED, 0, 0);
    }
    bool IsBlank(char c) { return c == ' ' || c == '\n'; }
    bool IsEnd(char c) { return c == '\0'; }
    char _ReadChar() { return *p++; }
    char ReadChar() {
        char ret = _ReadChar();
        for (; IsBlank(ret); ret = _ReadChar());
        return ret;
    }
    template<typename T> T ReadInt() {
        T ret = 0; char cur = _ReadChar(); bool flag = 0;
        for (; IsBlank(cur); cur = _ReadChar());
        if (cur == '-') flag = 1, cur = _ReadChar();
        for (; !IsBlank(cur) && !IsEnd(cur); cur = _ReadChar()) ret = 10 * ret + (cur & 15);
        if (IsEnd(cur)) __END_FLAG__ = 1;
        return flag ? -ret : ret;
    }
    string ReadString() {
        string ret; char cur = _ReadChar();
        for (; IsBlank(cur); cur = _ReadChar());
        for (; !IsBlank(cur) && !IsEnd(cur); cur = _ReadChar()) ret.push_back(cur);
        if (IsEnd(cur)) __END_FLAG__ = 1;
        return ret;
    }
    double ReadDouble() {
        string ret = ReadString();
        return stod(ret);
    }
    string getline() {
        string ret; char cur = _ReadChar();
        for (; cur != '\n' && !IsEnd(cur); cur = _ReadChar()) ret.push_back(cur);
        if (__GETLINE_FLAG__) __END_FLAG__ = 1;
        if (IsEnd(cur)) __GETLINE_FLAG__ = 1;
        return ret;
    }
    friend INPUT& getline(INPUT& in, string& s) { s = in.getline(); return in; }
} _in;

class OUTPUT {
private:
    char write_buf[SZ];
    int write_idx;
public:
    ~OUTPUT() { Flush(); }
    explicit operator bool() { return 1; }
    void Flush() {
        write(1, write_buf, write_idx);
        write_idx = 0;
    }
    void WriteChar(char c) {
        if (write_idx == SZ) Flush();
        write_buf[write_idx++] = c;
    }
    template<typename T> int GetSize(T n) {
        int ret = 1;
        for (n = n >= 0 ? n : -n; n >= 10; n /= 10) ret++;
        return ret;
    }
    template<typename T> void WriteInt(T n) {
        int sz = GetSize(n);
        if (write_idx + sz >= SZ) Flush();
        if (n < 0) write_buf[write_idx++] = '-', n = -n;
        for (int i = sz; i --> 0; n /= 10) write_buf[write_idx + i] = n % 10 | 48;
        write_idx += sz;
    }
    void WriteString(string s) { for (auto& c : s) WriteChar(c); }
    void WriteDouble(double d) { WriteString(to_string(d)); }
} _out;

/* operators */
INPUT& operator>> (INPUT& in, char& i) { i = in.ReadChar(); return in; }
INPUT& operator>> (INPUT& in, string& i) { i = in.ReadString(); return in; }
template<typename T, typename std::enable_if_t<is_arithmetic_v<T>>* = nullptr>
INPUT& operator>> (INPUT& in, T& i) {
    if constexpr (is_floating_point_v<T>) i = in.ReadDouble();
    else if constexpr (is_integral_v<T>) i = in.ReadInt<T>(); return in; }

OUTPUT& operator<< (OUTPUT& out, char i) { out.WriteChar(i); return out; }
OUTPUT& operator<< (OUTPUT& out, string i) { out.WriteString(i); return out; }
template<typename T, typename std::enable_if_t<is_arithmetic_v<T>>* = nullptr>
OUTPUT& operator<< (OUTPUT& out, T i) {
    if constexpr (is_floating_point_v<T>) out.WriteDouble(i);
    else if constexpr (is_integral_v<T>) out.WriteInt<T>(i); return out; }

/* macros */
#define fastio 1
#define cin _in
#define cout _out
#define istream INPUT
#define ostream OUTPUT
/////////////////////////////////////////////////////////////////////////////////////////////

const int MAXN = 505050;

int n;
unsigned char msk[MAXN];
int a0[MAXN], a1[MAXN], b0[MAXN], b1[MAXN], ai[20][MAXN], bi[20][MAXN], c0[MAXN], c1[MAXN], rc[MAXN];

void unit_monge_multiply(int* a0, int* a1, int* b0, int* b1, int* c0, int* c1, int s, int e, int dep)
{
    if(e-s == 1) {
        c0[s] = s;
        return;
    }

    int m = (s+e)/2;
    auto split = [](int* a0, int* a1, int ai[][MAXN], int s, int e, int dep) {
        int m = (s + e) / 2;
        int p = s, q = m;
        for(int i = s; i < e; i++) {
            if(a0[i] < m) {
                ai[dep][p] = i;
                a1[p] = a0[i];
                p++;
            } else {
                ai[dep][q] = i;
                a1[q] = a0[i];
                q++;
            }
        }
    };

    split(a0, a1, ai, s, e, dep);
    split(b0, b1, bi, s, e, dep);

    unit_monge_multiply(a1, a0, b1, b0, c1, c0, s, m, dep+1);
    unit_monge_multiply(a1, a0, b1, b0, c1, c0, m, e, dep+1);

    for(int i = s; i < e; i++) {
        c0[ai[dep][i]] = bi[dep][c1[i]];
        rc[bi[dep][c1[i]]] = ai[dep][i];
        msk[ai[dep][i]] = i < m;
    }

    // compute delta(i+1, j) - delta(i, j)
    auto down_delta = [&](int i, int j) -> int {
        if(i < s || i >= e) return 0;
        if(msk[i]) return j <= c0[i];
        else return c0[i] < j;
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
        if(j < e && i > s && right_delta(i, j)) c0[i-1] = j;
        sum -= right_delta(i, --j);
    }
    return;
}

int main()
{
    // ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin >> n;
    for(int i = 0; i < n; i++) {
        cin >> a0[i]; a0[i]--;
    }
    for(int i = 0; i < n; i++) {
        int x; cin >> x;
        b0[x-1] = i;
    }

    unit_monge_multiply(a0, a1, b0, b1, c0, c1, 0, n, 0);
    for(int i = 0; i < n; i++) cout << c0[i] + 1 << " ";
}