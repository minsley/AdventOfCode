//
// Created by Matt Insley on 12/10/24.
//

#include "HoofIt.h"

int HoofIt::solve1(const Map &input) {
    int sum = 0;
    for (int y=0; y<input.height; ++y) {
        for (int x=0; x<input.width; ++x) {
            if (input.terrain[y][x] == 0) {
                auto ends = searchPaths(input, x, y);
                sum += ends.size();
            }
        }
    }
    return sum;
}

HoofIt::CoordSet searchPaths(const HoofIt::Map &input, const int x, const int y) {
    auto result = HoofIt::CoordSet();
    auto val = input.terrain[y][x];
    if (val == -1) {
        return result;
    }
    if (val == 9) {
        result.insert(HoofIt::Coord{x, y});
        return result;
    }

    // check up
    if(y > 0 && input.terrain[y-1][x] == val+1) {
        result.merge(HoofIt::searchPaths(input, x, y-1));
    }

    // check down
    if(y < input.height-1 && input.terrain[y+1][x] == val+1) {
        result.merge(HoofIt::searchPaths(input, x, y+1));
    }

    // check left
    if(x > 0 && input.terrain[y][x-1] == val+1) {
        result.merge(HoofIt::searchPaths(input, x-1, y));
    }

    // check right
    if(x < input.width-1 && input.terrain[y][x+1] == val+1) {
        result.merge(HoofIt::searchPaths(input, x+1, y));
    }

    return result;
}