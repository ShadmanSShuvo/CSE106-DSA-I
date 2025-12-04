// #pragma once
#ifndef ADJACENCY_LIST_GRAPH_H
#define ADJACENCY_LIST_GRAPH_H

#include "GraphADT.h"
#include "LinkedList.h"
#include "queue.h"

class AdjacencyListGraph : public GraphADT {
  private:
    // TODO: Take necessary private members
    LinkedList *list;
    int size;
    void resize() {
        int newSize = 2 * size;
        LinkedList *newList = new LinkedList[newSize];
        for(int i = 0; i < size; i++) {
            newList[i] = list[i];
        }
        delete[] list;
        list = newList;
        size = newSize;
    }

  public:
    int getSize() { return size; }
    AdjacencyListGraph(int size = 25) {
        this->size = size;
        this->list = new LinkedList[size];
    }
    ~AdjacencyListGraph() { delete[] list; }
    void AddNode(int v) override {
        // TODO: Add a new node v and resize the matrix if your current matrix
        // is almost going to be full.
        while(v >= size) {
            resize();
        }
        if(list[v].get_size() == 0) list[v] = LinkedList();
    }

    void AddEdge(int u, int v) override {
        // TODO: Add a new edge between the nodes u and v
        while(u >= size || v >= size) {
            resize();
        }
        if(!list[u].is_present(v)) { list[u].append(v); }
        if(!list[v].is_present(u)) { list[v].append(u); }
    }

    bool CheckEdge(int u, int v) const override {
        // TODO: Check whether there is an edge between two nodes u and v
        if(list[u].is_present(v) && list[v].is_present(u)) {
            return true;
        } else
            return false;
    }

    void RemoveNode(int v) override {
        // TODO: Remove a node.

        if(v < 0 || v >= size) { return; }

        list[v].clear();

        for(int i = 0; i < size; i++) {
            if(i == v) continue;
            if(list[i].is_present(v)) list[i].delete_item(v);
        }
    }

    void RemoveEdge(int u, int v) override {
        // TODO: remove an edge
        if(list[u].is_present(v)) { list[u].delete_item(v); }
        if(list[v].is_present(u)) { list[v].delete_item(u); }
    }

    bool CheckPath(int u, int v) const override {
        // TODO: Return true if there is a path between nodes u and v. Otherwise
        // return false
        if(u < 0 || u >= size || v < 0 || v >= size) return false;

        if(u == v) { return true; }

        int *visited = new int[size];
        for(int i = 0; i < size; ++i)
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

            for(int i = 0; i < size; i++) {
                if(list[current].is_present(i) && !visited[i]) {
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
        if(u < 0 || u >= size || v < 0 || v >= size) {
            std::cout << "Error: Invalid node indices." << std::endl;
            return;
        }

        if(u == v) {
            std::cout << "Shortest path: " << u << std::endl;
            return;
        }

        int *visited = new int[size];
        for(int i = 0; i < size; ++i)
            visited[i] = 0;

        int *parent = new int[size];
        for(int i = 0; i < size; ++i)
            parent[i] = -1;

        Queue *q = new ListQueue();

        visited[u] = 1;
        q->enqueue(u);

        bool pathFound = false;

        while(!q->empty()) {
            int current = q->front();
            q->dequeue();

            if(current == v) {
                pathFound = true;
                break;
            }

            for(int i = 0; i < size; i++) {
                if(list[current].is_present(i) && !visited[i]) {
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
        // Correctified: Comprehensive input validation for node indices.
        if(u < 0 || u >= size || v < 0 || v >= size) return -1;

        if(u == v) return 0;

        bool *visited = new bool[size];
        int *distance = new int[size];

        for(int i = 0; i < size; ++i) {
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

            for(int i = 0; i < size; i++) {
                if(list[current].is_present(i) && !visited[i]) {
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
        // TODO: Return the list of neighbors.
        LinkedList *neighbors = new LinkedList();
        for(int i = 0; i < size; i++) {
            if(list[u].is_present(i)) { neighbors->append(i); }
        }
        return neighbors;
    }
};

#endif // ADJACENCY_LIST_GRAPH_H
