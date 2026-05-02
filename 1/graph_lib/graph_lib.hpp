#ifndef GRAPH_LIB_HPP
#define GRAPH_LIB_HPP

#include <vector>
#include <string>

typedef struct Edge{
	int from; 
	int to;
	struct Edge *next;
}Edge;

typedef struct Vertex{
	int id;
	int edge_counter;
	Edge *edges;
}Vertex;

typedef struct Graph{
	int vertex_counter;
	std::vector <Vertex *> vertices;
}Graph;

void graph_free(Graph &graph);
int graph_add_vertex(Graph &graph, int id);
int graph_remove_vertex(Graph &graph, int index);
int graph_add_edge(Graph &graph, int from, int to);
int graph_remove_edge(Graph &graph, int from, int to);
int graph_find_vertex_by_id(Graph &graph, int id);
void graph_print_adjacency_list(Graph &graph);
char *graph_export_to_dot(Graph &graph, int *vertex_to_highlight, int vertex_count);
std::string graph_export_to_dot(Graph &graph);
std::string graph_export_to_dot(Graph &graph, std::vector<int> vertex_to_highlight);

#endif
