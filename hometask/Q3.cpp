#include <iostream>
using namespace std;

const int MAX = 20;

int N;
string names[MAX];
int hours[MAX];
int dep[MAX][MAX];
int indegree[MAX];
int order[MAX];

int ES[MAX];
int EF[MAX];
int decidedBy[MAX];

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

int digits(int x) {
    int d = 1;
    while (x >= 10) { x /= 10; d++; }
    return d;
}

void printText(string s, int width) {
    cout << s;
    for (int i = (int)s.length(); i < width; i++) cout << ' ';
}

void printNum(int x, int width) {
    cout << x;
    for (int i = digits(x); i < width; i++) cout << ' ';
}

int kahn() {
    for (int v = 0; v < N; v++) {
        indegree[v] = 0;
        for (int u = 0; u < N; u++)
            if (dep[u][v] == 1) indegree[v]++;
    }

    Queue q;
    for (int v = 0; v < N; v++)
        if (indegree[v] == 0) q.enqueue(v);

    int count = 0;
    while (!q.isEmpty()) {
        int u = q.dequeue();
        order[count++] = u;
        for (int v = 0; v < N; v++) {
            if (dep[u][v] == 1) {
                indegree[v]--;
                if (indegree[v] == 0) q.enqueue(v);
            }
        }
    }
    return count;
}

void computeTimes() {
    for (int i = 0; i < N; i++) {
        ES[i] = 0;
        decidedBy[i] = -1;
    }
    for (int k = 0; k < N; k++) {
        int u = order[k];
        EF[u] = ES[u] + hours[u];
        for (int v = 0; v < N; v++) {
            if (dep[u][v] == 1 && EF[u] > ES[v]) {
                ES[v] = EF[u];
                decidedBy[v] = u;
            }
        }
    }
}

void printCriticalPath(int v) {
    if (decidedBy[v] == -1) {
        cout << names[v];
        return;
    }
    printCriticalPath(decidedBy[v]);
    cout << " -> " << names[v];
}

int main() {
    cout << "Number of steps (1 to " << MAX << "): ";
    cin >> N;
    if (N < 1 || N > MAX) { cout << "Invalid number of steps." << endl; return 0; }
    cin.ignore(1000, '\n');

    for (int i = 0; i < N; i++) {
        cout << "Step " << i << " name: ";
        getline(cin, names[i]);
        cout << "Hours for " << names[i] << ": ";
        cin >> hours[i];
        cin.ignore(1000, '\n');
        if (hours[i] < 0) hours[i] = 0;
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) dep[i][j] = 0;

    int M;
    cout << "Number of dependencies: ";
    cin >> M;
    cout << "Enter each as 'a b' (step a must finish before step b):" << endl;
    for (int k = 0; k < M; k++) {
        int a, b;
        cin >> a >> b;
        if (a < 0 || a >= N || b < 0 || b >= N || a == b) {
            cout << "  Skipped invalid dependency " << a << " " << b << endl;
            continue;
        }
        dep[a][b] = 1;
    }

    int placed = kahn();
    if (placed < N) {
        cout << "\nInvalid production plan (the dependencies contain a cycle)." << endl;
        return 0;
    }

    cout << "\nValid order: ";
    for (int k = 0; k < N; k++) {
        cout << names[order[k]];
        if (k < N - 1) cout << " -> ";
    }
    cout << endl;

    computeTimes();
    cout << "\n";
    printText("Step", 16); printText("Hours", 8); printText("Start", 8); printText("Finish", 8);
    cout << endl;
    cout << "----------------------------------------" << endl;
    for (int k = 0; k < N; k++) {
        int u = order[k];
        printText(names[u], 16);
        printNum(hours[u], 8);
        printNum(ES[u], 8);
        printNum(EF[u], 8);
        cout << endl;
    }

    int last = 0;
    for (int i = 1; i < N; i++)
        if (EF[i] > EF[last]) last = i;
    cout << "\nMinimum hours to build one car: " << EF[last] << endl;

    cout << "Critical path: ";
    printCriticalPath(last);
    cout << endl;

    return 0;
}
