#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_all.hpp>
#include "dice.hpp"
#include "dice_bag.hpp"

using namespace Board;

TEST_CASE("Dice class testing"){
    SECTION("Dice constructors"){
        SECTION("Default constructor"){
            Dice d;
            REQUIRE(d.get_edges() == 6);
            REQUIRE(d.get_value() >= 1);
            REQUIRE(d.get_value() <= 6);
            Possibility p = d.get_possibilities();
            REQUIRE(p.amount == 6);
            for (int i = 0; i < 6; i++) {
                REQUIRE(p.array[i] == 1);
            }
        }

        SECTION("Constructor with edges"){
            Dice d(16);
            REQUIRE(d.get_edges() == 16);
            REQUIRE(d.get_value() >= 1);
            REQUIRE(d.get_value() <= 16);
            Possibility p = d.get_possibilities();
            REQUIRE(p.amount == 16);
            for (int i = 0; i < 16; i++) {
                REQUIRE(p.array[i] == 1);
            }
        }

        SECTION("Constructor with invalid edges throws exception"){
            REQUIRE_THROWS_AS(Dice(0), std::invalid_argument);
            REQUIRE_THROWS_AS(Dice(22), std::invalid_argument);
            REQUIRE_THROWS_AS(Dice(-7), std::invalid_argument);
        }

        SECTION("Constructor with edges and value"){
            Dice d(8, 3);
            REQUIRE(d.get_edges() == 8);
            REQUIRE(d.get_value() == 3);
            Possibility p = d.get_possibilities();
            REQUIRE(p.amount == 8);
            for (int i = 0; i < 8; i++) {
                REQUIRE(p.array[i] == 1);
            }
        }

        SECTION("Constructor with invalid value throws exception"){
            REQUIRE_THROWS_AS(Dice(6, 0), std::invalid_argument);
            REQUIRE_THROWS_AS(Dice(5, 7), std::invalid_argument);
            REQUIRE_THROWS_AS(Dice(16, -11), std::invalid_argument);
        }

        SECTION("Constructor with edges and possibilities"){
            int arr[] = {1, 2, 3, 4, 5, 6, 7};
            Possibility p{7, arr};
            Dice d(7, p);
            REQUIRE(d.get_edges() == 7);
            REQUIRE(d.get_value() >= 1);
            REQUIRE(d.get_value() <= 7);
            REQUIRE(d.get_possibilities().amount == 7);
        }

        SECTION("Constructor with edges, value and possibilities"){
            int arr[] = {1, 2, 3, 4, 5, 6, 5, 4, 3};
            Possibility p{9, arr};
            Dice d(9, 4, p);
            REQUIRE(d.get_edges() == 9);
            REQUIRE(d.get_value() == 4);
            REQUIRE(d.get_possibilities().amount == 9);
        }

        SECTION("Constructor with mismatched possibilities throws exception"){
            int arr[] = {1, 2, 3};
            Possibility p{3, arr};
            REQUIRE_THROWS_AS(Dice(6, p), std::invalid_argument);
        }

        SECTION("Copy constructor"){
            Dice d1(8, 3);
            Dice d2(d1);
            REQUIRE(d2.get_edges() == 8);
            REQUIRE(d2.get_value() == 3);
            REQUIRE(d2.get_possibilities().amount == 8);
        }

        SECTION("Move constructor"){
            Dice d1(8, 3);
            Dice d2(std::move(d1));
            REQUIRE(d2.get_edges() == 8);
            REQUIRE(d2.get_value() == 3);
            REQUIRE(d1.get_edges() == 6);
        }
    }

    SECTION("Dice setters"){
        Dice d(8, 1);
        SECTION("Set valid value"){
            d.set_value(4);
            REQUIRE(d.get_value() == 4);
        }

        SECTION("Set invalid value throws exception"){
            REQUIRE_THROWS_AS(d.set_value(0), std::invalid_argument);
            REQUIRE_THROWS_AS(d.set_value(14), std::invalid_argument);
        }

        SECTION("Set possibilities"){
            int arr[] = {5, 2, 6, 1, 1, 3, 4, 7};
            Possibility p{8, arr};
            d.set_possibilities(p);
            Possibility result = d.get_possibilities();
            REQUIRE(result.amount == 8);
            for (int i = 0; i < 8; i++) {
                REQUIRE(result.array[i] == p.array[i]);
            }
        }

        SECTION("Set mismatched possibilities throws exception"){
            int arr[] = {1, 2, 3};
            Possibility p{3, arr};
            REQUIRE_THROWS_AS(d.set_possibilities(p), std::invalid_argument);
        }
    }

    SECTION("Dice operations"){
        SECTION("Roll the dice"){
            Dice d(6, 1);
            int original_value, new_value;
            original_value = d.get_value();
            d.roll_the_dice();
            new_value = d.get_value();
            REQUIRE(new_value >= 1);
            REQUIRE(new_value <= 6);
        }

        SECTION("Generate random"){
            int arr[] = {1, 1, 1, 1, 1, 1};
            Possibility p{6, arr};
            int value = Dice::generate_random(6, p);
            REQUIRE(value >= 1);
            REQUIRE(value <= 6);
        }

        SECTION("Dice correctness check"){
            REQUIRE(Dice::dice_correct(6, 3) == true);
            REQUIRE(Dice::dice_correct(20, 1) == true);
            REQUIRE(Dice::dice_correct(20, 20) == true);
            REQUIRE(Dice::dice_correct(6, 0) == false);
            REQUIRE(Dice::dice_correct(6, 7) == false);
            REQUIRE(Dice::dice_correct(21, 1) == false);
            REQUIRE(Dice::dice_correct(0, 1) == false);
        }

        SECTION("Form ASCII art"){
            Dice d(6, 4);
            std::string art = d.form_ascii_art();
            REQUIRE(!art.empty());
            REQUIRE(art.find("4") != std::string::npos);
        }

        SECTION("Equality operator"){
            Dice d1(6, 3);
            Dice d2(6, 3);
            Dice d3(6, 4);
            Dice d4(3, 3);
            REQUIRE(d1 == d2);
            REQUIRE_FALSE(d1 == d3);
            REQUIRE(d1 == d4);
        }
    }

    SECTION("Dice operators"){
        SECTION("= operator"){
            Dice d1(8, 5);
            Dice d2(6, 1);
            d2 = d1;
            REQUIRE(d2.get_edges() == 8);
            REQUIRE(d2.get_value() == 5);
        }

        SECTION("Move = operator"){
            Dice d1(8, 5);
            Dice d2(6, 1);
            d2 = std::move(d1);
            REQUIRE(d2.get_edges() == 8);
            REQUIRE(d2.get_value() == 5);
            REQUIRE(d1.get_edges() == 6); 
        }

        SECTION("Output operator"){
            Dice d(6, 3);
            std::ostringstream os;
            os << d;
            std::string output = os.str();
            REQUIRE(output.find("3/6") != std::string::npos);
        }

        SECTION("Input operator"){
            std::istringstream is("7 3 1 1 1 1 1 1 1 "); 
            Dice d;
            is >> d;
            REQUIRE(d.get_edges() == 7);
            REQUIRE(d.get_value() == 3);
        }

        SECTION("Input operator with invalid data"){
            std::istringstream iss("6 9 1 1 1 1 1 1");
            Dice d;
            REQUIRE_THROWS_AS(iss >> d, std::invalid_argument);
        }
    }

    SECTION("Edge cases"){
        SECTION("Single edge dice"){
            Dice d(1, 1);
            REQUIRE(d.get_edges() == 1);
            REQUIRE(d.get_value() == 1);
            d.roll_the_dice();
            REQUIRE(d.get_value() == 1);
        }

        SECTION("Maximum edge dice"){
            Dice d(20, 10);
            REQUIRE(d.get_edges() == 20);
            REQUIRE(d.get_value() == 10);
        }
    }
}

