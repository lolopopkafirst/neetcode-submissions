class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        using State = tuple<int, int, int>; // curr_price, counter_stop, index
        vector<vector<pair<int, int>>> adj(n + 1);
        for(auto& flight : flights){
            adj[flight[0]].push_back({flight[1], flight[2]});
        }
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push({0, -1, src});

        vector<int> best(n+1, INT_MIN);
        while(!pq.empty()){
            auto [price, counter_stop, index] = pq.top();
            pq.pop();
            if(counter_stop > k) continue;
            if(index == dst) return price;
            best[index] = max(best[index], counter_stop);
            for(auto& v : adj[index]){
                // cout << price << " " << v.second << "\n";
                if(counter_stop + 1 <= best[v.first] || best[v.first] == INT_MIN){
                    pq.push({price + v.second, counter_stop + 1, v.first});
                }
            }
        }
        return -1;
    }
};
