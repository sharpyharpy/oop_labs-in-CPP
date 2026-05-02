#include "graph_lib.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <filesystem>


Edge *create_edge(int from, int to){
    Edge *edge = new Edge;
	edge -> from = from;
	edge -> to = to;
	edge -> next = nullptr;
	return edge;
}

void free_edges(Edge *edge){
	while (edge != nullptr){
		Edge *next = edge -> next;
		delete edge;
		edge = next;
	}
}

void graph_free(Graph &graph){
	
	for (int i = 0; i < graph.vertex_counter; i++){
		free_edges(graph.vertices[i] -> edges);
        delete graph.vertices[i];
	}

	graph.vertices.clear();
	graph.vertex_counter = 0;
}


int graph_add_vertex(Graph &graph, int id){

	for (int i = 0; i < graph.vertex_counter; i++){
		if (graph.vertices.at(i) -> id == id){
			throw std::runtime_error("Attempt to add an existing vertex");
		}
	}

	Vertex* vertex = new Vertex;
	vertex -> id = id;
	vertex -> edge_counter = 0;
	vertex -> edges = nullptr;

	graph.vertices.push_back(vertex);
	graph.vertex_counter += 1;

	return 0;
}

int graph_remove_vertex(Graph &graph, int index){
    if (index < 0 || index >= graph.vertex_counter){
        throw std::runtime_error("Attempt to remove an unexisting vertex");
    }

    for (int i = 0; i < graph.vertex_counter; i++){
        Edge* ptr = graph.vertices[i]->edges;
        Edge* prev = nullptr;

        while (ptr){
            if (ptr->to == index || ptr->from == index){
                if (prev){
                    prev->next = ptr->next;
                } else{
                    graph.vertices[i]->edges = ptr->next;
                }
                Edge* to_free = ptr;
                ptr = ptr->next;
                delete to_free;
                graph.vertices[i]->edge_counter--;
            } else{
                if (ptr->to > index) ptr->to--;
                if (ptr->from > index) ptr->from--;
                prev = ptr;
                ptr = ptr->next;
            }
        }
    }

    free_edges(graph.vertices[index]->edges);
	delete graph.vertices[index];
    graph.vertices.erase(graph.vertices.begin() + index);
    graph.vertex_counter--;
    return 0;
}

int graph_add_edge(Graph &graph, int from, int to){
	if (from < 0 || to < 0){
		throw std::runtime_error("Attempt to add an edge between some missing vertices\n");
	}
	if (from == to){
		throw std::runtime_error("Attempt to add an edge to the same vertice\n");
	}
	Edge* ptr = graph.vertices[from]->edges;
	while (ptr){
		if (ptr->to == to){
			throw std::runtime_error("Attempt to add an existing edge\n");;
		}
		ptr = ptr->next;
	}

	Edge* edge1 = create_edge(from, to);
	edge1->next = graph.vertices[from]->edges;
	graph.vertices[from]->edges = edge1;
	graph.vertices[from]->edge_counter++;

	Edge* edge2 = create_edge(to, from);
	edge2->next = graph.vertices[to]->edges;
	graph.vertices[to]->edges = edge2;
	graph.vertices[to]->edge_counter++;

	return 0;
}

int graph_remove_edge(Graph &graph, int from, int to){
	int deletions_num = 0;

	if (from < 0 || to < 0){
		throw std::runtime_error("Attempt to remove an edge between some missing vertices\n");
	}

	Edge *ptr = graph.vertices[from]->edges;
	Edge *prev_ptr = nullptr;

	while (ptr){
		if (ptr->to == to){
			if (prev_ptr){
				prev_ptr->next = ptr->next;
			} else{
				graph.vertices[from]->edges = ptr->next;
			}
			delete ptr;
			graph.vertices[from]->edge_counter--;
			deletions_num++;
			break;
		}
		prev_ptr = ptr;
		ptr = ptr->next;
	}

	ptr = graph.vertices[to]->edges;
	prev_ptr = nullptr;
	while (ptr){
		if (ptr->to == from){
			if (prev_ptr){
				prev_ptr->next = ptr->next;
			} else{
				graph.vertices[to]->edges = ptr->next;
			}
			delete(ptr);
			graph.vertices[to]->edge_counter--;
			deletions_num++;
		}
		prev_ptr = ptr;
		ptr = ptr->next;
	}
	if (deletions_num != 2)
		throw std::runtime_error("Attempt to remove a missing edge\n");
    return 0;
}

