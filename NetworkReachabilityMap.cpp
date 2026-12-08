
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <random>
#include <set>

using namespace std;

// ================= NETWORK CLASS =================

class Network {
private:
    int V;
    vector<vector<int>> adj;

public:
    Network(int vertices) {
        V = vertices;
        adj.resize(V + 1);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    const vector<vector<int>>& getAdj() const {
        return adj;
    }

    void displayNetwork() const {
        cout << "\n========== NETWORK ADJACENCY LIST ==========\n";

        for (int i = 1; i <= V; i++) {
            cout << "Device " << i << " -> ";

            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }

            cout << endl;
        }
    }

    bool isIsolated(int device) const {
        for (int neighbor : adj[device]) {
            if (neighbor != device) {
                return false;
            }
        }

        return true;
    }

    void displayIsolatedDevices() const {
        cout << "\n========== ISOLATED DEVICES ==========\n";

        bool found = false;

        for (int i = 1; i <= V; i++) {
            if (isIsolated(i)) {
                cout << "Device " << i << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "No isolated devices.\n";
        }
    }
};

// ================= DFS ALGORITHM =================

vector<int> DFS(const Network& network, int V) {
    const auto& adj = network.getAdj();

    vector<int> labels(V + 1, 0);
    stack<int> st;

    int component = 0;

    for (int i = 1; i <= V; i++) {
        if (labels[i] == 0) {
            component++;

            st.push(i);
            labels[i] = component;

            while (!st.empty()) {
                int current = st.top();
                st.pop();

                for (int neighbor : adj[current]) {
                    if (labels[neighbor] == 0) {
                        labels[neighbor] = component;
                        st.push(neighbor);
                    }
                }
            }
        }
    }

    return labels;
}

// ================= BFS ALGORITHM =================

vector<int> BFS(const Network& network, int V) {
    const auto& adj = network.getAdj();

    vector<int> labels(V + 1, 0);
    queue<int> q;

    int component = 0;

    for (int i = 1; i <= V; i++) {
        if (labels[i] == 0) {
            component++;

            q.push(i);
            labels[i] = component;

            while (!q.empty()) {
                int current = q.front();
                q.pop();

                for (int neighbor : adj[current]) {
                    if (labels[neighbor] == 0) {
                        labels[neighbor] = component;
                        q.push(neighbor);
                    }
                }
            }
        }
    }

    return labels;
}

// ================= DSU CLASS =================

class DSU {
private:
    vector<int> parent;
    vector<int> size;

public:
    DSU(int V) {
        parent.resize(V + 1);
        size.resize(V + 1, 1);

        for (int i = 1; i <= V; i++) {
            parent[i] = i;
        }
    }

    // Find with Path Compression
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    // Union by Size
    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return;
        }

        if (size[rootA] < size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
    }
};

// ================= DSU COMPONENTS =================

vector<int> DSUComponents(const Network& network, int V) {
    const auto& adj = network.getAdj();

    DSU dsu(V);

    // Merge connected devices
    for (int i = 1; i <= V; i++) {
        for (int neighbor : adj[i]) {
            dsu.unite(i, neighbor);
        }
    }

    // Assign component labels
    vector<int> labels(V + 1, 0);
    vector<int> rootLabel(V + 1, 0);

    int component = 0;

    for (int i = 1; i <= V; i++) {
        int root = dsu.find(i);

        if (rootLabel[root] == 0) {
            component++;
            rootLabel[root] = component;
        }

        labels[i] = rootLabel[root];
    }

    return labels;
}

// ================= DISPLAY RESULTS =================

void displayResults(
    const string& algorithm,
    const vector<int>& labels,
    int V
) {
    int totalComponents = 0;

    for (int i = 1; i <= V; i++) {
        totalComponents = max(totalComponents, labels[i]);
    }

    cout << "\n========== " << algorithm << " RESULTS ==========\n";

    cout << "Total Connected Components: "
         << totalComponents << endl;

    for (int c = 1; c <= totalComponents; c++) {
        cout << "Component " << c << ": ";

        for (int i = 1; i <= V; i++) {
            if (labels[i] == c) {
                cout << i << " ";
            }
        }

        cout << endl;
    }

    cout << "\n========== COMPONENT LABELS ==========\n";

    for (int i = 1; i <= V; i++) {
        cout << "Device " << i
             << " -> Component " << labels[i] << endl;
    }
}

// ================= MANUAL RUNTIME BENCHMARK =================

