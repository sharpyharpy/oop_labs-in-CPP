#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP

#include <dice.hpp>
#include <dice_bag.hpp>
#include <vector>
#include <iostream>


bool get_int(int &num);
int get_int_cycled();
int get_option();
int get_non_negative_int();
int get_bag_index(const std::vector<Board::DiceBag>& bags);
int get_dice_index(const Board::DiceBag& bag);
Board::Possibility get_possibilities(int edges);

void print_menu();
void dialogue_add_bag(std::vector<Board::DiceBag>& bags);
void dialogue_remove_bag(std::vector<Board::DiceBag>& bags);
void dialogue_print_bag_state(const std::vector<Board::DiceBag>& bags);
void dialogue_add_dice_to_bag(std::vector<Board::DiceBag>& bags);
void dialogue_roll_dice_in_bag(std::vector<Board::DiceBag>& bags);
void dialogue_set_dice_value(std::vector<Board::DiceBag>& bags);
void dialogue_set_dice_possibilities(std::vector<Board::DiceBag>& bags);
void dialogue_get_summarized_score(const std::vector<Board::DiceBag>& bags);
void dialogue_remove_dice_by_value(std::vector<Board::DiceBag>& bags);
void dialogue_roll_all_dice(std::vector<Board::DiceBag>& bags);
void dialogue_compare_dice(std::vector<Board::DiceBag>& bags);
void dialogue_print_bag_art(const std::vector<Board::DiceBag>& bags);
void dialogue_print_dice_state(const std::vector<Board::DiceBag>& bags);
void dialogue_print_dice_art(const std::vector<Board::DiceBag>& bags);
void dialogue_move_bag(std::vector<Board::DiceBag>& bags);
void dialogue_copy_bag(std::vector<Board::DiceBag>& bags);
void dialogue_move_construct_bag(std::vector<Board::DiceBag>& bags);
void dialogue_input_bag_from_stream(std::vector<Board::DiceBag>& bags);


#endif