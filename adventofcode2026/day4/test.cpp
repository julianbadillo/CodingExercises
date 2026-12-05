#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../doctest.h"
#include "day1.h"   // or the functions moved out of part1.cpp

TEST_CASE("shortest_repeat_seq") {
    CHECK(shortest_repeat_seq(std::vector<char> {'a', 'b', 'a', 'b'}, 2) == 2);
    CHECK(shortest_repeat_seq(std::vector<char> {'a', 'b', 'b', 'a'}, 2) == 3);
    CHECK(shortest_repeat_seq(std::vector<char> {'a', 'a', 'b', 'a'}, 2) == 3);
}

TEST_CASE("all_sequences") {
    CHECK(all_sequences("rgbrgbrgbr") == 3);
    CHECK(all_sequences("?rv") == 2);
    CHECK(all_sequences("o??v???y") == 5);
    CHECK(all_sequences("??bg?v??") == 4);
    CHECK(all_sequences("??b?????") == 1);
    CHECK(all_sequences("???") == 1);
    CHECK(all_sequences("rv") == 2);
}

TEST_CASE("next_iteration") {
    std::vector<int> ite {0, 0, 0};
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{1, 0, 0});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{0, 1, 0});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{1, 1, 0});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{0, 0, 1});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{1, 0, 1});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{0, 1, 1});
    CHECK(next_iteration(ite, 2));
    CHECK(ite == std::vector<int>{1, 1, 1});
    CHECK(!next_iteration(ite, 2));
}
TEST_CASE("shortest_repeat_seq_question") {

        CHECK(shortest_repeat_seq_question("a?b?") == 3);
        CHECK(shortest_repeat_seq_question("o??v???y") == 5);
        CHECK(shortest_repeat_seq_question("rgbrgbrgbr") == 3);
        CHECK(shortest_repeat_seq_question("?rv") == 2);
        CHECK(shortest_repeat_seq_question("o??v???y") == 5);
        CHECK(shortest_repeat_seq_question("??bg?v??") == 4);
        CHECK(shortest_repeat_seq_question("??b?????") == 1);
        CHECK(shortest_repeat_seq_question("???") == 1);
        CHECK(shortest_repeat_seq_question("rv") == 2);
    }
