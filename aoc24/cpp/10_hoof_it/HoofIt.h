//
// Created by Matt Insley on 12/10/24.
//

#ifndef AOC24_HOOFIT_H
#define AOC24_HOOFIT_H

#include <vector>
#include <set>

namespace HoofIt {
    struct Coord {
        int x;
        int y;
    };

    bool compareCoord(const Coord &a, const Coord &b)
    {
        return a.x == b.x && a.y == b.y;
    }

    using CoordSet = std::set<Coord, bool(*)(const Coord&, const Coord&)>;

    struct Map {
        size_t height = 0;
        size_t width = 0;
        std::vector<std::vector<int>> terrain;
    };

    CoordSet searchPaths(const Map &input, const int x, const int y);
    int solve1(const Map &input);
    int solve2(const Map &input);
}
#endif //AOC24_HOOFIT_H
