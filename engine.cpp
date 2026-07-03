#include <bits/stdc++.h>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;
struct Edge {
    int to;
    double weight;
    long long cap;
    long long flow = 0;
    int rev = -1;
};
struct Graph {
    int n;
    vector<vector<Edge>> adj;
    Graph(int vertices) {
        n = vertices;
        adj.resize(vertices);
    }
    void addEdge(int from, int to, double w, long long cap) {
        Edge a = {to, w, cap, 0, (int)adj[to].size()};
    Edge b = {from, 0, 0,   0, (int)adj[from].size()};

    adj[from].push_back(a);
    adj[to].push_back(b);
    }
};
Graph buildGraph(const json& input) {
    int n = input.at("num_nodes").get<int>();
    Graph g(n);
    for (auto& e : input.at("edges")) {
        int u = e.at("from").get<int>();
        int v = e.at("to").get<int>();
        double w = e.value("weight", 1.0);
        long long cap = e.value("capacity", 0LL);
        g.addEdge(u, v, w, cap);
        if (e.value("undirected", false)) {
            g.addEdge(v, u, w, cap);
        }
    }
    return g;
}
Graph buildGraphForDijkstra(const json& input) {
    int n = input.at("num_nodes").get<int>();
    Graph g(n);
    for (auto& e : input.at("edges")) {
        int u = e.at("from").get<int>();
        int v = e.at("to").get<int>();
        double w = e.value("weight", 1.0);
        Edge a = {v,w,0,0,0};
        g.adj[u].push_back(a);
        if (e.value("undirected", false)) {
            Edge b = {u,w,0,0,0};
            g.adj[v].push_back(b);
        }
    }
    return g;
}
json runDijkstra(const Graph& g, int source, int target) {
    vector<double> dist(g.n, numeric_limits<double>::infinity());
    vector<int> parent(g.n, -1);
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;

    dist[source] = 0.0;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto node = pq.top();
        double d = node.first;
        int u = node.second;
        pq.pop();
        if (d > dist[u]) continue;
        for (auto& e : g.adj[u]) {
            double nd = d + e.weight;
            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                parent[e.to] = u;
                pq.push({nd, e.to});
            }
        }
    }

    json result;
    if (dist[target] == numeric_limits<double>::infinity()) {
        result["found"] = false;
        return result;
    }

    vector<int> path;
    for (int cur = target; cur != -1; cur = parent[cur]) path.push_back(cur);
    reverse(path.begin(), path.end());

    result["found"] = true;
    result["distance"] = dist[target];
    result["path"] = path;
    return result;
}
bool bfs(Graph& g, int source, int sink, int n, vector<int>& level){
    queue<int> q;
    q.push(source);
    level[source]= 0;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto &u: g.adj[node]){
            if(level[u.to]==-1 && u.cap-u.flow>0){
                level[u.to] = level[node]+1;
                q.push(u.to);
            }
        }
    }
    return level[sink]!=-1;
}
long long dfs(Graph& g, long long pushed, int source, int sink, vector<int>& level, vector<int>& ptr){
    if(source==sink) return pushed;
    if(pushed==0) return 0;
    for(int &i = ptr[source]; i<g.adj[source].size(); i++){
        auto &u = g.adj[source][i];
        if(u.cap-u.flow==0 || level[u.to]!=level[source]+1) continue;
        long long fl = dfs(g, min(pushed, u.cap-u.flow), u.to, sink, level, ptr);
        if(fl==0) continue;
        u.flow+=fl;
        g.adj[u.to][u.rev].flow-=fl;
        return fl;
    }
    level[source] = -1;
    return 0;
}
json runDinic(Graph& g, int source, int target) {
    json result;
    long long flow = 0;
    vector<int> level(g.n,-1);
    vector<int> ptr(g.n,0);
    while(bfs(g, source, target, g.adj.size(), level)){
        fill(ptr.begin(), ptr.end(),0);
        long long pushed = dfs(g,LLONG_MAX, source, target, level,ptr);
        while(pushed){
            flow+=pushed;
            pushed = dfs(g,LLONG_MAX, source, target, level,ptr);
        }
        fill(level.begin(), level.end(), -1);
    }
    result["found"] = true;
    result["max_flow"] = flow;
    return result;
}
json runMinCut(Graph& g, int source, int target) {
    json result;
    vector<int> level(g.n, -1);
    vector<int> ptr(g.n, 0);
    while (bfs(g, source, target, g.adj.size(), level)) {
        fill(ptr.begin(), ptr.end(), 0);
        while (dfs(g, LLONG_MAX, source, target, level, ptr));
        fill(level.begin(), level.end(), -1);
    }
    vector<bool> vis(g.n);
    vis[source]=true;
    queue<int> q;
    q.push(source);
    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto u: g.adj[node]){
            if(u.cap-u.flow>0&& !vis[u.to]){
                vis[u.to]=true;
                q.push(u.to);
            }
        }
    }
    long long mincut_weight = 0;
    json cut_edges = json::array();

    for(int i = 0; i < g.n; i++){
        if (!vis[i]) continue; // Only look at edges leaving the source component
        for(auto& u: g.adj[i]){
            if(!vis[u.to]&&u.cap>0) {
                mincut_weight += u.cap; // Sum original capacity
                cut_edges.push_back({{"from", i}, {"to", u.to}});
            }
        }
    }

    // 4. Populate JSON result
    result["found"] = true;
    result["min_cut_value"] = mincut_weight;
    result["cut_edges"] = cut_edges;
    return result;
}
int main() {
    ostringstream ss;
    ss << cin.rdbuf();
    string input_str = ss.str();

    json input;
    try {
        input = json::parse(input_str);
    } catch (const exception& ex) {
        json err;
        err["error"] = string("invalid JSON input: ") + ex.what();
        cout << err.dump() << endl;
        return 1;
    }

    string algorithm = input.value("algorithm", "");
    int source = input.value("source", 0);
    int target = input.value("target", 0);

    json result;
    try {
        if (algorithm == "dijkstra") {
            Graph g = buildGraphForDijkstra(input);
            result = runDijkstra(g, source, target);
        } else if (algorithm == "dinic") {
            Graph g = buildGraph(input);
            result = runDinic(g, source, target);
        } else if (algorithm == "min_cut") {
            Graph g = buildGraph(input);
            result = runMinCut(g, source, target);
        }
        else {
            result["error"] = "unknown algorithm";
            }
    } catch (const exception& ex) {
        result = json{};
        result["error"] = string("runtime error: ") + ex.what();
        cout << result.dump() << endl;
        return 1;
    }

    result["algorithm"] = algorithm;
    cout << result.dump() << endl;
    return 0;
}