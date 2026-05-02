#ifndef DICE_HPP
#define DICE_HPP
#include <iostream>
#include <string>

namespace Board{
    /**
     * @brief Structure for possibilities of each value on the dice. Weight_of_value_i = array[i-1]
     * 
     */
    struct Possibility{
        int amount; /// <- amount of edges
        int *array; /// <- vector of weights
    };

    /**
     * @brief Class, representing a dice
     * 
     */
    class Dice{

        private:
        int current_value; ///< current value of the dice
        int edges; ///< amount of edges of the dice (could be from 1 to 20)
        Possibility value_possibilities; ///< possibilities of each value

        public:
        /**
         * @brief Construct a new Dice object 
         * Fair dice with 6 edges and random value
         */
        Dice();

        /**
         * @brief Destroy the Dice object
         */
        ~Dice();

        /**
         * @brief Construct a new Dice object
         * Fair dice with "edg" edges and random value
         * @param edg amount of edges
         */
        Dice(int edg);

        /**
         * @brief Construct a new Dice object
         * Fair dice with "edg" edges and given value
         * @param edg  amount of edges
         * @param value dice value
         */
        Dice(int edg, int value);

        /**
         * @brief Construct a new Dice object
         * Dice with "edg" edges, given possibilities and given value
         * @param edg 
         * @param value 
         * @param possibilities 
         */
        Dice(int edg, int value, Possibility& possibilities);

        /**
         * @brief Construct a new Dice object
         * * Dice with "edg" edges, given possibilities and random value
         * @param edg 
         * @param possibilities 
         */

        Dice(int edg, Possibility& possibilities);
        /**
         * @brief Construct a new Dice object by copying another Dice object
         * Copy constructor
         * @param dice dice to copy
         */
        Dice(const Dice& dice);

        /**
         * @brief Construct a new Dice object by moving info from another Dice object
         * Move constructor
         * @param dice dice to move
         */
        Dice(Dice&& dice);


        /**
         * @brief sets to a dice and returns a random value in range of dice edges
         * 
         * @return int - result random value
         */
        int roll_the_dice();

        /**
         * @brief generates a random value, based on the amount of edges and vector of possibilities
         * Not depends on any Dice object
         * @param edges 
         * @param possibilities 
         * @return int - result random value
         */
        static int generate_random(int edges, Possibility& possibilities);

        /**
         * @brief checks if the dice is correct (if value > 0 && value <= edges)
         * 
         * @param edges 
         * @param value 
         * @return true 
         * @return false 
         */
        static bool dice_correct(int edges, int value);

        /**
         * @brief returns a string with a dice as an ascii art
         * 
         * @return std::string - picture of a dice
         */
        std::string form_ascii_art() const;


        /**
         * @brief Get the edges from Dice object
         * 
         * @return int - amount of edges
         */
        int get_edges() const;

        /**
         * @brief Get the value from Dice object
         * 
         * @return int - current dice value
         */
        int get_value() const;

        /**
         * @brief Get the possibilities from Dice object
         * 
         * @return Possibility - struct with vector of possibilities
         */
        Possibility get_possibilities() const;

        
        /**
         * @brief Set the value to Dice object
         * 
         * @param value - value to set
         */
        void set_value(int value);

        /**
         * @brief Set the possibilities to Dice object
         * 
         * @param possibilities - possibilities to set
         */
        void set_possibilities(Possibility& possibilities);
        

        /**
         * @brief overloaded operaror ==. checks if two dices have equal values
         * 
         * @param rhs - dice to compare with
         * @return true - if equal
         * @return false - if not equal
         */
        bool operator == (const Dice& rhs) const { return current_value == rhs.current_value;};

        /**
         * @brief overloaded input operator. Used to get the info about a Dice object from the input stream
         * 
         * @param s - the input stream
         * @param dice - link to a Dice object
         * @return std::istream& 
         */
        friend std::istream& operator >> (std::istream& s, Dice& dice);

        /**
         * @brief overloaded output operator. Used to put the info about a Dice object into the output stream
         * 
         * @param s - the output stream
         * @param dice - link to a Dice object
         * @return std::ostream& 
         */
        friend std::ostream& operator << (std::ostream& s, const Dice& dice);

        /**
         * @brief overloaded = operator. Used to copy data from one Dice object to another
         * Copying =
         * @param dice - Dice object to copy
         * @return Dice& 
         */
        Dice& operator = (const Dice& dice);

        /**
         * @brief overloaded = operator. Used to move data from one Dice object to another
         * Moving = 
         * @param dice - Dice object to move data from
         * @return Dice& 
         */
        Dice& operator = (Dice&& dice);

    };
}

#endif