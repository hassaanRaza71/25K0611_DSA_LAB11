#include <iostream>
using namespace std;

const int MAX = 20;
const int MAX_EDGES = 200;
const int INF = 1000000000;

struct Edge {
    int u, v, cost;
};

int N;
string names[MAX];
Edge links[MAX_EDGES];
int M;
Edge oldLinks[MAX_EDGES];
int K;
int budget;
int costMatrix[MAX][MAX];

int parentUF[MAX];

int findSet(int x) {
    if (parentUF[x] == x) return x;
    return findSet(parentUF[x]);
}

void unionSet(int a, int b) {
    parentUF[findSet(a)] = findSet(b);
}

void sortByCost(Edge arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j].cost < arr[minIdx].cost) minIdx = j;
        Edge temp = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = temp;
    }
}

int kruskal() {
    for (int i = 0; i < N; i++) parentUF[i] = i;

    cout << "\n=== Kruskal ===" << endl;
    for (int k = 0; k < K; k++) {
        int a = oldLinks[k].u, b = oldLinks[k].v;
        if (findSet(a) != findSet(b)) {
            unionSet(a, b);
            cout << "  Old link used: " << names[a] << " - " << names[b] << " (free)" << endl;
        }
    }

    Edge sorted[MAX_EDGES];
    for (int i = 0; i < M; i++) sorted[i] = links[i];
    sortByCost(sorted, M);

    int total = 0;
    for (int i = 0; i < M; i++) {
        int a = sorted[i].u, b = sorted[i].v;
        if (findSet(a) != findSet(b)) {
            unionSet(a, b);
            total += sorted[i].cost;
            cout << "  New link: " << names[a] << " - " << names[b]
                 << " (cost " << sorted[i].cost << ")" << endl;
        }
    }
    cout << "  Kruskal total extra cost: " << total << endl;
    return total;
}

int prim() {
    int key[MAX], parent[MAX];
    bool inTree[MAX];
    for (int i = 0; i < N; i++) {
        key[i] = INF;
        parent[i] = -1;
        inTree[i] = false;
    }

    cout << "\n=== Prim ===" << endl;
    int total = 0;
    for (int count = 0; count < N; count++) {
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!inTree[i] && (u == -1 || key[i] < key[u])) u = i;
        if (key[u] == INF) key[u] = 0;
        inTree[u] = true;

        if (parent[u] != -1) {
            total += key[u];
            cout << "  " << names[parent[u]] << " - " << names[u];
            if (key[u] == 0) cout << " (old link, free)" << endl;
            else cout << " (cost " << key[u] << ")" << endl;
        }

        for (int v = 0; v < N; v++) {
            if (costMatrix[u][v] != -1 && !inTree[v] && costMatrix[u][v] < key[v]) {
                key[v] = costMatrix[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "  Prim total extra cost: " << total << endl;
    return total;
}

void connectWithinBudget() {
    int key[MAX], parent[MAX];
    bool inTree[MAX];
    for (int i = 0; i < N; i++) {
        key[i] = INF;
        parent[i] = -1;
        inTree[i] = false;
    }
    key[0] = 0;

    int spent = 0, connected = 0;
    cout << "\nConnecting from " << names[0] << " within budget " << budget << ":" << endl;
    while (true) {
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!inTree[i] && key[i] != INF && (u == -1 || key[i] < key[u])) u = i;
        if (u == -1) break;
        if (spent + key[u] > budget) break;

        inTree[u] = true;
        spent += key[u];
        connected++;
        if (parent[u] == -1) cout << "  Start: " << names[u] << endl;
        else cout << "  + " << names[parent[u]] << " - " << names[u]
                  << " (cost " << key[u] << ", spent " << spent << ")" << endl;

        for (int v = 0; v < N; v++) {
            if (costMatrix[u][v] != -1 && !inTree[v] && costMatrix[u][v] < key[v]) {
                key[v] = costMatrix[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "  Villages connected: " << connected << " (cost " << spent << ")" << endl;
}

void printUnreachable() {
    cout << "\nVillages that can never be connected to " << names[0] << ": ";
    bool any = false;
    for (int i = 0; i < N; i++) {
        if (findSet(i) != findSet(0)) {
            if (any) cout << ", ";
            cout << names[i];
            any = true;
        }
    }
    if (!any) cout << "none";
    cout << endl;
}

bool validVillage(int x) { return x >= 0 && x < N; }

int main() {
    cout << "Number of villages (1 to " << MAX << "): ";
    cin >> N;
    if (N < 1 || N > MAX) { cout << "Invalid number of villages." << endl; return 0; }
    cin.ignore(1000, '\n');
    for (int i = 0; i < N; i++) {
        cout << "Village " << i << " name: ";
        getline(cin, names[i]);
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) costMatrix[i][j] = -1;

    int count;
    cout << "Number of possible cable links: ";
    cin >> count;
    M = 0;
    cout << "Enter each as 'a b cost':" << endl;
    for (int k = 0; k < count; k++) {
        int a, b, c;
        cin >> a >> b >> c;
        if (!validVillage(a) || !validVillage(b) || a == b || c < 0 || M == MAX_EDGES) {
            cout << "  Skipped invalid link " << a << " " << b << " " << c << endl;
            continue;
        }
        links[M].u = a; links[M].v = b; links[M].cost = c;
        M++;
        if (costMatrix[a][b] == -1 || c < costMatrix[a][b]) {
            costMatrix[a][b] = c;
            costMatrix[b][a] = c;
        }
    }

    cout << "Number of old links: ";
    cin >> count;
    K = 0;
    cout << "Enter each as 'a b':" << endl;
    for (int k = 0; k < count; k++) {
        int a, b;
        cin >> a >> b;
        if (!validVillage(a) || !validVillage(b) || a == b || K == MAX_EDGES) {
            cout << "  Skipped invalid old link " << a << " " << b << endl;
            continue;
        }
        oldLinks[K].u = a; oldLinks[K].v = b; oldLinks[K].cost = 0;
        K++;
        costMatrix[a][b] = 0;
        costMatrix[b][a] = 0;
    }

    cout << "Budget (lakh rupees): ";
    cin >> budget;

    int kTotal = kruskal();
    int pTotal = prim();

    if (kTotal == pTotal) cout << "\nBoth totals match: " << kTotal << " lakh" << endl;
    else cout << "\nTotals differ! Kruskal " << kTotal << ", Prim " << pTotal << endl;

    if (kTotal > budget) {
        cout << "Total " << kTotal << " is over the budget of " << budget << "." << endl;
        connectWithinBudget();
    } else {
        cout << "Total " << kTotal << " is within the budget of " << budget << "." << endl;
    }

    printUnreachable();
    return 0;
}
