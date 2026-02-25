//
// Created by Matt Insley on 12/10/24.
//

#include <vector>
#include <sstream>
#include <set>

#include "../../lib/doctest.h"

#include "../HoofIt.h"
#include "../../util/TestHelper.h"

namespace HoofIt::Test {
    HoofIt::Map parse(const std::string &inputStr) {
        HoofIt::Map result;

        std::istringstream iss(inputStr);
        std::string line;
        while (std::getline(iss, line)) {
            if(line.empty()) continue;
            auto row = std::vector<int>();
            for (char c : line) {
                row.push_back(c == '.' ? -1 : std::stoi(&c));
            }
            result.terrain.push_back(row);
        }
        result.height = result.terrain.size();
        result.width = result.terrain[0].size();
        return result;
    }

    TEST_SUITE("10_HoofIt") {
        TEST_CASE("Parsing") {
            const std::string filename = "hoof_it_example1.txt";
            const std::string inputStr = TestHelper::readFileToString(filename);
            auto map = parse(inputStr);
            auto expected = HoofIt::Map{
                .height = 7,
                .width = 7,
                .terrain = {
                    {-1, -1, -1,  0, -1, -1, -1},
                    {-1, -1, -1,  1, -1, -1, -1},
                    {-1, -1, -1,  2, -1, -1, -1},
                    { 6,  5,  4,  3,  4,  5,  6},
                    { 7, -1, -1, -1, -1, -1,  7},
                    { 8, -1, -1, -1, -1, -1,  8},
                    { 9, -1, -1, -1, -1, -1,  9}
                }
            };
            CHECK(map.height == expected.height);
            CHECK(map.width == expected.width);
            CHECK(map.terrain == expected.terrain);
        }
        TEST_CASE("Example_01") {
            const std::string filename = "hoof_it_example1.txt";
            const std::string inputStr = TestHelper::readFileToString(filename);
            auto input = parse(inputStr);
            auto soln = solve1(input);
            CHECK(soln == 2);
        }
        TEST_CASE("Example_02") {
            const std::string filename = "hoof_it_example2.txt";
            const std::string inputStr = TestHelper::readFileToString(filename);
            auto input = parse(inputStr);
            auto soln = solve1(input);
            CHECK(soln == 4);
        }
        TEST_CASE("Example_03") {
            const std::string filename = "hoof_it_example3.txt";
            const std::string inputStr = TestHelper::readFileToString(filename);
            auto input = parse(inputStr);
            auto soln = solve1(input);
            CHECK(soln == 3);
        }
        TEST_CASE("Example_04") {
            const std::string filename = "hoof_it_example4.txt";
            const std::string inputStr = TestHelper::readFileToString(filename);
            auto input = parse(inputStr);
            auto soln = solve1(input);
            CHECK(soln == 36);
        }
    }
}

