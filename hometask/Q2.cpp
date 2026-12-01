#include <iostream>
using namespace std;

const int MAX = 20;

int oldNet[MAX][MAX];
int newNet[MAX][MAX];

int parentArr[MAX];
bool visited[MAX];
int state[MAX];
int loopStart, loopEnd;

bool dfsUndirected(int u, int n) {
    visited[u] = true;
    for (int v = 0; v < n; v++) {
        if (oldNet[u][v] == 1) {
            if (!visited[v]) {
                parentArr[v] = u;
                if (dfsUndirected(v, n)) return true;
            } else if (v != parentArr[u]) {
                loopStart = v;
                loopEnd = u;
                return true;
            }
        }
    }
    return false;
}

bool dfsDirected(int u, int n) {
    state[u] = 1;
    for (int v = 0; v < n; v++) {
        if (newNet[u][v] == 1) {
            if (state[v] == 1) {
                loopStart = v;
                loopEnd = u;
                return true;
            }
            if (state[v] == 0) {
                parentArr[v] = u;
                if (dfsDirected(v, n)) return true;
            }
        }
    }
    state[u] = 2;
    return false;
}

bool findLoop(int n, bool directed) {
    for (int i = 0; i < n; i++) {
        visited[i] = false;
        state[i] = 0;
        parentArr[i] = -1;
    }
    for (int s = 0; s < n; s++) {
        if (directed) {
            if (state[s] == 0 && dfsDirected(s, n)) return true;
        } else {
            if (!visited[s] && dfsUndirected(s, n)) return true;
        }
    }
    return false;
}

void printLoop() {
    int path[MAX];
    int len = 0;
    int curr = loopEnd;
    while (curr != loopStart) {
        path[len++] = curr;
        curr = parentArr[curr];
    }
    path[len++] = loopStart;

    cout << "  Loop found: ";
    for (int i = len - 1; i >= 0; i--) cout << path[i] << " -> ";
    cout << loopStart << endl;
}

int inspect(int n, bool directed) {
    int removedA[MAX * MAX], removedB[MAX * MAX];
    int removed = 0;

    while (findLoop(n, directed)) {
        printLoop();
        if (directed) {
            cout << "  Remove pipe " << loopEnd << " -> " << loopStart << endl;
            newNet[loopEnd][loopStart] = 0;
        } else {
            cout << "  Remove pipe " << loopEnd << " - " << loopStart << endl;
            oldNet[loopEnd][loopStart] = 0;
            oldNet[loopStart][loopEnd] = 0;
        }
        removedA[removed] = loopEnd;
        removedB[removed] = loopStart;
        removed++;
    }

    if (removed == 0) {
        cout << "  No loops found." << endl;
    } else {
        cout << "  Pipes removed: ";
        for (int i = 0; i < removed; i++) {
            cout << removedA[i] << (directed ? "->" : "-") << removedB[i];
            if (i < removed - 1) cout << ", ";
        }
        cout << endl;
    }
    cout << "  Network is safe. Pipes removed: " << removed << endl;
    return removed;
}

int readNetwork(int g[MAX][MAX], bool directed) {
    int n, m;
    cout << "Number of junctions (1 to " << MAX << "): ";
    cin >> n;
    if (n < 1 || n > MAX) {
        cout << "Invalid number of junctions." << endl;
        return -1;
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) g[i][j] = 0;

    cout << "Number of pipes: ";
    cin >> m;
    cout << "Enter each pipe as two junction numbers"
         << (directed ? " (a b means water flows a -> b):" : ":") << endl;
    for (int k = 0; k < m; k++) {
        int a, b;
        cin >> a >> b;
        if (a < 0 || a >= n || b < 0 || b >= n || a == b) {
            cout << "  Skipped invalid pipe " << a << " " << b << endl;
            continue;
        }
        g[a][b] = 1;
        if (!directed) g[b][a] = 1;
    }
    return n;
}

int main() {
    cout << "=== OLD NETWORK (two-way pipes) ===" << endl;
    int n1 = readNetwork(oldNet, false);
    if (n1 == -1) return 0;

    cout << "\n=== NEW NETWORK (one-way pipes) ===" << endl;
    int n2 = readNetwork(newNet, true);
    if (n2 == -1) return 0;

    cout << "\n--- Inspecting old network ---" << endl;
    int r1 = inspect(n1, false);

    cout << "\n--- Inspecting new network ---" << endl;
    int r2 = inspect(n2, true);

    cout << "\nBoth networks are safe. Total pipes removed: " << r1 + r2 << endl;
    return 0;
}
