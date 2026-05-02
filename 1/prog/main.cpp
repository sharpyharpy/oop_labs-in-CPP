#include <iostream>
#include <stdexcept>

#include "graph_lib.hpp"
#include "functions.hpp"

int main(){
	Graph graph = {0, {}};
	int option = 0;
	print_menu();
	try{
		do{	
			option = get_option();
			switch (option){
				case 1:
					dialogue_add_vertex(graph);
					break;
				case 2:
					dialogue_remove_vertex(graph);
					break;
				case 3:
					dialogue_add_edge(graph);
					break;
				case 4:
					dialogue_remove_edge(graph);
					break;
				case 5:
					graph_print_adjacency_list(graph);
					break;
				case 6:
					graph_free(graph);
					std::cout << "The graph is free now!" << std::endl;
					break;
				case 7:
					dialogue_graph_export_to_dot(graph);
					break;
				case 8:
					std::cout << "Exiting...\n";
					graph_free(graph);
					return 0;
				case 9:
					print_menu();
					break;
				default:
					std::cout << "Wrong option, try again!" << std::endl;
					break;
			}
		}while (true);
	} catch(const std::bad_alloc& e){
		std::cerr << "Memory allocation error: " << e.what() << std::endl;
		graph_free(graph);
		return 1;
	} catch(const std::runtime_error& e){
		std::cerr << "Runtime error occured: " << e.what() << std::endl;
		graph_free(graph);
		return 1;
	}catch(const std::exception& e){
		std::cerr << "Error occured: " << e.what() << std::endl;
		graph_free(graph);
		return 1;
	}
}
	
	 
