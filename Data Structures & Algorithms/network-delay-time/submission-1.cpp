class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {   
        vector<vector<pair<int, int>>> adj(n + 1);
        for(auto& time : times){
            int source = time[0], target = time[1], cost = time[2];
            adj[source].push_back({target, cost});
        }
        using State = pair<int, int>;
        priority_queue<State, vector<State>, greater<State>> pq;

        vector<bool> visited(n + 1, false);
        visited[0] = 1;
        pq.push({0, k});
        int res = 0;
       
        while(!pq.empty() && n > 0){
            auto [distance, node] = pq.top();
            pq.pop();
            if(visited[node]) continue;
            visited[node] = 1;
            n--;
            res = distance;
            for(auto& [target, cost] : adj[node]){
                if(!visited[target]){
                    pq.push({cost + distance, target});
                }
            }
        }
        return n == 0 ? res : -1;
    }
};
