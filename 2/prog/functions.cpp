#include <iostream>
#include <cstdlib>
#include <string>
#include <limits>
#include <vector>
#include <sstream>

#include "dice.hpp"
#include "dice_bag.hpp"
#include "functions.hpp"

using namespace Board;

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
    while(!get_int(num)){
        std::cout << "Invalid input. Please enter an integer: ";
    }
    return num;
}

int get_option(){
    int option;
    std::cout << "Choose an option from list: ";
    option = get_int_cycled();
    return option;
}

int get_non_negative_int(){
    int num = -1;
    while (num < 0){
        num = get_int_cycled();
        if (num < 0){
            std::cout << "Please enter a non-negative number: ";
        }
    }
    return num;
}

int get_bag_index(const std::vector<DiceBag>& bags){
    if (bags.empty()){
        throw std::runtime_error("No bags available");
    }

    std::cout << "Available bags (0-" << bags.size() - 1 << "): ";
    for (size_t i = 0; i < bags.size(); ++i){
        std::cout << i << " ";
    }
    std::cout << "\nEnter bag index: ";

    int index = get_int_cycled();
    int size = bags.size();
    if (index < 0 || index >= size){
        throw std::runtime_error("Invalid bag index");
    }
    return index;
}

int get_dice_index(const DiceBag& bag){
    int dice_count = bag.get_dice_amount();
    if (dice_count == 0){
        throw std::runtime_error("Bag is empty");
    }

    std::cout << "Available dice indices (0-" << dice_count - 1 << "): ";
    for (int i = 0; i < dice_count; ++i){
        std::cout << i << " ";
    }
    std::cout << "\nEnter dice index: ";

    int index = get_int_cycled();
    if (index < 0 || index >= dice_count){
        throw std::runtime_error("Invalid dice index");
    }
    return index;
}

Possibility get_possibilities(int edges){
    Possibility possibilities;
    possibilities.amount = edges;
    possibilities.array = new int[edges];

    std::cout << "Enter probabilities for " << edges << " edges:\n";
    for (int i = 0; i < edges; ++i){
        std::cout << "Edge " << (i + 1) << ": ";
        possibilities.array[i] = get_non_negative_int();
    }

    return possibilities;
}

void print_menu(){
    std::cout << "\n_________________________\n";
    std::cout << "DICE AND DICE BAG TESTING MENU\n\n";
    std::cout << "1. Add new bag to vector\n";
    std::cout << "2. Remove bag from vector by index\n";
    std::cout << "3. Print bag state\n";
    std::cout << "4. Add dice to selected bag\n";
    std::cout << "5. Roll dice in selected bag\n";
    std::cout << "6. Set dice value in selected bag\n";
    std::cout << "7. Set dice possibilities in selected bag\n";
    std::cout << "8. Get total score of selected bag\n";
    std::cout << "9. Remove all dice with value from selected bag\n";
    std::cout << "10. Roll all dice in selected bag\n";
    std::cout << "11. Compare two dice in selected bag\n";
    std::cout << "12. Print bag as ASCII art\n";
    std::cout << "13. Print dice state in selected bag\n";
    std::cout << "14. Print dice as ASCII art\n";
    std::cout << "15. Move bag to another (operator=)\n";
    std::cout << "16. Create copy of bag (copy constructor)\n";
    std::cout << "17. Create moved bag (move constructor)\n";
    std::cout << "18. Input bag from stream\n";
    std::cout << "19. Exit program\n";
    std::cout << "20. HELP\n";
    std::cout << "_________________________\n" << std::endl;
}

