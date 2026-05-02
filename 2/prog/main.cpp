#include <iostream>
#include <stdexcept>
#include <vector>

#include "dice.hpp"
#include "dice_bag.hpp"
#include "functions.hpp"

int main(){
    std::vector<Board::DiceBag> bags;
    int option = 0;
    print_menu();
    
    try{
        do{
            option = get_option();
            switch (option){
                case 1:
                    dialogue_add_bag(bags);
                    break;
                case 2:
                    dialogue_remove_bag(bags);
                    break;
                case 3:
                    dialogue_print_bag_state(bags);
                    break;
                case 4:
                    dialogue_add_dice_to_bag(bags);
                    break;
                case 5:
                    dialogue_roll_dice_in_bag(bags);
                    break;
                case 6:
                    dialogue_set_dice_value(bags);
                    break;
                case 7:
                    dialogue_set_dice_possibilities(bags);
                    break;
                case 8:
                    dialogue_get_summarized_score(bags);
                    break;
                case 9:
                    dialogue_remove_dice_by_value(bags);
                    break;
                case 10:
                    dialogue_roll_all_dice(bags);
                    break;
                case 11:
                    dialogue_compare_dice(bags);
                    break;
                case 12:
                    dialogue_print_bag_art(bags);
                    break;
                case 13:
                    dialogue_print_dice_state(bags);
                    break;
                case 14:
                    dialogue_print_dice_art(bags);
                    break;
                case 15:
                    dialogue_move_bag(bags);
                    break;
                case 16:
                    dialogue_copy_bag(bags);
                    break;
                case 17:
                    dialogue_move_construct_bag(bags);
                    break;
                case 18:
                    dialogue_input_bag_from_stream(bags);
                    break;
                case 19:
                    std::cout << "Exiting...\n";
                    return 0;
                case 20:
                    print_menu();
                    break;
                default:
                    std::cout << "Wrong option, try again!" << std::endl;
                    break;
            }
        } while (true);
    } catch(const std::bad_alloc& e){
        std::cerr << "Memory allocation error: " << e.what() << std::endl;
    } catch(const std::runtime_error& e){
        std::cerr << "Runtime error occurred: " << e.what() << std::endl;
    } catch(const std::exception& e){
        std::cerr << "Error occurred: " << e.what() << std::endl;
    }
    return 1;
}