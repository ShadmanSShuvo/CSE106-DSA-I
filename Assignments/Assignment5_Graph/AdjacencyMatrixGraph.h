// #pragma once
#ifndef ADJACENCY_MATRIX_GRAPH_H
#define ADJACENCY_MATRIX_GRAPH_H

#include "GraphADT.h"
#include "LinkedList.h"
#include "queue.h"

class AdjacencyMatrixGraph : public GraphADT {
  private:
    // TODO: Consider necessary private members as per your discretion
    int **matrix;
    bool is_available[101] = {false};
    int capacity;
    int numEdges;

    void deleteMatrix(int **mat, int rows) {
        for(int i = 0; i < rows; i++) {
            delete[] mat[i];
        }
        delete[] mat;
    }

  public:
    int getEdge() { return numEdges; }

    AdjacencyMatrixGraph(int capa = 50) {
        this->capacity = capa;

        matrix = new int *[capacity];
        for(int i = 0; i < capacity; i++) {
            matrix[i] = new int[capacity];
        }
        for(int i = 0; i < capacity; i++) {
            for(int j = 0; j < capacity; j++) {
                matrix[i][j] = 0;
            }
        }
        numEdges = 0;
    }
    ~AdjacencyMatrixGraph() override { deleteMatrix(matrix, capacity); }

    
    void resizeMatrix(int n) {
        int **temp = new int *[n];
        for(int i = 0; i < n; i++) {
            temp[i] = new int[n];
            for(int j = 0; j < n; j++) {
                temp[i][j] = 0;
            }
        }

        
        for(int i = 0; i < std::min(n, this->capacity); i++) {
            for(int j = 0; j < std::min(n, this->capacity); j++) {
                temp[i][j] = matrix[i][j];
            }
        }

        deleteMatrix(matrix, this->capacity);
        this->capacity = n;
        matrix = temp;
    }

    void AddNode(int v) override {
        // TODO: Add a new node v and resize the matrix if your current matrix
        // is almost going to be full.

        if(v >= capacity) resizeMatrix(v + 1);

        if(!is_available[v]) {
            is_available[v] = true;
        }
    }

    void AddEdge(int u, int v) override {
        // TODO: Add a new edge between the nodes u and v
        if(u >= capacity || v >= capacity)
        {
            int n = (u > v) ? (u + 1) : (v + 1);
            resizeMatrix(n);
        }

        if(!is_available[u]) {
            is_available[u] = true;
        }
        if(!is_available[v]) {
            is_available[v] = true;
        }
        matrix[u][v] = 1;
        matrix[v][u] = 1;
        numEdges++;
    }

    bool CheckEdge(int u, int v) const override {
        // TODO: Check whether there is an edge between two nodes u and v
        if(matrix[u][v] == 1) return true;
        return false;
    }

    void RemoveNode(int v) override {
        // TODO: Remove a node.
        is_available[v] = false;
        for(int i = 0; i < capacity; i++) {
            if(matrix[v][i] && matrix[i][v]) {
                matrix[i][v] = 0;
                matrix[v][i] = 0;
                numEdges--;
            }
        }
    }

    void RemoveEdge(int u, int v) override {
        // TODO: remove an edge
        if(matrix[u][v] == 1 && matrix[v][u] == 1) {
            matrix[u][v] = 0;
            matrix[v][u] = 0;
            numEdges--;
        }
    }

    bool CheckPath(int u, int v) const override {
        // TODO: Return true if there is a path between nodes u and v. Otherwise
        // return false
        if(u < 0 || u >= capacity || v < 0 || v >= capacity) {
            std::cout << "Error: Invalid node indices." << std::endl;
            return false;
        }

        if(u == v) return true;

        int *visited = new int[capacity]; 
        for(int i = 0; i < capacity; ++i)
            visited[i] = 0;

        Queue *q = new ListQueue(); 

        visited[u] = 1;
        q->enqueue(u);

        while(!q->empty()) {
            int current = q->front();
            q->dequeue();

            if(current == v) {
                delete q;
                delete[] visited;
                return true;
            }

            for(int i = 0; i < capacity; i++) {
                if(matrix[current][i] == 1 && !visited[i]) {
                    visited[i] = 1;
                    q->enqueue(i);
                }
            }
        }

        delete q;
        delete[] visited;
        return false;
    }

    void printPathRecursive(int *parent, int current_node,
                            int start_node) const {
        if(current_node == start_node) {
            std::cout << start_node;
            return;
        }
        if(parent[current_node] != -1) {
            printPathRecursive(parent, parent[current_node], start_node);
            std::cout << " " << current_node;
        }
    }

    void FindShortestPath(int u, int v) const override {
        // TODO: Find the shortest path between the nodes u and v and print it.
        // Input validation: Check if nodes are within valid bounds
        if(u < 0 || u >= capacity || v < 0 || v >= capacity) {
            std::cout << "Error: Invalid node indices." << std::endl;
            return;
        }

        if(u == v) {
            std::cout << "Shortest path: " << u << std::endl;
            return;
        }

        int *visited = new int[capacity];
        for(int i = 0; i < capacity; ++i)
            visited[i] = 0;

        int *parent = new int[capacity];
        for(int i = 0; i < capacity; ++i)
            parent[i] = -1;

        Queue *q = new ListQueue();

        visited[u] = 1;
        q->enqueue(u);

        bool pathFound = false;

        while(!q->empty()) {
            int current = q->front();
            q->dequeue();

            if(current == v) pathFound = true;

            for(int i = 0; i < capacity; i++) {
                if(matrix[current][i] == 1 && !visited[i]) {
                    visited[i] = 1;
                    parent[i] = current;
                    q->enqueue(i);
                }
            }
        }

        if(pathFound) {
            std::cout << "Shortest path: ";
            printPathRecursive(parent, v, u);
            std::cout << std::endl;
        } else {
            std::cout << "No path found between " << u << " and " << v
                      << std::endl;
        }

        delete q;
        delete[] visited;
        delete[] parent;
    }

    int FindShortestPathLength(int u, int v) const override {
        // TODO: Return the shortest path length between nodes u and v if any
        // such path exists. Otherwise return -1.

        if(u < 0 || u >= capacity || v < 0 || v >= capacity) return -1;

        if(u == v) { return 0; }

        bool *visited = new bool[capacity];
        int *distance = new int[capacity];

        for(int i = 0; i < capacity; ++i) {
            visited[i] = false;
            distance[i] = -1;
        }

        Queue *q = new ListQueue();

        visited[u] = true;
        distance[u] = 0;
        q->enqueue(u);

        while(!q->empty()) {
            int current = q->front();
            q->dequeue();

            if(current == v) {
                int path_length = distance[v];
                delete[] visited;
                delete[] distance;
                delete q;
                return path_length;
            }

            for(int i = 0; i < capacity; i++) {
                if(matrix[current][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    distance[i] = distance[current] + 1;
                    q->enqueue(i);
                }
            }
        }

        delete q;
        delete[] visited;
        delete[] distance;
        return -1;
    }
    LinkedList *GetNeighbors(int u) const override {
        // TODO return a list of neighbors of node u
        LinkedList *neighbours = new LinkedList();
        for(int i = 0; i < capacity; i++) {
            if(matrix[u][i] == 1) { neighbours->append(i); }
        }
        return neighbours;
    }
};

#endif // ADJACENCY_MATRIX_GRAPH_H
