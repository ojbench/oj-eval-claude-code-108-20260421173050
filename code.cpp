#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if(!(cin >> n >> m)) return 0;
    struct Chunk { int w; long long v; };
    vector<Chunk> items;
    long long base = 0;
    for(int i=0;i<n;i++){
        long long p, w, v;
        cin >> p >> w >> v;
        if(w <= 0){
            if(v > 0 && p > 0) base += v * p;
            // zero-weight non-positive value items don't affect optimal value
            continue;
        }
        // binary optimization for bounded knapsack
        long long k = 1;
        long long cnt = p;
        while(cnt > 0){
            long long take = min(k, cnt);
            items.push_back({int(w * take), v * take});
            cnt -= take;
            k <<= 1;
        }
    }

    vector<long long> dp(m+1, 0);
    for(const auto &it : items){
        int ww = it.w;
        long long vv = it.v;
        for(int j = m; j >= ww; --j){
            long long cand = dp[j - ww] + vv;
            if(cand > dp[j]) dp[j] = cand;
        }
    }

    cout << (base + dp[m]) << '\n';
    return 0;
}