int graph_find_vertex_by_id(Graph &graph, int id){
	for (int i = 0; i < graph.vertex_counter; i++){
		if (graph.vertices[i]->id == id){
			return i;
		}
	}
	return -1;
}

void graph_print_adjacency_list(Graph &graph){
	for (int i = 0; i < graph.vertex_counter; i++){
        std::cout << graph.vertices[i]->id << " : ";
        
        Edge* ptr = graph.vertices[i]->edges;
        while (ptr != nullptr){
            std::cout << graph.vertices[ptr->to]->id << " ";
            ptr = ptr->next;
        }
        std::cout << std::endl;
    }
}

std::string graph_export_to_dot(Graph &graph) {
    std::ofstream file("graph.dot");
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing");
    }
    
    file << "graph maze {\n";
    file << "  node [shape=box];\n";
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        file << "  \"" << graph.vertices[i]->id << "\" [label=\"" << graph.vertices[i]->id << "\"];\n";
    }
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        Edge* ptr = graph.vertices[i]->edges;
        while (ptr) {
            if (ptr->from < ptr->to) {
                file << "  \"" << graph.vertices[ptr->from]->id << "\" -- \"" 
                     << graph.vertices[ptr->to]->id << "\";\n";
            }
            ptr = ptr->next;
        }
    }
    
    file << "}\n";
    file.close();

    std::string png_filename = "graph.png";
    std::string command = "dot -Tpng graph.dot -o " + png_filename;

    if (std::system(command.c_str()) != 0){
        throw std::runtime_error("error while generating PNG-file");
    }

    try{
        std::filesystem::path abs_path = std::filesystem::canonical("graph.dot");
        std::string result_url = "file://" + abs_path.string();
        return result_url;
        
    } catch (const std::filesystem::filesystem_error& ex){
        throw std::runtime_error("Cannot get absolute path");
    }
}

std::string graph_export_to_dot(Graph &graph, std::vector<int> vertex_array) {
    if (vertex_array.size() < 2){
        throw std::runtime_error("Vertex array must contain at least 2 vertices");
    }
    
    for (int vertex_index : vertex_array){
        if (vertex_index < 0 || vertex_index >= graph.vertex_counter) {
            throw std::runtime_error("Invalid vertex index in path");
        }
    }
    
    for (size_t i = 0; i < vertex_array.size() - 1; i++) {
        int from = vertex_array[i];
        int to = vertex_array[i + 1];
        bool edge_found = false;
        
        Edge* ptr = graph.vertices[from]->edges;
        while (ptr){
            if (ptr->to == to){
                edge_found = true;
                break;
            }
            ptr = ptr->next;
        }
        
        if (!edge_found) {
            throw std::runtime_error("No edge between vertices in path");
        }
    }
    
    std::ofstream file("graph.dot");
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing");
    }
    
    file << "graph maze {\n";
    file << "  node [shape=box];\n";
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        std::string color = "black";
        std::string shape = "box";
        
        for (int vertex_index : vertex_array) {
            if (i == vertex_index) {
                color = "red";
                break;
            }
        }
        
        file << "  \"" << graph.vertices[i]->id << "\" [label=\"" << graph.vertices[i]->id 
             << "\", color=" << color << ", shape=" << shape << "];\n";
    }
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        Edge* ptr = graph.vertices[i]->edges;
        while (ptr) {
            if (ptr->from < ptr->to) {
                std::string edge_color = "black";
                int edge_width = 1;
                
                for (size_t j = 0; j < vertex_array.size() - 1; j++) {
                    if ((ptr->from == vertex_array[j] && ptr->to == vertex_array[j + 1]) ||
                        (ptr->from == vertex_array[j + 1] && ptr->to == vertex_array[j])) {
                        edge_color = "red";
                        edge_width = 3;
                        break;
                    }
                }
                
                file << "  \"" << graph.vertices[ptr->from]->id << "\" -- \"" 
                     << graph.vertices[ptr->to]->id << "\" [color=" << edge_color 
                     << ", penwidth=" << edge_width << "];\n";
            }
            ptr = ptr->next;
        }
    }
    
    file << "}\n";
    file.close();

    std::string png_filename = "graph.png";
    std::string command = "dot -Tpng graph.dot -o " + png_filename;

    if (std::system(command.c_str()) != 0){
        throw std::runtime_error("error while generating PNG-file");
    }

    try{
        std::filesystem::path abs_path = std::filesystem::canonical("graph.dot");
        std::string result_url = "file://" + abs_path.string();
        
        return result_url;
        
    } catch (const std::filesystem::filesystem_error& e){
        throw std::runtime_error("Cannot get absolute path");
    }
}

