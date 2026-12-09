#include <algorithm>
#include <bit>
#include <string_view>
#include <utility>

#include "utils.hpp"

constexpr static char lut[] = "#``-`F7``LJ`|``.";
constexpr static uint8_t stateLut[] = { 3, 5, 6, 9, 10, 12 };

static vec2 advance(vec2 pos, size_t w) {
	++pos.x;
	if(pos.x == w) {
		pos.x = 0;
		++pos.y;
	}
	return pos;
}

static void fillGrid(Grid<uint8_t>& grid) {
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
}

static std::pair<vec2, vec2> getDirection(uint8_t tile) {
	auto dir = [](int idx) {
		switch(idx) {
		case 0: return vec2(+1, 0);
		case 1: return vec2(-1, 0);
		case 2: return vec2(0, +1);
		case 3: return vec2(0, -1);
		default: return vec2{};
		}
	};
	return std::make_pair(dir(std::countr_zero(tile)), dir(std::bit_width(tile) - 1));
}

static size_t enclosedLoops(Grid<uint8_t> grid) {
	size_t loops = 0;
	for(int y = 0; y < grid.height(); ++y) {
		for(int x = 0; x < grid.width(); ++x) {
			uint8_t tile = grid.at(x, y);
			if(std::popcount(grid.at(x, y)) == 2) {
				vec2 start = vec2(x, y);
				vec2 dir = {};
				vec2 it = start;

				do {
					auto tileDir = getDirection(grid.at(it));
					if(tileDir.first == dir * -1) std::swap(tileDir.first, tileDir.second);
					grid.at(it) = 0;
					it += tileDir.first;
					dir = tileDir.first;
				} while(it != start && std::popcount(grid.at(it)) == 2);
				if(it == start) ++loops;
			}
		}
	}
	return loops;
}

static bool backtracking(Grid<uint8_t>& grid, vec2 pos = {}) {
	if(pos.y == grid.height()) return enclosedLoops(grid) == 1;

	uint8_t state = grid.at(pos);
	if(state == 0 || std::popcount(state) == 2) {
		do {
			pos = advance(pos, grid.width());
			state = grid.get(pos);
		} while(pos.y != grid.height() && (state == 0 || std::popcount(state) == 2));
		return backtracking(grid, pos);
	}

	size_t loops = enclosedLoops(grid);
	if(loops > 0) return false;

	uint8_t forced;
	if(std::popcount(grid.get(pos.x, pos.y - 1)) == 2) forced |= 0b1000;
	if(std::popcount(grid.get(pos.x, pos.y + 1)) == 2) forced |= 0b0100;
	if(std::popcount(grid.get(pos.x - 1, pos.y)) == 2) forced |= 0b0010;
	if(std::popcount(grid.get(pos.x + 1, pos.y)) == 2) forced |= 0b0001;
	forced &= state;

	for(uint8_t newState : stateLut) {
		if((newState & state) != newState) continue;
		if((newState & forced) != forced) continue;
		char stateChar = lut[newState];
		Grid<uint8_t> copy = grid;
		copy.at(pos) = newState;
		fillGrid(copy);

		if(backtracking(copy, advance(pos, grid.width()))) {
			grid = copy;
			return true;
		}
	}
	return false;
}

int main() {
	std::string input = readFileContents("09_peaceful_parlor.txt");
	std::vector<std::string_view> lines = splitLines(trim(input));
	Grid<uint8_t> grid(lines[0].size(), lines.size(), 0);
	size_t i = 0;
	for(std::string_view line : lines)
		for(char c : line) grid.data()[i++] = std::string_view(lut).find(c);

	fillGrid(grid);

	grid.asciiMap(lut).print();
	std::cout << std::endl;

	std::cout << (backtracking(grid) ? "success" : "failed") << std::endl;

	grid.asciiMap(lut).print();
	std::cout << std::endl;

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

	std::cout << time << std::endl;
}
