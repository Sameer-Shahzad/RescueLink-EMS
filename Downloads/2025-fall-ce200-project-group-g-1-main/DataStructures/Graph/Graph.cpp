#include "Graph.h"
#include "../MinHeap/MinHeap.h"
#include "../../nlohmann/json.hpp"
#include <fstream>

using json = nlohmann::json;
using namespace std;


Graph::Graph(int v) {
    vertices = v;
    adjList = new Edge*[vertices];
    nodeNames = new DynamicArray<string>(vertices);
    
    
    for (int i = 0; i < vertices; i++) {
        adjList[i] = nullptr;
        nodeNames->add("");
    }
}


Graph::~Graph() {
    
    for (int i = 0; i < vertices; i++) {
        Edge* current = adjList[i];
    
        while (current) {
            Edge* temp = current;
            current = current->next;
            delete temp;    
        }
    }
    delete[] adjList;      
    delete nodeNames;      
}


void Graph::setNodeName(int nodeID, string name) {
    if (nodeID >= 0 && nodeID < vertices) {
        nodeNames->set(nodeID, name);
    }
}


string Graph::getNodeName(int nodeID) {
    if (nodeID >= 0 && nodeID < vertices) {
        return nodeNames->get(nodeID);
    }
    return "Unknown";
}


void Graph::addEdge(int src, int dest, int weight) {
    if (src >= 0 && src < vertices && dest >= 0 && dest < vertices) {
        
        if (edgeExists(src, dest)) {
            
            return;
        }
        Edge* newEdge = new Edge();
        newEdge->destination = dest;
        newEdge->weight = weight;
        newEdge->next = adjList[src];
        adjList[src] = newEdge;
    }
}

int* Graph::dijkstraWithParent(int source, int* parent) {
   
    int* distance = new int[vertices];
    bool* visited = new bool[vertices];
   
    for (int i = 0; i < vertices; i++) {
        distance[i] = 999999;  
        visited[i] = false;   
        parent[i] = -1;      
    }

    distance[source] = 0;   
    MinHeap<PQItem> pq(vertices * 4, comparePQItem);
    
    PQItem sourceItem = {source, 0};
    pq.insert(sourceItem);     

    while (!pq.isEmpty()) {
        PQItem item = pq.extractMin();        
        int u = item.vertex;

        if (visited[u]) continue;  
        visited[u] = true;        
 
        Edge* current = adjList[u];
        while (current) {
            int v = current->destination;    
            int w = current->weight;          
            if (!visited[v] && distance[u] + w < distance[v]) {
                distance[v] = distance[u] + w;      
                parent[v] = u;  
                PQItem newItem = {v, distance[v]};
                pq.insert(newItem);             
            } 
            current = current->next;       
        }
    }

    delete[] visited;                   
    return distance;                   
}


int Graph::getShortestDistance(int source, int destination) {
    
    if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) {
        return 999999;                  
    }
     
    int* parent = new int[vertices];
    int* distance = dijkstraWithParent(source, parent);
    
    int result = distance[destination];    
    
    delete[] distance;
    delete[] parent;
    
    return result;
}

void Graph::displayShortestPath(int source, int destination, string buildingAddress) {
    
    if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) {
        cout << "error Invalid zones!" << endl;
        return;
    }
    
    
    int* parent = new int[vertices];
    int* distance = dijkstraWithParent(source, parent);
    
    
    if (distance[destination] == 999999) {
        cout << "error No route available!" << endl;
        delete[] distance;
        delete[] parent;
        return;
    }
    
    
    DynamicArray<int>* path = new DynamicArray<int>();
    int current = destination;
    
    
    while (current != -1) {
        path->add(current);
        current = parent[current];
    }
    
    int actualDistance = distance[destination];
    int displayDistance = actualDistance;
    
    
    cout << endl << "========================================" << endl;
    cout << "      NAVIGATION ROUTE" << endl;
    cout << "========================================" << endl;
    cout << "From: Zone " << source;
    
    
    if (source < vertices && adjList[source]) {
        cout << " (" << getNodeName(source) << ")";
    }
    cout << endl;
    
    
    cout << "To: Zone " << destination;
    if (destination < vertices && adjList[destination]) {
        cout << " (" << getNodeName(destination) << ")";
    }
    cout << endl;
    
    
    if (!buildingAddress.empty()) {
        cout << "Address: " << buildingAddress << endl;
    }
    
    cout << "Total Distance: " << displayDistance << " km" << endl;
    cout << "========================================" << endl;
    cout << "Route:" << endl;
    
    
    
    for (int i = path->getSize() - 1; i >= 0; i--) {
        int zone = path->get(i);
        cout << "  ";
        
        
        if (i == path->getSize() - 1) {
            cout << "START: ";
        } else if (i == 0) {
            cout << "DESTINATION: ";
        } else {
            cout << (path->getSize() - i) << ". ";
        }
        
        cout << "Zone " << zone;
        
        
        if (zone < vertices) {
            cout << " (" << getNodeName(zone) << ")";
        }
        
       
        if (i > 0) { 
            int prevZoneInPath = path->get(i - 1);  
            int segmentDist = distance[prevZoneInPath] - distance[zone];
            
            
            cout << " [" << segmentDist << " km]";
        }
        
        cout << endl;
        
        
        if (i == 0 && !buildingAddress.empty()) {
            cout << "     Address: " << buildingAddress << endl;
        }
    }
    
    cout << "========================================" << endl;
    
    
    delete path;
    delete[] distance;
    delete[] parent;
}



