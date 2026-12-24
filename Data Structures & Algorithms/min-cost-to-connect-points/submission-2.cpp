class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        size_t sz = points.size();
        using State = pair<int, int>; // {distance, index}
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push({0, 0});
        vector<int> visited(sz + 1, false);
        size_t cntr = sz;
        int res = 0;
        while(!pq.empty() && cntr > 0){
           
            int distance = pq.top().first;
            int id = pq.top().second;
            cout << distance << " ";
            pq.pop();
            if(visited[id]) continue;
            visited[id] = 1;
            cntr--;
            res += distance;
            for(size_t i = 0; i < sz ; i++){
                if(visited[i]) continue;
                int new_distance = abs(points[id][0] - points[i][0]) + abs(points[id][1] - points[i][1]);
                pq.push({new_distance , i});
            }
        }

        return res;
    }
};
