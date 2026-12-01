#include <iostream>
using namespace std;

const int MAX = 20;

int N;
string names[MAX];
int adj[MAX][MAX];

struct ListNode {
    int v;
    ListNode* next;
};
ListNode* head[MAX];

void clearList() {
    for (int i = 0; i < N; i++) {
        while (head[i] != NULL) {
            ListNode* temp = head[i];
            head[i] = head[i]->next;
            delete temp;
        }
    }
}

void buildList() {
    clearList();
    for (int u = 0; u < N; u++) {
        ListNode* tail = NULL;
        for (int v = 0; v < N; v++) {
            if (adj[u][v] == 1) {
                ListNode* node = new ListNode;
                node->v = v;
                node->next = NULL;
                if (head[u] == NULL) head[u] = node;
                else tail->next = node;
                tail = node;
            }
        }
    }
}

struct QNode {
    int data;
    QNode* next;
};

class Queue {
private:
    QNode* front;
    QNode* rear;
public:
    Queue() { front = NULL; rear = NULL; }
    ~Queue() { while (!isEmpty()) dequeue(); }
    bool isEmpty() { return front == NULL; }

    void enqueue(int x) {
        QNode* temp = new QNode;
        temp->data = x;
        temp->next = NULL;
        if (rear == NULL) { front = temp; rear = temp; }
        else { rear->next = temp; rear = temp; }
    }

    int dequeue() {
        QNode* temp = front;
        int x = temp->data;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        return x;
    }
};

int readInt(string prompt) {
    int x;
    cout << prompt;
    if (!(cin >> x)) {
        cin.clear();
        x = -1;
    }
    cin.ignore(1000, '\n');
    return x;
}

int readBuilding(string prompt) {
    int b = readInt(prompt);
    if (b < 0 || b >= N) {
        cout << "  Invalid building number (0 to " << N - 1 << ")." << endl;
        return -1;
    }
    return b;
}

void listBuildings() {
    for (int i = 0; i < N; i++) cout << "  " << i << ". " << names[i] << endl;
}

void bfs(int src, int dist[], int parent[]) {
    for (int i = 0; i < N; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }
    Queue q;
    dist[src] = 0;
    q.enqueue(src);

    while (!q.isEmpty()) {
        int u = q.dequeue();
        for (ListNode* curr = head[u]; curr != NULL; curr = curr->next) {
            int v = curr->v;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.enqueue(v);
            }
        }
    }
}

void printRoute(int parent[], int v) {
    if (parent[v] == -1) {
        cout << names[v];
        return;
    }
    printRoute(parent, parent[v]);
    cout << " -> " << names[v];
}

void dfs(int u, bool visited[]) {
    visited[u] = true;
    for (ListNode* curr = head[u]; curr != NULL; curr = curr->next) {
        if (!visited[curr->v]) dfs(curr->v, visited);
    }
}

void checkReachability() {
    bool visited[MAX] = {false};
    dfs(0, visited);
    bool allOk = true;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            cout << "  WARNING: " << names[i] << " is unreachable from " << names[0] << "!" << endl;
            allOk = false;
        }
    }
    if (allOk) cout << "  All buildings are still reachable from " << names[0] << "." << endl;
}

void addWalkway() {
    listBuildings();
    int a = readBuilding("First building: ");
    if (a == -1) return;
    int b = readBuilding("Second building: ");
    if (b == -1) return;
    if (a == b) { cout << "  A walkway needs two different buildings." << endl; return; }
    if (adj[a][b] == 1) { cout << "  That walkway already exists." << endl; return; }
    adj[a][b] = 1;
    adj[b][a] = 1;
    buildList();
    cout << "  Walkway added: " << names[a] << " <-> " << names[b] << endl;
}

void closeWalkway() {
    listBuildings();
    int a = readBuilding("First building: ");
    if (a == -1) return;
    int b = readBuilding("Second building: ");
    if (b == -1) return;
    if (adj[a][b] == 0) { cout << "  There is no walkway between them." << endl; return; }
    adj[a][b] = 0;
    adj[b][a] = 0;
    buildList();
    cout << "  Walkway closed: " << names[a] << " <-> " << names[b] << endl;
    checkReachability();
}

void showMap() {
    cout << "\nAdjacency matrix:" << endl << "     ";
    for (int j = 0; j < N; j++) cout << j << " ";
    cout << endl;
    for (int i = 0; i < N; i++) {
        cout << "  " << i << ": ";
        for (int j = 0; j < N; j++) cout << adj[i][j] << " ";
        cout << endl;
    }
    cout << "\nAdjacency list:" << endl;
    for (int u = 0; u < N; u++) {
        cout << "  " << names[u] << ": ";
        for (ListNode* curr = head[u]; curr != NULL; curr = curr->next)
            cout << names[curr->v] << " -> ";
        cout << "NULL" << endl;
    }
}

void findRoute() {
    listBuildings();
    int a = readBuilding("From: ");
    if (a == -1) return;
    int b = readBuilding("To: ");
    if (b == -1) return;

    int dist[MAX], parent[MAX];
    bfs(a, dist, parent);
    if (dist[b] == -1) {
        cout << "  No route from " << names[a] << " to " << names[b] << "." << endl;
        return;
    }
    cout << "  Route: ";
    printRoute(parent, b);
    cout << "  (" << dist[b] << " walkways)" << endl;
}

void showLevels() {
    int dist[MAX], parent[MAX];
    bfs(0, dist, parent);
    for (int level = 1; level <= 3; level++) {
        cout << "  " << level << " walkway(s) from " << names[0] << ": ";
        bool any = false;
        for (int i = 0; i < N; i++) {
            if (dist[i] == level) {
                if (any) cout << ", ";
                cout << names[i];
                any = true;
            }
        }
        if (!any) cout << "(none)";
        cout << endl;
    }
}

int main() {
    N = readInt("Number of buildings (2 to 20): ");
    if (N < 2 || N > MAX) { cout << "Invalid number of buildings." << endl; return 0; }

    cout << "Enter building names (building 0 is the main gate):" << endl;
    for (int i = 0; i < N; i++) {
        cout << "  Building " << i << ": ";
        getline(cin, names[i]);
    }

    for (int i = 0; i < N; i++) {
        head[i] = NULL;
        for (int j = 0; j < N; j++) adj[i][j] = 0;
    }

    int M = readInt("Number of walkways: ");
    cout << "Enter each walkway as two building numbers (e.g. 0 1):" << endl;
    for (int k = 0; k < M; k++) {
        int a, b;
        cin >> a >> b;
        if (a >= 0 && a < N && b >= 0 && b < N && a != b) {
            adj[a][b] = 1;
            adj[b][a] = 1;
        } else {
            cout << "  Skipped invalid walkway " << a << " " << b << endl;
        }
    }
    cin.ignore(1000, '\n');
    buildList();

    while (true) {
        cout << "\n----- CAMPUS MENU -----" << endl
             << " 1. Add a walkway" << endl
             << " 2. Close a walkway" << endl
             << " 3. Show the map" << endl
             << " 4. Find a route" << endl
             << " 5. Buildings 1, 2, 3 walkways from the gate" << endl
             << " 0. Exit" << endl;
        int choice = readInt("Choice: ");

        if (choice == 1) addWalkway();
        else if (choice == 2) closeWalkway();
        else if (choice == 3) showMap();
        else if (choice == 4) findRoute();
        else if (choice == 5) showLevels();
        else if (choice == 0) break;
        else cout << "  Invalid choice." << endl;

        if (!cin) break;
    }

    clearList();
    cout << "Goodbye!" << endl;
    return 0;
}
