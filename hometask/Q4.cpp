#include <iostream>
using namespace std;

const int MAX = 20;
const int INF = 1000000000;

int N;
string names[MAX];
int roadTime[MAX][MAX];

void dijkstra(int src, int dist[], int parent[]) {
    bool done[MAX];
    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < N; count++) {
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = true;

        for (int v = 0; v < N; v++) {
            if (roadTime[u][v] != 0 && !done[v] && dist[u] + roadTime[u][v] < dist[v]) {
                dist[v] = dist[u] + roadTime[u][v];
                parent[v] = u;
            }
        }
    }
}

void printPath(int parent[], int v) {
    if (parent[v] == -1) {
        cout << names[v];
        return;
    }
    printPath(parent, parent[v]);
    cout << " -> " << names[v];
}

void printPathTail(int parent[], int v) {
    if (parent[v] == -1) return;
    printPathTail(parent, parent[v]);
    cout << " -> " << names[v];
}

int readArea(string prompt) {
    int a;
    cout << prompt;
    cin >> a;
    if (!cin || a < 0 || a >= N) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return a;
}

void listAreas() {
    for (int i = 0; i < N; i++) cout << "  " << i << ". " << names[i] << endl;
}

int main() {
    cout << "Number of areas (2 to " << MAX << "): ";
    cin >> N;
    if (N < 2 || N > MAX) { cout << "Invalid number of areas." << endl; return 0; }
    cin.ignore(1000, '\n');

    for (int i = 0; i < N; i++) {
        cout << "Area " << i << " name: ";
        getline(cin, names[i]);
    }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) roadTime[i][j] = 0;

    int M;
    cout << "Number of roads: ";
    cin >> M;
    cout << "Enter each road as 'a b minutes':" << endl;
    for (int k = 0; k < M; k++) {
        int a, b, t;
        cin >> a >> b >> t;
        if (a < 0 || a >= N || b < 0 || b >= N || a == b || t <= 0) {
            cout << "  Skipped invalid road " << a << " " << b << " " << t << endl;
            continue;
        }
        roadTime[a][b] = t;
        roadTime[b][a] = t;
    }

    cout << endl;
    listAreas();
    int restaurant = readArea("Restaurant area: ");
    int customer = readArea("Customer area: ");
    if (restaurant == -1 || customer == -1) { cout << "Invalid area." << endl; return 0; }

    int distR[MAX], parentR[MAX];
    dijkstra(restaurant, distR, parentR);

    if (distR[customer] == INF) {
        cout << "\nDelivery not possible to this area" << endl;
        return 0;
    }
    int normalTime = distR[customer];
    cout << "\nFastest route: ";
    printPath(parentR, customer);
    cout << "  (" << normalTime << " min)" << endl;

    int rider[3];
    for (int r = 0; r < 3; r++) {
        cout << "Rider " << r + 1;
        rider[r] = readArea(" area: ");
        if (rider[r] == -1) { cout << "Invalid area." << endl; return 0; }
    }

    int bestRider = -1;
    int bestDist[MAX], bestParent[MAX];
    for (int r = 0; r < 3; r++) {
        int d[MAX], p[MAX];
        dijkstra(rider[r], d, p);
        cout << "  Rider " << r + 1 << " (" << names[rider[r]] << ") to restaurant: ";
        if (d[restaurant] == INF) cout << "cannot reach" << endl;
        else cout << d[restaurant] << " min" << endl;

        if (d[restaurant] != INF && (bestRider == -1 || d[restaurant] < bestDist[restaurant])) {
            bestRider = r;
            for (int i = 0; i < N; i++) { bestDist[i] = d[i]; bestParent[i] = p[i]; }
        }
    }

    if (bestRider == -1) {
        cout << "No rider can reach the restaurant." << endl;
    } else {
        int toRestaurant = bestDist[restaurant];
        cout << "\nRider " << bestRider + 1 << " is fastest. Full trip:" << endl << "  ";
        printPath(bestParent, restaurant);
        printPathTail(parentR, customer);
        cout << endl;
        cout << "  " << toRestaurant << " min to restaurant + " << normalTime
             << " min to customer = " << toRestaurant + normalTime << " min total" << endl;
    }

    cout << "\n--- Rush hour ---" << endl;
    while (true) {
        int a, b, option;
        cout << "\nRoad to change as 'a b' (-1 -1 to stop): ";
        cin >> a >> b;
        if (!cin || a == -1) break;
        if (a < 0 || a >= N || b < 0 || b >= N || roadTime[a][b] == 0) {
            cout << "  There is no road between those areas." << endl;
            continue;
        }
        cout << "1 = double the time, 2 = block the road: ";
        cin >> option;
        if (option == 1) {
            roadTime[a][b] *= 2;
            roadTime[b][a] = roadTime[a][b];
            cout << "  " << names[a] << " - " << names[b] << " now takes " << roadTime[a][b] << " min" << endl;
        } else if (option == 2) {
            roadTime[a][b] = 0;
            roadTime[b][a] = 0;
            cout << "  " << names[a] << " - " << names[b] << " is blocked" << endl;
        } else {
            cout << "  Invalid option." << endl;
            continue;
        }

        dijkstra(restaurant, distR, parentR);
        if (distR[customer] == INF) {
            cout << "  Delivery not possible to this area" << endl;
            continue;
        }
        cout << "  New fastest route: ";
        printPath(parentR, customer);
        cout << "  (" << distR[customer] << " min, "
             << distR[customer] - normalTime << " min added)" << endl;
    }

    cout << "Goodbye!" << endl;
    return 0;
}