void benchmarkAlgorithms(const Network& network, int V) {
    using namespace chrono;

    const int repetitions = 100;
    long long checksum = 0;

    auto start = steady_clock::now();

    for (int i = 0; i < repetitions; i++) {
        vector<int> result = DFS(network, V);

        for (int label : result) {
            checksum += label;
        }
    }

    auto end = steady_clock::now();

    double dfsTime =
        duration<double, milli>(end - start).count() / repetitions;

    start = steady_clock::now();

    for (int i = 0; i < repetitions; i++) {
        vector<int> result = BFS(network, V);

        for (int label : result) {
            checksum += label;
        }
    }

    end = steady_clock::now();

    double bfsTime =
        duration<double, milli>(end - start).count() / repetitions;

    start = steady_clock::now();

    for (int i = 0; i < repetitions; i++) {
        vector<int> result = DSUComponents(network, V);

        for (int label : result) {
            checksum += label;
        }
    }

    end = steady_clock::now();

    double dsuTime =
        duration<double, milli>(end - start).count() / repetitions;

    cout << "\n========== MANUAL RUNTIME COMPARISON ==========\n";

    cout << "Average runtime over " << repetitions
         << " executions:\n\n";

    cout << fixed << setprecision(6);

    cout << "DFS Runtime : " << dfsTime << " ms\n";
    cout << "BFS Runtime : " << bfsTime << " ms\n";
    cout << "DSU Runtime : " << dsuTime << " ms\n";

    cout << "Benchmark checksum: " << checksum << endl;
}

// ================= UNIQUE EDGE HELPER =================

void addUniqueEdge(
    Network& network,
    set<pair<int, int>>& edges,
    int u,
    int v
) {
    if (u == v) {
        return;
    }

    int a = min(u, v);
    int b = max(u, v);

    if (edges.insert({a, b}).second) {
        network.addEdge(a, b);
    }
}

// ================= NETWORK GENERATORS =================

// 1. Connected Network
Network generateConnectedNetwork(int V) {
    Network network(V);

    for (int i = 1; i < V; i++) {
        network.addEdge(i, i + 1);
    }

    return network;
}

// 2. Disconnected Network
Network generateDisconnectedNetwork(int V, int groupSize) {
    Network network(V);

    for (int start = 1; start <= V; start += groupSize) {
        int end = min(start + groupSize - 1, V);

        for (int i = start; i < end; i++) {
            network.addEdge(i, i + 1);
        }
    }

    return network;
}

// 3. Sparse Random Network
Network generateSparseRandomNetwork(int V) {
    Network network(V);

    set<pair<int, int>> edges;

    for (int i = 1; i < V; i++) {
        addUniqueEdge(network, edges, i, i + 1);
    }

    mt19937 rng(42);
    uniform_int_distribution<int> dist(1, V);

    int targetEdges = 2 * V;

    while (static_cast<int>(edges.size()) < targetEdges) {
        int u = dist(rng);
        int v = dist(rng);

        addUniqueEdge(network, edges, u, v);
    }

    return network;
}

// 4. Dense Network
Network generateDenseNetwork(int V) {
    Network network(V);

    for (int i = 1; i <= V; i++) {
        for (int j = i + 1; j <= V; j++) {
            network.addEdge(i, j);
        }
    }

    return network;
}

// 5. Isolated Network
Network generateIsolatedNetwork(int V) {
    Network network(V);
    return network;
}

// ================= AVERAGE RUNTIME FUNCTION =================

double measureRuntime(
    const Network& network,
    int V,
    vector<int> (*algorithm)(const Network&, int),
    int repetitions
) {
    using namespace chrono;

    long long checksum = 0;

    auto start = steady_clock::now();

    for (int i = 0; i < repetitions; i++) {
        vector<int> result = algorithm(network, V);

        for (int label : result) {
            checksum += label;
        }
    }

    auto end = steady_clock::now();

    if (checksum < 0) {
        cout << checksum;
    }

    return duration<double, milli>(end - start).count()
           / repetitions;
}

// ================= BENCHMARK ONE NETWORK =================

void benchmarkOneNetwork(
    const string& networkName,
    const Network& network,
    int V
) {
    const int repetitions = 20;

    vector<int> dfsLabels = DFS(network, V);
    vector<int> bfsLabels = BFS(network, V);
    vector<int> dsuLabels = DSUComponents(network, V);

    int components = 0;

    for (int i = 1; i <= V; i++) {
        components = max(components, dfsLabels[i]);
    }

    bool correct =
        (dfsLabels == bfsLabels && bfsLabels == dsuLabels);

    double dfsTime =
        measureRuntime(network, V, DFS, repetitions);

    double bfsTime =
        measureRuntime(network, V, BFS, repetitions);

    double dsuTime =
        measureRuntime(network, V, DSUComponents, repetitions);

    cout << "\n--------------------------------------------\n";
    cout << "Network Type: " << networkName << endl;
    cout << "Number of Devices: " << V << endl;
    cout << "Connected Components: " << components << endl;

    cout << "Correctness: "
         << (correct ? "PASSED" : "FAILED") << endl;

    cout << fixed << setprecision(6);

    cout << "\nAverage Runtime (" << repetitions
         << " executions):\n";

    cout << "DFS : " << dfsTime << " ms\n";
    cout << "BFS : " << bfsTime << " ms\n";
    cout << "DSU : " << dsuTime << " ms\n";
}

