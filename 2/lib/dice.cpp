#include <dice.hpp>
#include <iostream>
#include <string>
#include <random>
#include <format>

namespace Board{
        Dice::Dice(){
            edges = 6;
            value_possibilities.amount = 6;
            int *arr = new int[6];
            for (int i = 0; i < 6; i++){
                arr[i] = 1;
            }
            value_possibilities.array = arr;
            current_value = Dice::generate_random(edges, value_possibilities);
        };

        Dice::~Dice(){
            delete[] value_possibilities.array;
        }

        Dice::Dice(int edg){
            if (edg > 20 || edg <= 0){
                throw std::invalid_argument("invalid number of edges");
            }
            edges = edg;
            int *arr = new int[edg];
            for (int i = 0; i < edg; i++){
                arr[i] = 1;
            }
            value_possibilities.amount = edg;
            value_possibilities.array = arr;
            current_value = Dice::generate_random(edges, value_possibilities);
        }

        Dice::Dice(int edg, int value){
            if (edg > 20 || edg <= 0){
                throw std::invalid_argument("invalid number of edges");
            }
            if (value > edg || value < 1){
                throw std::invalid_argument("invalid value");
            }
            edges = edg;
            current_value = value;
            int *arr = new int[edg];
            for (int i = 0; i < edg; i++){
                arr[i] = 1;
            }
            value_possibilities.amount = edg;
            value_possibilities.array = arr;
        }

        Dice::Dice(int edg, int value, Possibility& possibilities){
            if (edg > 20 || edg <= 0){
                throw std::invalid_argument("invalid number of edges");
            }
            if (value > edg || value < 1){
                throw std::invalid_argument("invalid value");
            }
            if (edg != possibilities.amount){
                throw std::invalid_argument("amount of possibilities is not equal to edges");
            }
            edges = edg;
            current_value = value;
            value_possibilities.amount = possibilities.amount;
            value_possibilities.array = new int[possibilities.amount];
            std::copy(possibilities.array, possibilities.array + possibilities.amount, value_possibilities.array);
        }

        Dice::Dice(int edg, Possibility& possibilities){
            edges = edg;
            if (edg != possibilities.amount){
                throw std::invalid_argument("amount of possibilities is not equal to edges");
            }
            current_value = generate_random(edg, possibilities);
            value_possibilities.amount = possibilities.amount;
            value_possibilities.array = new int[possibilities.amount];
            std::copy(possibilities.array, possibilities.array + possibilities.amount, value_possibilities.array);
        }

        int Dice::get_edges() const{
            return edges;
        }
        int Dice::get_value() const{
            return current_value;
        }
        Possibility Dice::get_possibilities() const{
            return value_possibilities;
        }

        void Dice::set_value(int value){
            if (value < 1 || value > edges){
                throw std::invalid_argument("invalid value");
            }
            current_value = value;
        }
        
        void Dice::set_possibilities(Possibility& possibilities){
            if (edges != possibilities.amount){
                throw std::invalid_argument("amount of possibilities is not equal to edges");
            }
            delete[] value_possibilities.array;
            value_possibilities.amount = possibilities.amount;
            value_possibilities.array = new int[possibilities.amount];
            std::copy(possibilities.array, possibilities.array + possibilities.amount, value_possibilities.array);
        }

        int Dice::generate_random(int edges, Possibility& possibilities){
            std::random_device rd;
            std::mt19937 gen(rd());
            std::discrete_distribution<int> dist(possibilities.array, possibilities.array + edges);
            return dist(gen) + 1;
        }

        int Dice::roll_the_dice(){
            current_value = generate_random(edges, value_possibilities);
            return current_value;
        }

        bool Dice::dice_correct(int edges, int value){
            if (edges > 20 || edges < 0 || value < 1 || value > edges){
                return false;
            }
            return true;
        }

    std::string Dice::form_ascii_art() const{
        std::string art;
        art = std::format(R"(   _______
 /_______/|
|*      *||
|   {:2}   ||
|*______*|/
)", current_value);
        return art;
    }
    
    std::ostream& operator << (std::ostream& os, const Dice& dice){
        os << dice.current_value;
        os << '/' << dice.edges << '\n';
        Possibility pos = dice.value_possibilities;
        os << " [";
        for (int i = 0; i < pos.amount; i++){
            os << pos.array[i];
            if (i < pos.amount - 1) os << ", ";
        }
        os << "]\n";
        return os;
    }

    std::istream& operator >> (std::istream& s, Dice& dice){
        int edges, value;
        int* possibilities = nullptr;
        s >> edges >> value;
        if (!s.good()) return s;
        if (!Dice::dice_correct(edges, value)){
            throw std::invalid_argument("invalid value");
            s.setstate(std::ios::failbit);
            return s;
        }
        try{
            possibilities = new int[edges];
        } catch(...){
            s.setstate(std::ios::failbit);
            return s;
        }
        try{
            for (int i = 0; i < edges; i++){
                s >> possibilities[i];
                if(!s.good()){
                    delete[] possibilities;
                    return s;
                }
            }
        } catch(...){
            delete[] possibilities;
            if(s.good()) s.setstate(std::ios::failbit);
            return s;
        }
        delete[] dice.value_possibilities.array;
        dice.current_value = value;
        dice.edges = edges;
        dice.value_possibilities.amount = edges;
        dice.value_possibilities.array = possibilities;
        return s;
    }

    Dice::Dice(const Dice& dice){
        current_value = dice.current_value;
        edges = dice.edges;
        value_possibilities.amount = dice.edges;
        value_possibilities.array = new int[dice.edges];
        std::copy(dice.value_possibilities.array, dice.value_possibilities.array + dice.edges, value_possibilities.array);
    }


    Dice& Dice::operator = (const Dice& dice){
        if(this == &dice){
            return *this;
        }
        int *new_array = new int[dice.edges];
        std::copy(dice.value_possibilities.array, dice.value_possibilities.array + dice.edges, new_array);
        delete[] value_possibilities.array;
        value_possibilities.array = new_array;
        value_possibilities.amount = dice.value_possibilities.amount;
        edges = dice.edges;
        current_value = dice.current_value;
        return *this;
    }

    Dice::Dice(Dice&& dice){
        current_value = dice.current_value;
        edges = dice.edges;
        value_possibilities.array = dice.value_possibilities.array;
        value_possibilities.amount = dice.value_possibilities.amount;
        dice.value_possibilities.array = nullptr;
        dice.value_possibilities.amount = 0;
        dice.edges = 6;
        dice.current_value = 1;
    }

    Dice& Dice::operator = (Dice&& dice){
        if(this == &dice){
            return *this;
        }
        delete[] value_possibilities.array;
        value_possibilities.array = dice.value_possibilities.array;
        value_possibilities.amount = dice.value_possibilities.amount;
        edges = dice.edges;
        current_value = dice.current_value;
        dice.value_possibilities.array = nullptr;
        dice.value_possibilities.amount = 0;
        dice.edges = 6;
        dice.current_value = 1;
        return *this;
    }

}