void dialogue_add_bag(std::vector<DiceBag>& bags){
    std::cout << "Choose bag constructor:\n";
    std::cout << "1. Empty bag\n";
    std::cout << "2. Bag with specified number of default dice\n";
    std::cout << "3. Bag with specified dice values\n";
    
    int choice = get_int_cycled();
    
    try{
        switch (choice){
            case 1:{
                bags.push_back(DiceBag());
                std::cout << "Empty bag added successfully!\n";
                break;
            }
            case 2:{
                std::cout << "Enter number of dice: ";
                int amount = get_non_negative_int();
                bags.push_back(DiceBag(amount));
                std::cout << "Bag with " << amount << " dice added successfully!\n";
                break;
            }
            case 3:{
                std::cout << "Enter number of dice: ";
                int amount = get_non_negative_int();
                int* values = new int[amount];
                std::cout << "Enter " << amount << " dice values:\n";
                for (int i = 0; i < amount; ++i){
                    std::cout << "Dice " << i << ": ";
                    values[i] = get_non_negative_int();
                }

                bags.push_back(DiceBag(amount, values));
                delete[] values;
                std::cout << "Bag with given values added successfully!\n";
                break;
            }
            default:{
                std::cout << "Invalid choice!\n";
                return;
            }
        }
    } catch (const std::exception& e){
        std::cerr << "Error creating bag: " << e.what() << std::endl;
    }
}

void dialogue_remove_bag(std::vector<DiceBag>& bags){
    if (bags.empty()){
        std::cout << "No bags to remove!\n";
        return;
    }

    int index = get_bag_index(bags);
    bags.erase(bags.begin() + index);
    std::cout << "Bag removed successfully!\n";
}

void dialogue_print_bag_state(const std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    std::cout << "Bag " << index << " state:\n";
    std::cout << bags[index] << std::endl;
}

void dialogue_add_dice_to_bag(std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    std::cout << "Choose dice constructor:\n";
    std::cout << "1. Default dice\n";
    std::cout << "2. Dice with given edges\n";
    std::cout << "3. Dice with given edges and value\n";
    std::cout << "4. Dice with given edges and possibilities\n";
    std::cout << "5. Dice with given edges, value and possibilities\n";
    std::cout << "6. Input dice from stream\n";

    int choice = get_int_cycled();

    try{
        Dice new_dice;
        switch (choice){
            case 1:{
                new_dice = Dice();
                break;
            }
            case 2:{
                std::cout << "Enter number of edges: ";
                int edges = get_non_negative_int();
                new_dice = Dice(edges);
                break;
            }
            case 3:{
                std::cout << "Enter number of edges: ";
                int edges = get_non_negative_int();
                std::cout << "Enter value: ";
                int value = get_non_negative_int();
                new_dice = Dice(edges, value);
                break;
            }
            case 4:{
                std::cout << "Enter number of edges: ";
                int edges = get_non_negative_int();
                Possibility possibilities = get_possibilities(edges);
                new_dice = Dice(edges, possibilities);
                break;
            }
            case 5:{
                std::cout << "Enter number of edges: ";
                int edges = get_non_negative_int();
                std::cout << "Enter value: ";
                int value = get_non_negative_int();
                Possibility possibilities = get_possibilities(edges);
                new_dice = Dice(edges, value, possibilities);
                break;
            }
            case 6:{
                std::cout << "Enter dice data (edges value prob1 prob2 ...): ";
                std::cin >> new_dice;
                break;
            }
            default:
                std::cout << "Invalid choice!\n";
                return;
        }
        bags[bag_index] += new_dice;
        std::cout << "Dice added successfully!\n";
    } catch (const std::exception& e){
        std::cerr << "Error adding dice: " << e.what() << std::endl;
    }
}

void dialogue_roll_dice_in_bag(std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    int dice_index = get_dice_index(bags[bag_index]);
    try {
        bags[bag_index](dice_index);
        std::cout << "Dice rolled successfully! New value: "
                  << bags[bag_index][dice_index].get_value() << std::endl;
    } catch (const std::exception& e){
        std::cerr << "Error rolling dice: " << e.what() << std::endl;
    }
}

void dialogue_set_dice_value(std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    int dice_index = get_dice_index(bags[bag_index]);

    std::cout << "Enter new value: ";
    int value = get_non_negative_int();

    try{
        bags[bag_index][dice_index].set_value(value);
        std::cout << "Value set successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error setting value: " << e.what() << std::endl;
    }
}

