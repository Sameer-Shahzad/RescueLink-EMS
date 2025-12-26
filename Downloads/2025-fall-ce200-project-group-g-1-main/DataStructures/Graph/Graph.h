#ifndef GRAPH_H
#define GRAPH_H


#include <iostream>
#include <string>
#include "../DynamicArray/DynamicArray.h"

using namespace std;


struct PQItem {
    int vertex;     
    int dist;       
};


inline bool comparePQItem(const PQItem& a, const PQItem& b) {
    return a.dist < b.dist;
}


struct Edge {
    int destination;    
    int weight;         
    Edge* next;         
};


class Graph {
private:
    Edge** adjList;                    
    int vertices;                      
    DynamicArray<string>* nodeNames;   
    
   
    int* dijkstraWithParent(int source, int* parent);
    
public:
    Graph(int v);
    ~Graph();
    
    
    void setNodeName(int nodeID, string name);   
    string getNodeName(int nodeID);               
    
    
    void addEdge(int src, int dest, int weight);   
    int getShortestDistance(int source, int destination);      
    void displayShortestPath(int source, int destination, string buildingAddress = "");     
    bool addZone(string zoneName);                              
    bool addRoad(int src, int dest, int weight);                
    bool edgeExists(int src, int dest);                        
    void removeEdge(int src, int dest);                        
    bool removeVertex(int nodeID);                              
    
    
    void saveToJSON(string filename);
    bool loadFromJSON(string filename);
    
    
    void display();
    
    int getVertexCount();
};

#endif
