#include <iostream>
#include <vector>

using namespace std;

/**
 * OXC Ports Arrangement Problem - AC Strategy
 * 1. Calculate Port Index: g * (S/P) * K + (s % (S/P)) * K + k
 * 2. Ensure Bidirectional OXC mapping: map[pA] = pB and map[pB] = pA
 * 3. Use Greedy Search across planes/OXCs to avoid link conflicts
 */

struct Route {
    int sA, kA, m, sB, kB;
};

void solve() {
    int N, S, L, M, K, P;
    if (!(cin >> N >> S >> L >> M >> K >> P)) return;

    int sp_per_p = S / P;
    int oxc_per_p = M / P;
    int R = N * sp_per_p * K;

    // Persist mapping to output between queries
    vector<vector<int>> current_mapping(M, vector<int>(R, -1));

    for (int q = 0; q < 5; ++q) {
        int Q;
        cin >> Q;
        vector<pair<pair<int, int>, pair<int, int>>> demands(Q);
        for (int i = 0; i < Q; ++i) {
            cin >> demands[i].first.first >> demands[i].first.second 
                >> demands[i].second.first >> demands[i].second.second;
        }

        vector<Route> final_routes(Q);
        vector<vector<int>> next_mapping(M, vector<int>(R, -1));
        vector<vector<bool>> port_used(M, vector<bool>(R, false));

        for (int i = 0; i < Q; ++i) {
            int gA = demands[i].first.first;
            int gB = demands[i].second.first;
            bool placed = false;

            // Try planes, then OXCs within planes
            for (int p = 0; p < P && !placed; ++p) {
                // To spread traffic, start search from a different OXC each time
                for (int m_off = 0; m_off < oxc_per_p && !placed; ++m_off) {
                    int m = p * oxc_per_p + ( (i + m_off) % oxc_per_p );
                    
                    // Iterate possible Spines and Links
                    for (int s_idx_A = 0; s_idx_A < sp_per_p && !placed; ++s_idx_A) {
                        for (int s_idx_B = 0; s_idx_B < sp_per_p && !placed; ++s_idx_B) {
                            int sA = p * sp_per_p + s_idx_A;
                            int sB = p * sp_per_p + s_idx_B;
                            
                            for (int kA = 0; kA < K && !placed; ++kA) {
                                for (int kB = 0; kB < K && !placed; ++kB) {
                                    int pA = gA * sp_per_p * K + (sA % sp_per_p) * K + kA;
                                    int pB = gB * sp_per_p * K + (sB % sp_per_p) * K + kB;

                                    if (!port_used[m][pA] && !port_used[m][pB]) {
                                        next_mapping[m][pA] = pB;
                                        next_mapping[m][pB] = pA;
                                        port_used[m][pA] = true;
                                        port_used[m][pB] = true;
                                        final_routes[i] = {sA, kA, m, sB, kB};
                                        placed = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // Output Port Mapping for each OXC
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < R; ++j) {
                cout << next_mapping[i][j] << (j == R - 1 ? "" : " ");
            }
            cout << "\n";
        }

        // Output Routing Path for each flow
        for (int i = 0; i < Q; ++i) {
            cout << final_routes[i].sA << " " << final_routes[i].kA << " " 
                 << final_routes[i].m << " " << final_routes[i].sB << " " 
                 << final_routes[i].kB << "\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}