#include <bit>
#include <string_view>

#include "utils.hpp"

int main() {
	constexpr char lut[] = "#``-`F7``LJ`|``.";

	std::string input = readFileContents("09_peaceful_parlor.txt");
	std::vector<std::string_view> lines = splitLines(trim(input));
	Grid<uint8_t> grid(lines[0].size(), lines.size(), 0);
	size_t i = 0;
	for(std::string_view line : lines)
		for(char c : line) grid.data()[i++] = std::string_view(lut).find(c);

	bool changes = true;
	while(changes) {
		changes = false;
		for(int y = 0; y < grid.height(); ++y) {
			for(int x = 0; x < grid.width(); ++x) {
				if(std::popcount(grid.at(x, y)) == 2) continue;

				uint8_t possible = 0;
				possible |= (grid.get(x, y - 1) & 0b0100) << 1;
				possible |= (grid.get(x, y + 1) & 0b1000) >> 1;
				possible |= (grid.get(x - 1, y) & 0b0001) << 1;
				possible |= (grid.get(x + 1, y) & 0b0010) >> 1;

				if(std::popcount(possible) > 2) {
					uint8_t forced = 0;
					if(std::popcount(grid.get(x, y - 1)) == 2) forced |= 0b1000;
					if(std::popcount(grid.get(x, y + 1)) == 2) forced |= 0b0100;
					if(std::popcount(grid.get(x - 1, y)) == 2) forced |= 0b0010;
					if(std::popcount(grid.get(x + 1, y)) == 2) forced |= 0b0001;
                    forced &= possible;
					if(std::popcount(forced) == 2) possible = forced;
				}

				possible &= grid.at(x, y);
				if(possible != grid.at(x, y)) {
					grid.at(x, y) = possible;
					changes = true;
				}
			}
		}
	}

    uint64_t time = 0;
	for(int y = 0; y < grid.height(); ++y) {
		for(int x = 0; x < grid.width(); ++x) {
			char c = lut[grid.at(x, y)];

            uint64_t cost = 1;
            cost += y;
            cost += 1000 * x;

			switch(c) {
			case '|': time = time + cost * 2; break;
			case '-': time = time + cost * 3; break;
			case 'F': time = time + cost * 5; break;
			case '7': time = time + cost * 7; break;
			case 'L': time = time + cost * 11; break;
			case 'J': time = time + cost * 13; break;
            default: break;
			}
		}
	}

    grid.asciiMap(lut).print();
    std::cout << time << std::endl;
}