char* graph_export_to_dot(Graph &graph, int* vertex_array, int vertex_num) {
    if (vertex_num < 2) {
        throw std::runtime_error("Vertex array must contain at least 2 vertices");
    }
    
    for (int i = 0; i < vertex_num; i++) {
        if (vertex_array[i] < 0 || vertex_array[i] >= graph.vertex_counter) {
            throw std::runtime_error("Invalid vertex index in path");
        }
    }
    
    for (int i = 0; i < vertex_num - 1; i++) {
        int from = vertex_array[i];
        int to = vertex_array[i + 1];
        bool edge_found = false;
        
        Edge* ptr = graph.vertices[from]->edges;
        while (ptr) {
            if (ptr->to == to) {
                edge_found = true;
                break;
            }
            ptr = ptr->next;
        }
        
        if (!edge_found) {
            throw std::runtime_error("No edge between vertices in path");
        }
    }
    
    std::ofstream file("graph.dot");
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing");
    }
    
    file << "graph maze {\n";
    file << "  node [shape=box];\n";
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        std::string color = "black";
        std::string shape = "box";
        
        for (int j = 0; j < vertex_num; j++) {
            if (i == vertex_array[j]) {
                color = "red";
                break;
            }
        }
        
        file << "  \"" << graph.vertices[i]->id << "\" [label=\"" << graph.vertices[i]->id 
             << "\", color=" << color << ", shape=" << shape << "];\n";
    }
    
    for (int i = 0; i < graph.vertex_counter; i++) {
        Edge* ptr = graph.vertices[i]->edges;
        while (ptr){
            if (ptr->from < ptr->to) {
                std::string edge_color = "black";
                int edge_width = 1;
                
                for (int j = 0; j < vertex_num - 1; j++) {
                    if ((ptr->from == vertex_array[j] && ptr->to == vertex_array[j + 1]) || (ptr->from == vertex_array[j + 1] && ptr->to == vertex_array[j])) {
                        edge_color = "red";
                        edge_width = 3;
                        break;
                    }
                }
                
                file << "  \"" << graph.vertices[ptr->from]->id << "\" -- \"" 
                     << graph.vertices[ptr->to]->id << "\" [color=" << edge_color 
                     << ", penwidth=" << edge_width << "];\n";
            }
            ptr = ptr->next;
        }
    }
    
    file << "}\n";
    file.close();

    std::string png_filename = "graph.png";
    std::string command = "dot -Tpng graph.dot -o " + png_filename;

    if (std::system(command.c_str()) != 0){
        throw std::runtime_error("error while generating PNG-file");
    }

    char* result_url = new char[1024];

    try{
        std::filesystem::path abs_path = std::filesystem::canonical("graph.dot");
        std::string absolute_path_str = abs_path.string();
    
        if (absolute_path_str.length() > 1017){
            delete[] result_url;
            throw std::runtime_error("Path too long");
        }

        std::snprintf(result_url, 1024, "file://%s", absolute_path_str.c_str());
        return result_url;
    
    } catch (const std::filesystem::filesystem_error& ex) {
        delete[] result_url;
        throw std::runtime_error("Cannot get absolute path");
    }
}