#include <bits/stdc++.h>
using namespace std;

// ---------- MurmurHash3 32-bit (written by chatgpt) ----------
uint32_t murmurhash3(const string &key, uint32_t seed = 0x9747b28c) {
    const uint8_t *data = (const uint8_t *)key.data();
    int len = key.length();
    const int nblocks = len / 4;

    uint32_t h1 = seed;
    const uint32_t c1 = 0xcc9e2d51;
    const uint32_t c2 = 0x1b873593;

    const uint32_t *blocks = (const uint32_t *)(data + nblocks * 4);
    for (int i = -nblocks; i; i++) {
        uint32_t k1 = blocks[i];
        k1 *= c1;
        k1 = (k1 << 15) | (k1 >> 17);
        k1 *= c2;

        h1 ^= k1;
        h1 = (h1 << 13) | (h1 >> 19);
        h1 = h1 * 5 + 0xe6546b64;
    }

    // Tail
    const uint8_t *tail = (const uint8_t *)(data + nblocks * 4);
    uint32_t k1 = 0;

    switch (len & 3) {
        case 3: k1 ^= tail[2] << 16;
        case 2: k1 ^= tail[1] << 8;
        case 1: k1 ^= tail[0];
                k1 *= c1; k1 = (k1 << 15) | (k1 >> 17); k1 *= c2; h1 ^= k1;
    };

    // Finalization
    h1 ^= len;
    h1 ^= h1 >> 16;
    h1 *= 0x85ebca6b;
    h1 ^= h1 >> 13;
    h1 *= 0xc2b2ae35;
    h1 ^= h1 >> 16;

    return h1;
}

const int HASH_RING_SIZE = 1000000;
int numberOfVnodes = 2000;

vector<string> serverNames;
vector<int> requestIDs;
vector<pair<int, string>> ring;  
map<string, vector<int>> serverToRequest;

int hashRequestID(int id) {
    string s = to_string(id);
    return murmurhash3(s) % HASH_RING_SIZE;
}

void rebuildRing() {
    ring.clear();
    for (auto &server : serverNames) {
        for (int v = 0; v < numberOfVnodes; v++) {
            string vnodeName = server + "#" + to_string(v);
            int pos = murmurhash3(vnodeName) % HASH_RING_SIZE;
            ring.push_back({pos, server});
        }
    }
    sort(ring.begin(), ring.end());
}

void assignRequests() {
    serverToRequest.clear();

    for (int id : requestIDs) {
        int reqHash = hashRequestID(id);
        auto it = lower_bound(ring.begin(), ring.end(), make_pair(reqHash, string("")));
        if (it == ring.end()) it = ring.begin();  // wrap around
        string assignedServer = it->second;
        serverToRequest[assignedServer].push_back(id);
    }
}

void dumpResults(const string &filename) {
    ofstream out(filename);
    for (auto &p : serverToRequest) {
        out << p.first << " ";
        for (int id : p.second) out << id << " ";
        out << "\n";
    }
    out.close();
    cout << "Results written to " << filename << "\n";
}

void addServer(const string &newServer) {
    cout << "\nAdding new server: " << newServer << "\n";
    serverNames.push_back(newServer);
    rebuildRing();
    assignRequests();
    dumpResults("results_after_change.txt");
}

void deleteServer(const string &delServer) {
    cout << "\nRemoving server: " << delServer << "\n";
    serverNames.erase(remove(serverNames.begin(), serverNames.end(), delServer), serverNames.end());
    rebuildRing();
    assignRequests();
    dumpResults("results_after_change.txt");
}

int main() {
    int numServers;
    cout << "Enter number of servers: ";
    cin >> numServers;

    serverNames.resize(numServers);
    for (int i = 0; i < numServers; i++) {
        cout << "Enter name of server " << i + 1 << ": ";
        cin >> serverNames[i];
    }

    // generating random request IDs
    const int NUM_REQUESTS = 1000;
    requestIDs.resize(NUM_REQUESTS);

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    default_random_engine generator(seed);
    uniform_int_distribution<int> distribution(1, 100000000);

    for (int i = 0; i < NUM_REQUESTS; i++) {
        requestIDs[i] = distribution(generator);
    }

    rebuildRing();
    assignRequests();
    dumpResults("murmur_results.txt");

    cout << "\nRequest distribution summary:\n";
    for (auto &p : serverToRequest)
        cout << p.first << ": " << p.second.size() << " requests\n";

    char choice;
    cout << "\nDo you want to?\n1. Add Server\n2. Remove/Crash server\nEnter choice: ";
    cin >> choice;

    if (choice == '1') {
        string newServer;
        cout << "Enter name of new server: ";
        cin >> newServer;
        addServer(newServer);
    } else if (choice == '2') {
        string delServer;
        cout << "Enter server name to delete: ";
        cin >> delServer;
        deleteServer(delServer);
    }

    return 0;
}
