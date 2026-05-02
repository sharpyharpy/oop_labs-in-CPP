#ifndef DICE_BAG_HPP
#define DICE_BAG_HPP
#include <dice.hpp>
#include <iostream>
#include <string>

namespace Board{
    /**
     * @brief Class, representing a bag of dice
     * 
     */
    class DiceBag{
    private:
        int dice_amount; /// <- amount of dices in a bag
        Dice *dice_array; /// <- array of dices
    public:
        /**
         * @brief Construct a new Dice Bag object
         * 
         */
        DiceBag();

        /**
         * @brief Construct a new Dice Bag object
         * 
         * @param amount - given amount of dices
         */
        DiceBag(int amount);

        /**
         * @brief Construct a new Dice Bag object with given amount of dices and array of values
         * 
         * @param amount - given amount of dices
         * @param values - array of values
         */
        DiceBag(int amount, int*& values);

        /**
         * @brief Destroy the Dice Bag object
         * 
         */
        ~DiceBag();

        /**
         * @brief Construct a new Dice Bag object by copying info from another Dice Bag object
         * Copy constructor
         * @param dice_bag - dice bag to copy 
         */
        DiceBag(const DiceBag& dice_bag);

        /**
         * @brief Construct a new Dice Bag object by moving info from another Dice Bag object
         * Move constructor
         * @param dice_bag - dice bag to move
         */
        DiceBag(DiceBag&& dice_bag);


        /**
         * @brief Get the amount of dices in the bag
         * 
         * @return int - amount of dices
         */
        int get_dice_amount() const { return dice_amount; }

        /**
         * @brief Get the summarized score from all dices
         * 
         * @return int - summarized score
         */
        int get_summarized_score() const;

        /**
         * @brief checks if dice with given value exists in a bag
         * 
         * @param value - given value
         * @return true 
         * @return false 
         */
        bool check_for_value(int value) const;

        /**
         * @brief returns a string with a dice as an ascii art
         * 
         * @return std::string - pictures of dices from the bag
         */
        std::string form_ascii_art() const;

        /**
         * @brief finds first dice with the given value
         * 
         * @param value - given dice value
         * @return int - index of found dice (-1 if not exists)
         */
        int find_first_value_enter(int value) const;


        /**
         * @brief overloaded = operator. Used to move data from one DiceBag object to another
         * Moving =
         * @param dice_bag - DiceBag object to move data from
         * @return DiceBag& 
         */
        DiceBag& operator = (DiceBag&& dice_bag);

        /**
         * @brief overloaded input operator. Used to get the info about a Dice object from the input stream
         * 
         * @param s - the input stream
         * @param dice - link to a DiceBag object
         * @return std::istream& 
         */
        friend std::istream& operator >> (std::istream& s, DiceBag& dice);

        /**
         * @brief overloaded output operator. Used to put the info about a DiceBag object to the output stream
         * 
         * @param os - the output stream
         * @param dice - link to a DiceBag object
         * @return std::ostream& 
         */
        friend std::ostream& operator << (std::ostream& os, const DiceBag& dice);

        /**
         * @brief overloaded operator []
         * Used for access to Dice object by index, allow to change it
         * @param idx - index of element in the array of dices
         * @return Dice& - a wanted dice by index
         */
        Dice& operator [] (int idx);

        /**
         * @brief overloaded operator []
         * Used for access to const Dice object by index, disallow to change it
         * @param idx - index of element in the array of dices
         * @return Dice& - a wanted dice by index
         */
        const Dice& operator [] (int idx) const;

        /**
         * @brief overloaded operator ()
         * Used to roll all the dices in the bag
         */
        void operator () ();

        /**
         * @brief overloaded operator ()
         * Used to roll the dice by given index
         * @param idx - index of the dice to roll
         */
        void operator () (int idx);

        /**
         * @brief overloaded operator +=
         * Adds a dice into a bag
         * @param dice - dice
         * @return DiceBag& - changed dice bag 
         */
        DiceBag& operator += (Dice& dice);

        /**
         * @brief overloaded operator -=
         * Removes all dices with the given value from the bag
         * @param value - given dice value
         * @return DiceBag& - changed dice bag 
         */
        DiceBag& operator -= (int value);
    };
}
#endif