#include <bits/stdc++.h>
using namespace std;

map<int, string> nodes;
hash<string> h;
vector<string> servernames;
vector<int> requestIDs;
map<string, vector<int>> servertorequest;
int hashRequestid(int id);


const int hashringsize = 10000;
const int numberofvnodes = 1000;

void rebuildRingAndReassign() {
    vector<int> serverPositions;
    for (auto &p : nodes)
        serverPositions.push_back(p.first);
    sort(serverPositions.begin(), serverPositions.end());

    servertorequest.clear();

    for (int i = 0; i < requestIDs.size(); i++) {
        int reqHash = hashRequestid(requestIDs[i]);
        auto it = lower_bound(serverPositions.begin(), serverPositions.end(), reqHash);
        int serverPos;
        if (it == serverPositions.end()) serverPos = serverPositions[0];
        else serverPos = *it;
        string assignedServer = nodes[serverPos];
        servertorequest[assignedServer].push_back(requestIDs[i]);
    }

    ofstream outFile("results_after_change.txt");
    for (auto &i : servertorequest) {
        outFile << i.first + " ";
        for (int j = 0; j < i.second.size(); j++)
            outFile << to_string(i.second[j]) + " ";
        outFile << "\n";
    }
    outFile.close();
    cout << "\nResults updated and sent to results_after_change.txt\n";
}

void addServer(string newservname) {
    cout << "\nAdding new server: " << newservname << endl;
    servernames.push_back(newservname);

    for (int v = 0; v < numberofvnodes; v++) {
        string vnodeName = newservname + "#" + to_string(v);
        size_t serverhash = h(vnodeName);
        int serverloc = serverhash % hashringsize;
        nodes[serverloc] = newservname;
    }

    rebuildRingAndReassign();
}

void deleteServer(string delservname) {
    cout << "\nRemoving server: " << delservname << endl;

    vector<int> toDelete;
    for (auto &p : nodes) {
        if (p.second == delservname)
            toDelete.push_back(p.first);
    }
    for (int pos : toDelete)
        nodes.erase(pos);

    servernames.erase(remove(servernames.begin(), servernames.end(), delservname), servernames.end());

    rebuildRingAndReassign();
}


int hashRequestid(int id){
    hash<int> h;
    int hashedRequest = h(id)%hashringsize; 
    return hashedRequest;
}

int main() {
    hash<string> h;
    int numServers;
    cout << "Enter number of servers: ";
    cin >> numServers;

    servernames.resize(numServers);
    for (int i = 0; i < numServers; i++) {
        cout << "Enter name of server " << i+1 << ": ";
        cin >> servernames[i];
    }

    int numVnodes = numberofvnodes;

    const int NUM_RANDOM_REQUESTS = 1000;
    int numRequests = NUM_RANDOM_REQUESTS;
    requestIDs.resize(numRequests);

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    default_random_engine generator(seed);
    uniform_int_distribution<int> distribution(1, 100000000); 

    cout << "Generating " << numRequests << " random request IDs...";

    for (int i = 0; i < numRequests; i++) {
        requestIDs[i] = distribution(generator);
    }

    for (int i = 0; i < servernames.size(); i++){
        string s = servernames[i];
        for (int v = 0; v < numVnodes; v++) {
            string vnodeName = s + "#" + to_string(v);      
            size_t serverhash = h(vnodeName);               
            int serverloc = serverhash % hashringsize;
            nodes[serverloc] = s;                           
        }
    }

    vector<int> serverPositions;
    for (auto &p : nodes)
        serverPositions.push_back(p.first);
    sort(serverPositions.begin(), serverPositions.end());

    for (int i = 0; i<requestIDs.size(); i++){
        int reqHash = hashRequestid(requestIDs[i]);

        auto it = lower_bound(serverPositions.begin(), serverPositions.end(), reqHash);
        int serverPos;

        if (it == serverPositions.end()){
            serverPos = serverPositions[0];
        } 
        else{
            serverPos = *it;
        }
        string assignedServer = nodes[serverPos];
        servertorequest[assignedServer].push_back(requestIDs[i]);
        
        cout << "Request " << requestIDs[i] << " (hash " << reqHash << ") -> " << assignedServer << " (pos " << serverPos << ")\n";
    }

    ofstream outFile("results.txt");

    for (auto i : servertorequest){
        outFile << i.first + " ";
        for (int j = 0; j<i.second.size(); j++){
            outFile << to_string(i.second[j]) + " ";
        }
        outFile << "\n";
    }
    outFile.close();
    cout << "Results dumped to results.txt.";

    char choice;
    cout<<"\n Do you want to? \n 1. Add Server \n 2. Remove/Crash server";
    cin>>choice;

    if (choice == '1'){
        string newservname;
        cout << "Enter name of the new server.";
        cin>>newservname;
        addServer(newservname);
    }
    else if (choice == '2'){
        string delservname;
        cout << "Enter the server to be deleted.";
        cin>>delservname;
        deleteServer(delservname);
    }

}