bool Graph::addZone(string zoneName) {
    
    for (int i = 0; i < vertices; i++) {
        string existingZone = nodeNames->get(i);
        if (existingZone == zoneName) {
            return false;  
        }
    }
    
    int newVertices = vertices + 1;
    Edge** newAdjList = new Edge*[newVertices];
    
    for (int i = 0; i < vertices; i++) {
        newAdjList[i] = adjList[i];
    }
    
    newAdjList[vertices] = nullptr;
    nodeNames->add(zoneName);
    
    delete[] adjList;
    adjList = newAdjList;
    vertices = newVertices;
    
    return true;
}


bool Graph::addRoad(int src, int dest, int weight) {
    if (src >= 0 && src < vertices && dest >= 0 && dest < vertices && weight > 0) {
        addEdge(src, dest, weight);
        return true;
    }
    return false;      
}


bool Graph::edgeExists(int src, int dest) {
    if (src < 0 || src >= vertices || dest < 0 || dest >= vertices) {
        return false;
    }
    
    Edge* current = adjList[src];
    while (current) {
        if (current->destination == dest) {
            return true;         
        }
        current = current->next;
    }
    return false;             
}


void Graph::removeEdge(int src, int dest) {
    if (src < 0 || src >= vertices) return;
    
    Edge* current = adjList[src];
    Edge* prev = nullptr;
    
    
    while (current) {
        if (current->destination == dest) {
            if (prev) {
                prev->next = current->next;  
            } else {
                adjList[src] = current->next;  
            }
            delete current;                
            return;
        }
        prev = current;
        current = current->next;    
    }
}


bool Graph::removeVertex(int nodeID) {
    if (nodeID < 0 || nodeID >= vertices) return false;
    
    
    nodeNames->set(nodeID, "[REMOVED]");
    
    
    Edge* current = adjList[nodeID];
    while (current) {
        Edge* temp = current;
        current = current->next;
        delete temp;
    }
    adjList[nodeID] = nullptr;
    
    
    for (int i = 0; i < vertices; i++) {
        if (i != nodeID) {
            removeEdge(i, nodeID);          
        }
    }
    
    return true;
}


void Graph::saveToJSON(string filename) {
    json j;
    j["zones"] = json::array();          
    
    for (int i = 0; i < vertices; i++) {
        string nodeName = nodeNames->get(i);
        if (nodeName == "[REMOVED]") continue;        
         
        json zone;
        zone["nodeID"] = i;
        zone["name"] = nodeName;
        zone["roads"] = json::array();               
        
        Edge* current = adjList[i];
        while (current) {
            string destName = nodeNames->get(current->destination);
            if (destName != "[REMOVED]") {      
                json road;
                road["destID"] = current->destination;
                road["weight"] = current->weight;
                zone["roads"].push_back(road);
            }
            current = current->next;
        }
        
        j["zones"].push_back(zone);             
    }
    
    ofstream file(filename.c_str());
    if (file.is_open()) {
        file << j.dump(2); 
        file.close();
    }
}


bool Graph::loadFromJSON(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) return false;    
    
    json j;
    file >> j;
    file.close();
    
    if (!j.contains("zones")) return false;      
     
    for (auto& zone : j["zones"]) {
        int nodeID = zone["nodeID"];
        string nodeName = zone["name"];
        
        setNodeName(nodeID, nodeName);     
        
        if (zone.contains("roads")) {
            for (auto& road : zone["roads"]) {
                int destID = road["destID"];
                int weight = road["weight"];
                addEdge(nodeID, destID, weight);   
            }
        }
    }
    
    return true;         
}


void Graph::display() {
    for (int i = 0; i < vertices; i++) {
        cout << "Zone " << i << " [" << nodeNames->get(i) << "]: ";
        Edge* current = adjList[i];
        
        if (!current) {
            cout << "No roads";
        }
        
        while (current) {
            cout << "-> " << nodeNames->get(current->destination) 
                 << " (" << current->weight << "km) ";
            current = current->next;
        }
        cout << endl;
    }
}


int Graph::getVertexCount() {
    return vertices;
}
