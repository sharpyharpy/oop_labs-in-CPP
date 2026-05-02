#include <dice.hpp>
#include <dice_bag.hpp>
#include <iostream>
#include <string>
#include <format>

namespace Board{
    DiceBag::DiceBag(){
        dice_amount = 0;
        dice_array = nullptr;
    }

    DiceBag::DiceBag(int amount){
        if (amount <= 0){
                throw std::invalid_argument("invalid number of dices");
            }
        dice_amount = amount;
        dice_array = new Dice[amount];
    }

    DiceBag::DiceBag(int amount, int*& values){
        dice_amount = amount;
        dice_array = new Dice[amount];
        for (int i = 0; i < amount; i++){
            dice_array[i].set_value(values[i]);
        }
    }

    DiceBag::~DiceBag(){
        delete[] dice_array;
    }

    DiceBag::DiceBag(const DiceBag& dice_bag):dice_amount(dice_bag.dice_amount), dice_array(nullptr){
        if (dice_amount > 0){
            dice_array = new Dice[dice_amount];
            std::copy(dice_bag.dice_array, dice_bag.dice_array + dice_amount, dice_array);
        }
    }

    DiceBag::DiceBag(DiceBag&& dice_bag){
        dice_amount = dice_bag.dice_amount;
        dice_array = dice_bag.dice_array;
        dice_bag.dice_amount = 0;
        dice_bag.dice_array = nullptr;
    }



    int DiceBag::get_summarized_score()const{
        int score = 0;
        for (int i = 0; i < dice_amount; i++){
            score += dice_array[i].get_value();
        }
        return score;
    }

    bool DiceBag::check_for_value(int value) const{
        for (int i = 0; i < dice_amount; i++){
            if (dice_array[i].get_value() == value){
                return true;
            }
        }
        return false;
    }

    std::string DiceBag::form_ascii_art() const{
        std::string art;
        for (int i = 0; i < dice_amount; i++){
            art += std::format(R"(   _______
 /_______/|
|*      *||
|   {:2}   ||
|*______*|/
)", dice_array[i].get_value());
        }
        return art;
    }

    int DiceBag::find_first_value_enter(int value) const{
        for (int i = 0; i < dice_amount; i++){
            if (dice_array[i].get_value() == value){
                return i;
            }
        }
        return -1;
    }



    DiceBag& DiceBag:: operator = (DiceBag&& dice_bag){
        if(this == &dice_bag){
            return *this;
        }
        delete[] dice_array;
        dice_array = dice_bag.dice_array;
        dice_amount = dice_bag.dice_amount;
        dice_bag.dice_amount = 0;
        dice_bag.dice_array = nullptr;
        return *this;
    }

    std::istream& operator >> (std::istream& s, DiceBag& dice_bag){
        int amount;
        Dice* array = nullptr;
        s >> amount;
        if (!s.good()) return s;
        if (amount <= 0){
            s.setstate(std::ios::failbit);
            return s;
        }
        try{
            array = new Dice[amount];
        } catch(...){
            s.setstate(std::ios::failbit);
            return s;
        }
        try{
            for (int i = 0; i < amount; i++){
                s >> array[i];
                if(!s.good()){
                    delete[] array;
                    return s;
                }
            }
        } catch(...){
            delete[] array;
            if(s.good()) s.setstate(std::ios::failbit);
            throw std::invalid_argument("invalid value");
            return s;
        }

        delete[] dice_bag.dice_array;
        dice_bag.dice_amount = amount;
        dice_bag.dice_array = array;
        return s;
    }

    std::ostream& operator << (std::ostream& os, const DiceBag& dice_bag){
        os << "Dices in the bag: " << dice_bag.dice_amount << '\n';
        os << "{\n";
        for (int i = 0; i < dice_bag.dice_amount; i++){
            os << dice_bag.dice_array[i];
        }
        os << "}";
        return os;
    }

    Dice& DiceBag:: operator [] (int idx){
        if (idx >= dice_amount){
            throw std::out_of_range("There's no such dice in the bag");
        }
        return dice_array[idx];
    }

    const Dice& DiceBag:: operator [] (int idx) const{
         if (idx >= dice_amount){
            throw std::out_of_range("There's no such dice in the bag");
        }
        return dice_array[idx];
    }

    void DiceBag:: operator () (){
        for (int i = 0; i < dice_amount; i++){
            dice_array[i].roll_the_dice();
        }
    }

    void DiceBag:: operator () (int idx){
        dice_array[idx].roll_the_dice();
    }

    DiceBag& DiceBag:: operator += (Dice& dice){
        Dice *new_array = new Dice[dice_amount + 1];
        std::copy(dice_array, dice_array + dice_amount, new_array);
        new_array[dice_amount] = dice;
        delete[] dice_array;
        dice_amount += 1;
        dice_array = new_array;
        return *this;
    }

    DiceBag& DiceBag:: operator -= (int value){
        while (check_for_value(value)){
            int index = find_first_value_enter(value);
            if (index == -1){
                break;
            }
            if (dice_amount == 1){
                delete[] dice_array;
                dice_array = nullptr;
                dice_amount = 0;
                break;
            }
            Dice *new_array = new Dice[dice_amount - 1];
            int j = 0;
            for (int i = 0; i < dice_amount; i++) {
                if (i != index){
                    new_array[j] = dice_array[i];
                    j+=1;
                }
            }
        delete[] dice_array;
        dice_array = new_array;
        dice_amount -= 1;
        }
        return *this;
    }
}