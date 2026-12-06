class Solution {
    vector<vector<int>> graph;
    unordered_map<int, int> nodes_to_ID;
    unordered_map<int, int> ID_to_nodes;

    vector<int> circuit;

    int extra_start {-1};
    int extra_end {-1};

    void init(vector<vector<int>>& pairs) {
        unordered_map<int, int> occurances;

        for (const auto& pair : pairs) {
            if (!nodes_to_ID.contains(pair[0])) {
                nodes_to_ID[pair[0]] = nodes_to_ID.size();
                ID_to_nodes[nodes_to_ID.size() - 1] = pair[0];
                graph.push_back(vector<int> ());
            }
            if (!nodes_to_ID.contains(pair[1])) {
                nodes_to_ID[pair[1]] = nodes_to_ID.size();
                ID_to_nodes[nodes_to_ID.size() - 1] = pair[1];
                graph.push_back(vector<int> ());
            }

            graph[nodes_to_ID[pair[0]]].push_back(nodes_to_ID[pair[1]]);
            ++occurances[nodes_to_ID[pair[0]]];
            --occurances[nodes_to_ID[pair[1]]];
        }

        // adding an extra edge in order to create an Eulerian circuit
        for (const auto& x : occurances) {
            if (x.second == 1) {
                extra_end = x.first;
            } else if (x.second == -1) {
                extra_start = x.first;
            }
        }

        if (extra_start != -1 && extra_end != -1) {
            graph[extra_start].push_back(extra_end);
        }
    }

    int find_start() {
        // we have to remove an extra edge, that we have added
        for (int i = circuit.size() - 1; i >= 1; --i) {
            if (circuit[i] == extra_start && circuit[i - 1] == extra_end) {
                return i - 1;
            }
        }
        return circuit.size() - 1;
    }

    void fill(int start, int end, vector<vector<int>>& answer) {
        for (int i {start}; i > end; --i) {
            int first {ID_to_nodes[circuit[i]]};
            int second {ID_to_nodes[circuit[i - 1]]};
            answer.push_back({first, second});
        }
    }
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        init(pairs);

        stack<int> path;
        path.push(0);

        int node {};
        while (!path.empty()) {
            if (graph[node].size()) {
                int next {graph[node].back()};
                graph[node].pop_back();
                path.push(node);

                node = next;
            } else {
                circuit.push_back(node);
                node = path.top();
                path.pop();
            }
        }

        vector<vector<int>> answer;
        int start_of_chain {find_start()};
        fill(start_of_chain, 0, answer);
        fill(circuit.size() - 1, start_of_chain + 1, answer);
        return answer;
    }
};