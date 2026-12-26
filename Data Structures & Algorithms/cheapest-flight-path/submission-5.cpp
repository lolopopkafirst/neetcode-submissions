class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for(const auto& flight : flights){
            adj[flight[0]].push_back({flight[1], flight[2]}); // {index_to, price}
        }
        vector<int> best(n + 1, INT_MAX);
        best[src] = 0;
        vector<int> temp = best; // copy assignment 
        queue<int> q; // from_index
        q.push(src);
        for(int i = 0 ; i <= k ; i++){
            queue<int> nq;
            while(!q.empty()){
                int from = q.front();
                int price = best[from]; 
                q.pop();
                if(price == INT_MAX) continue; 
                for(const auto& v : adj[from]){
                    int to = v.first;
                    if(temp[to] > price + v.second){
                        nq.push(to);
                        temp[to] = price + v.second;
                    }
            
                    // cout << from << " " << to << " " << temp[to] << '\n';
                    
                }
            }
            q = std::move(nq);
            best = temp;
        }
        return best[dst] == INT_MAX ? -1 : best[dst];
    }
};