TEST_CASE("DiceBag class testing"){
    SECTION("DiceBag constructors"){
        SECTION("Default constructor"){
            DiceBag db;
            REQUIRE(db.get_dice_amount() == 0);
        }

        SECTION("Constructor with amount"){
            DiceBag db(5);
            REQUIRE(db.get_dice_amount() == 5);
            for (int i = 0; i < 5; i++){
                REQUIRE(db[i].get_edges() == 6); 
            }
        }

        SECTION("Constructor with invalid amount throws exception"){
            REQUIRE_THROWS_AS(DiceBag(0), std::invalid_argument);
            REQUIRE_THROWS_AS(DiceBag(-5), std::invalid_argument);
        }

        SECTION("Constructor with values"){
            int values[] = {1, 2, 3, 4, 5};
            int* values_ptr = values;
            DiceBag db(5, values_ptr);
            REQUIRE(db.get_dice_amount() == 5);
            for (int i = 0; i < 5; i++){
                REQUIRE(db[i].get_value() == values[i]);
            }
        }

        SECTION("Copy constructor"){
            DiceBag db1(3);
            DiceBag db2(db1);
            REQUIRE(db2.get_dice_amount() == 3);
        }

        SECTION("Move constructor"){
            DiceBag db1(3);
            DiceBag db2(std::move(db1));
            REQUIRE(db2.get_dice_amount() == 3);
            REQUIRE(db1.get_dice_amount() == 0);
        }
    }

    SECTION("DiceBag operations"){
        SECTION("Get summarized score"){
            int values[] = {1, 2, 3, 4, 5};
            int* values_ptr = values;
            DiceBag db(5, values_ptr);
            REQUIRE(db.get_summarized_score() == 15);
        }

        SECTION("Check for value"){
            int values[] = {1, 2, 3, 4, 5};
            int* values_ptr = values;
            DiceBag db(5, values_ptr);
            REQUIRE(db.check_for_value(3) == true);
            REQUIRE(db.check_for_value(6) == false);
        }

        SECTION("Form ASCII art"){
            int values[] = {1, 2, 3};
            int* values_ptr = values;
            DiceBag db(3, values_ptr);
            std::string art = db.form_ascii_art();
            REQUIRE(!art.empty());
        }

        SECTION("Find first value enter"){
            int values[] = {1, 2, 3, 2, 1};
            int* values_ptr = values;
            DiceBag db(5, values_ptr);
            REQUIRE(db.find_first_value_enter(2) == 1);
            REQUIRE(db.find_first_value_enter(3) == 2);
            REQUIRE(db.find_first_value_enter(6) == -1);
        }
    }

    SECTION("DiceBag operators"){
        SECTION("Move = operator"){
            DiceBag db1(3);
            DiceBag db2;
            db2 = std::move(db1);
            REQUIRE(db2.get_dice_amount() == 3);
            REQUIRE(db1.get_dice_amount() == 0);
        }

        SECTION("Input operator"){
            std::istringstream is("2\n6 3 1 1 1 1 1 1\n6 4 1 1 1 1 1 1 ");
            DiceBag db;
            is >> db;
            REQUIRE(db.get_dice_amount() == 2);
            REQUIRE(db[0].get_value() == 3);
            REQUIRE(db[1].get_value() == 4);
        }

        SECTION("Output operator"){
            int values[] = {1, 2};
            int* values_ptr = values;
            DiceBag db(2, values_ptr);
            std::ostringstream os;
            os << db;
            std::string output = os.str();
            REQUIRE(output.find("Dices in the bag: 2") != std::string::npos);
        }

        SECTION("[] operator"){
            int values[] = {1, 2, 3};
            int* values_ptr = values;
            DiceBag db(3, values_ptr);
            REQUIRE(db[0].get_value() == 1);
            REQUIRE(db[1].get_value() == 2);
            REQUIRE(db[2].get_value() == 3);
        }

        SECTION("Const [] operator"){
            int values[] = {1, 2, 3};
            int* values_ptr = values;
            const DiceBag db(3, values_ptr);
            REQUIRE(db[0].get_value() == 1);
            REQUIRE(db[1].get_value() == 2);
            REQUIRE(db[2].get_value() == 3);
        }

        SECTION("[] operator out of range"){
            DiceBag db(3);
            REQUIRE_THROWS_AS(db[5], std::out_of_range);
        }

        SECTION("() operator - roll all"){
            int values[] = {1, 1, 1};
            int* values_ptr = values;
            DiceBag db(3, values_ptr);
            for (int i = 0; i < 3; i++){
                REQUIRE(db[i].get_value() == 1);
            }
            db();
            bool all_ones = true;
            for (int i = 0; i < 3; i++){
                if (db[i].get_value() != 1){
                    all_ones = false;
                    break;
                }
            }
            for (int i = 0; i < 3; i++){
                REQUIRE(db[i].get_value() >= 1);
                REQUIRE(db[i].get_value() <= 6);
            }
        }

        SECTION("Function call operator - roll specific"){
            int values[] = {1, 1, 1};
            int* values_ptr = values;
            DiceBag db(3, values_ptr);
            db(1);
            REQUIRE(db[0].get_value() == 1);
            REQUIRE(db[2].get_value() == 1);
            REQUIRE(db[1].get_value() >= 1);
            REQUIRE(db[1].get_value() <= 6);
        }

        SECTION("Add dice operator +="){
            DiceBag db(2);
            Dice new_dice(8, 5);
            int initial_amount = db.get_dice_amount();
            db += new_dice;
            REQUIRE(db.get_dice_amount() == initial_amount + 1);
            REQUIRE(db[db.get_dice_amount() - 1].get_edges() == 8);
            REQUIRE(db[db.get_dice_amount() - 1].get_value() == 5);
        }

        SECTION("Remove dice operator -="){
            int values[] = {1, 2, 1, 3, 1};
            int* values_ptr = values;
            DiceBag db(5, values_ptr);
            db -= 1;
            REQUIRE(db.get_dice_amount() == 2);
            REQUIRE(db[0].get_value() == 2);
            REQUIRE(db[1].get_value() == 3);
        }
    }

    SECTION("Edge cases"){
        SECTION("Empty bag operations"){
            DiceBag db;
            REQUIRE(db.get_summarized_score() == 0);
            REQUIRE(db.check_for_value(1) == false);
            REQUIRE(db.find_first_value_enter(1) == -1);
            REQUIRE_THROWS_AS(db[0], std::out_of_range);
        }

        SECTION("Single dice bag"){
            int values[] = {5};
            int* values_ptr = values;
            DiceBag db(1, values_ptr);
            REQUIRE(db.get_summarized_score() == 5);
            REQUIRE(db.check_for_value(5) == true);
            REQUIRE(db.find_first_value_enter(5) == 0);
            db -= 5;
            REQUIRE(db.get_dice_amount() == 0);
        }
    }

    SECTION("Randomized testing"){
        SECTION("Dice values always in valid range"){
            auto edges = GENERATE(take(10, random(1, 20)));
            auto value = GENERATE(take(10, random(1, 20)));
            if (value > edges || value < 1){
                REQUIRE_THROWS_AS(Dice(edges, value), std::invalid_argument);
            } else{
                Dice d(edges, value);
                REQUIRE(d.get_value() == value);
                REQUIRE(d.get_edges() == edges);
            }
        }

        SECTION("Summarized score calculation"){
            auto amount = GENERATE(take(5, random(1, 10)));
            DiceBag db(amount);
            int score = db.get_summarized_score();
            REQUIRE(score >= amount);
            REQUIRE(score <= amount * 6);
        }

        SECTION("Dice bag size operations"){
            auto initial_size = GENERATE(1, 3, 5, 10);
            DiceBag db(initial_size);
            REQUIRE(db.get_dice_amount() == initial_size);
            Dice new_dice(6, 3);
            db += new_dice;
            REQUIRE(db.get_dice_amount() == initial_size + 1);
        }
    }
}