// ================= AUTOMATIC BENCHMARKING =================

void runGeneratedBenchmarks() {
    cout << "\n============================================\n";
    cout << "       AUTOMATIC NETWORK BENCHMARKING\n";
    cout << "============================================\n";

    Network connected = generateConnectedNetwork(2000);

    benchmarkOneNetwork(
        "Connected Network",
        connected,
        2000
    );

    Network disconnected =
        generateDisconnectedNetwork(2000, 100);

    benchmarkOneNetwork(
        "Disconnected Network",
        disconnected,
        2000
    );

    Network sparse = generateSparseRandomNetwork(2000);

    benchmarkOneNetwork(
        "Sparse Random Network",
        sparse,
        2000
    );

    Network dense = generateDenseNetwork(350);

    benchmarkOneNetwork(
        "Dense Network",
        dense,
        350
    );

    Network isolated = generateIsolatedNetwork(2000);

    benchmarkOneNetwork(
        "Isolated Network",
        isolated,
        2000
    );

    cout << "\n============================================\n";
    cout << "       AUTOMATIC BENCHMARK COMPLETED\n";
    cout << "============================================\n";
}

// ================= INCREMENTAL DSU =================

void runIncrementalDSU() {
    int V, E;

    cout << "\n========== INCREMENTAL DSU ==========\n";

    cout << "Enter number of devices: ";

    if (!(cin >> V) || V < 0) {
        cout << "Invalid number of devices.\n";
        return;
    }

    cout << "Enter number of new connections: ";

    if (!(cin >> E) || E < 0) {
        cout << "Invalid number of connections.\n";
        return;
    }

    DSU dsu(V);

    int components = V;

    cout << "\nInitially, connected components: "
         << components << endl;

    for (int i = 1; i <= E; i++) {
        int u, v;

        cout << "\nEnter connection " << i << " (u v): ";

        if (!(cin >> u >> v)) {
            cout << "Invalid connection input.\n";
            return;
        }

        if (u < 1 || u > V || v < 1 || v > V) {
            cout << "Invalid device numbers. Connection ignored.\n";
            continue;
        }

        int rootU = dsu.find(u);
        int rootV = dsu.find(v);

        if (rootU != rootV) {
            dsu.unite(u, v);
            components--;

            cout << "Connection added successfully.\n";
        }
        else {
            cout << "Devices are already connected.\n";
        }

        cout << "Current connected components: "
             << components << endl;
    }

    cout << "\nFinal number of connected components: "
         << components << endl;
}

// ================= MAIN FUNCTION =================

int main() {
    int V, E;

    cout << "============================================\n";
    cout << "          NETWORK REACHABILITY MAP\n";
    cout << "============================================\n";

    cout << "\nEnter number of devices: ";

    if (!(cin >> V) || V < 0) {
        cout << "Invalid number of devices.\n";
        return 1;
    }

    cout << "Enter number of connections: ";

    if (!(cin >> E) || E < 0) {
        cout << "Invalid number of connections.\n";
        return 1;
    }

    Network network(V);

    cout << "\nEnter connections (u v):\n";

    for (int i = 0; i < E; i++) {
        int u, v;

        if (!(cin >> u >> v)) {
            cout << "Invalid connection input.\n";
            return 1;
        }

        if (u < 1 || u > V || v < 1 || v > V) {
            cout << "Invalid connection ignored: "
                 << u << " " << v << endl;
            continue;
        }

        network.addEdge(u, v);
    }

    // Display Network
    network.displayNetwork();

    // DFS
    vector<int> dfsLabels = DFS(network, V);
    displayResults("DFS", dfsLabels, V);

    // Isolated Devices
    network.displayIsolatedDevices();

    // BFS
    vector<int> bfsLabels = BFS(network, V);
    displayResults("BFS", bfsLabels, V);

    // DSU
    vector<int> dsuLabels = DSUComponents(network, V);
    displayResults("DSU", dsuLabels, V);

    // Compare Algorithms
    cout << "\n========== ALGORITHM COMPARISON ==========\n";

    if (dfsLabels == bfsLabels && bfsLabels == dsuLabels) {
        cout << "All three algorithms produced identical results.\n";
    }
    else {
        cout << "Mismatch detected between algorithms.\n";
    }

    // Manual Runtime Benchmark
    benchmarkAlgorithms(network, V);

    // Automatic Network Benchmarking
    runGeneratedBenchmarks();

    // Incremental DSU
    runIncrementalDSU();

    cout << "\n============================================\n";
    cout << "              ANALYSIS COMPLETED\n";
    cout << "============================================\n";

    return 0;
}