#include <iostream>
#include <cstdlib>
#include <string>
#include <limits>
#include <vector>

#include "graph_lib.hpp"
#include "functions.hpp"


bool get_int(int &num){
	std::cin >> num;
	if (std::cin.eof())
		throw std::runtime_error("EOF");
	if (std::cin.bad())
		throw std::runtime_error("Broken input");
	if (std::cin.fail()){
		std::cin.clear(); 
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return false;
	}
	return true;
}

int get_int_cycled(){
	int num;
	while(!get_int(num));
	return num;
}

int get_option(){
	int option;
	std::cout << "Choose an option from list: " << std::endl;
	option = get_int_cycled();
	return option;
}

int get_non_negative_int(){
	int vertex_num = -1;
	while (vertex_num < 0){
		vertex_num = get_int_cycled();
	}
	std::cout << "Number accepted!" << std::endl;
	return vertex_num;
}

void print_menu(){
	std::cout << "\n_________________________\n";
	std::cout << "LIST OF OPERATIONS FOR THE GRAPH\n\n";
	std::cout << "1. Add vertex to the graph\n";
	std::cout << "2. Remove vertex from the graph\n";
	std::cout << "3. Add edge between vertices\n";
	std::cout << "4. Remove edge between vertices\n";
	std::cout << "5. Print adjacency list\n";
	std::cout << "6. Free graph memory\n";
	std::cout << "7. Export graph to DOT file (for visualization)\n";
	std::cout << "8. Exit program\n";
	std::cout << "9. HELP\n";
	std::cout << "_________________________\n" << std::endl;
}

int dialogue_add_vertex(Graph &graph){
	int id = 0;

	std::cout << "Enter room id: " << std::endl;
	id = get_int_cycled();
	
	try{
		graph_add_vertex(graph, id);
	} catch (const std::runtime_error &e){
		std::cerr << "Runtime error occured: " << e.what() << std::endl;
	}
	return 0;
}

int dialogue_remove_vertex(Graph &graph){
	int id, index;
	id = get_non_negative_int();
	index = graph_find_vertex_by_id(graph, id);

	try{
		graph_remove_vertex(graph, index);
	} catch (const std::runtime_error &e){
		std::cerr << "Runtime error occured: " << e.what() << std::endl;
	}
	return 0;
}

int dialogue_add_edge(Graph &graph){
	int id1, id2, from, to;

	std::cout << "Enter first vertex id: " << std::endl;
	id1 = get_int_cycled();

	std::cout << "Enter second vertex id: " << std::endl;
	id2 = get_int_cycled();
	
	from = graph_find_vertex_by_id(graph, id1);
	to = graph_find_vertex_by_id(graph, id2);

	try{
		graph_add_edge(graph, from, to);
	} catch(const std::runtime_error &e){
		std::cerr << "Runtime error occured: " << e.what() << std::endl;
	}

	return 0;
}

int dialogue_remove_edge(Graph &graph){
	int id1, id2, from, to;

	std::cout << "Enter first vertex id: " << std::endl;
	id1 = get_int_cycled();
	std::cout << "Enter second vertex id: " << std::endl;
	id2 = get_int_cycled();

	from = graph_find_vertex_by_id(graph, id1);
	to = graph_find_vertex_by_id(graph, id2);

	try{
		graph_remove_edge(graph, from, to);
	} catch (const std::runtime_error &e){
		std::cerr << "Runtime error occured: " << e.what() << std::endl;
	}
	return 0;
}

int choose_overload(){
	int option = 0;
	std::cout << "List of overloads:\n";
	std::cout << "1. Takes only graph as input\n";
	std::cout << "2. Takes vector <int> as an array of vertices to highlight\n";
	std::cout << "3. Takes int* as an array of vertices to highlight\n";
	std::cout << "Choose an overload for the function: " << std::endl;
	while(option < 1 || option > 3){
		option = get_int_cycled();
	}
	std::cout << "Overload successfully chosen!" << std::endl;
	return option;
}

 void get_vertex_array(int* &vertex_array, int &vertex_num){
    std::cout << "Enter " << vertex_num << " vertex indices:" << std::endl;
    try{
    	for (int i = 0; i < vertex_num; i++){
        	std::cout << "Vertex " << (i + 1) << ": ";
        	vertex_array[i] = get_non_negative_int();
		}
    } catch(const std::runtime_error& e){
		delete[] vertex_array;
		throw;
	}
}

void get_vertex_array(std::vector<int> &vertex_array, int &vertex_num){
    while (vertex_num < 2){
        std::cout << "Enter number of vertices to highlight (at least 2): ";
        vertex_num = get_non_negative_int();
        
        if (vertex_num < 2)
            std::cout << "At least 2 vertices are required for path highlighting. Try again." << std::endl;
    }
    
    vertex_array.clear();
    vertex_array.reserve(vertex_num);
    std::cout << "Enter " << vertex_num << " vertex indices:" << std::endl;
    
    for (int i = 0; i < vertex_num; i++){
        std::cout << "Vertex " << (i + 1) << ": ";
        int vertex_index = get_non_negative_int();
        vertex_array.push_back(vertex_index);
    }
}

int dialogue_graph_export_to_dot(Graph &graph){
    int overload = 0;
	overload = choose_overload();
    try {
        switch (overload) {
            case 1: {
                std::string result = graph_export_to_dot(graph);
                std::cout << "Graph successfully exported to: " << result << std::endl;
                break;
            }
            case 2: {
                std::vector<int> vertex_array;
                int vertex_num = 0;
                get_vertex_array(vertex_array, vertex_num);
                
                std::string result = graph_export_to_dot(graph, vertex_array);
                std::cout << "Graph successfully exported to: " << result << std::endl;
                break;
            }
            case 3: {
                int* vertex_array = nullptr;
                int vertex_num = 0;
				while (vertex_num < 2){
        			std::cout << "Enter number of vertices to highlight (at least 2): ";
        			vertex_num = get_non_negative_int();
        
        			if (vertex_num < 2)
            		std::cout << "At least 2 vertices are required for path highlighting. Try again." << std::endl;
    			}
    
    			vertex_array = new int[vertex_num];
				char* result = nullptr;
                get_vertex_array(vertex_array, vertex_num);
                try{
                	result = graph_export_to_dot(graph, vertex_array, vertex_num);
				} catch(const std::runtime_error& e){
					delete[] vertex_array;
					throw;
				}
                std::cout << "Graph successfully exported to: " << result << std::endl;
                
                delete[] vertex_array;
                delete[] result;
                break;
            }
            default:
                throw std::runtime_error("Unexpected case");
        }
    } catch (const std::runtime_error &e){
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