void dialogue_set_dice_possibilities(std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    int dice_index = get_dice_index(bags[bag_index]);

    int edges = bags[bag_index][dice_index].get_edges();
    std::cout << "Dice has " << edges << " edges\n";

    try{
        Possibility possibilities = get_possibilities(edges);
        bags[bag_index][dice_index].set_possibilities(possibilities);
        delete[] possibilities.array;
        std::cout << "Possibilities set successfully!\n";
    } catch (const std::exception& e){
        std::cerr << "Error setting possibilities: " << e.what() << std::endl;
    }
}

void dialogue_get_summarized_score(const std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    int score = bags[index].get_summarized_score();
    std::cout << "Total score of bag " << index << ": " << score << std::endl;
}

void dialogue_remove_dice_by_value(std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    std::cout << "Enter value to remove: ";
    int value = get_non_negative_int();

    try{
        bags[index] -= value;
        std::cout << "Dice with value " << value << " removed successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error removing dice: " << e.what() << std::endl;
    }
}

void dialogue_roll_all_dice(std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    try{
        bags[index]();
        std::cout << "All dice rolled successfully!\n";
    } catch (const std::exception& e){
        std::cerr << "Error rolling dice: " << e.what() << std::endl;
    }
}

void dialogue_compare_dice(std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    std::cout << "Select first dice:\n";
    int dice1_index = get_dice_index(bags[bag_index]);
    std::cout << "Select second dice:\n";
    int dice2_index = get_dice_index(bags[bag_index]);

    bool equal = (bags[bag_index][dice1_index] == bags[bag_index][dice2_index]);
    std::cout << "Dice " << dice1_index << " and dice " << dice2_index 
              << " are " << (equal ? "equal" : "not equal") << std::endl;
}

void dialogue_print_bag_art(const std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    std::cout << "Bag " << index << " ASCII art:\n";
    std::cout << bags[index].form_ascii_art() << std::endl;
}

void dialogue_print_dice_state(const std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    int dice_index = get_dice_index(bags[bag_index]);

    std::cout << "Dice state:\n";
    std::cout << bags[bag_index][dice_index] << std::endl;
}

void dialogue_print_dice_art(const std::vector<DiceBag>& bags){
    int bag_index = get_bag_index(bags);
    int dice_index = get_dice_index(bags[bag_index]);

    std::cout << "Dice ASCII art:\n";
    std::cout << bags[bag_index][dice_index].form_ascii_art() << std::endl;
}

void dialogue_move_bag(std::vector<DiceBag>& bags){
    if (bags.size() < 2){
        std::cout << "Need at least 2 bags for move operation!\n";
        return;
    }
    std::cout << "Select source bag:\n";
    int src_index = get_bag_index(bags);
    std::cout << "Select destination bag:\n";
    int dst_index = get_bag_index(bags);
    try{
        bags[dst_index] = std::move(bags[src_index]);
        std::cout << "Bag moved successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error moving bag: " << e.what() << std::endl;
    }
}

void dialogue_copy_bag(std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    try{
        bags.push_back(DiceBag(bags[index]));
        std::cout << "Bag copied successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error copying bag: " << e.what() << std::endl;
    }
}

void dialogue_move_construct_bag(std::vector<DiceBag>& bags){
    int index = get_bag_index(bags);
    try{
        bags.push_back(DiceBag(std::move(bags[index])));
        std::cout << "Bag move-constructed successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error move-constructing bag: " << e.what() << std::endl;
    }
}

void dialogue_input_bag_from_stream(std::vector<DiceBag>& bags){
    std::cout << "Enter bag data (amount dice1_data dice2_data ...): ";
    DiceBag new_bag;
    try{
        std::cin >> new_bag;
        bags.push_back(new_bag);
        std::cout << "Bag input successfully!\n";
    } catch(const std::exception& e){
        std::cerr << "Error inputting bag: " << e.what() << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

