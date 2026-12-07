#include <charconv>
#include <ranges>
#include <string_view>

#include "utils.hpp"

vec2 readCoordinate(std::string_view str) {
	vec2 vec;
	size_t comma = str.find(',');
	bool plusSignX = *str.data() == '+';
	bool plusSignY = *(str.data() + comma + 1) == '+';
	std::from_chars(str.data() + (plusSignX ? 1 : 0), str.data() + comma, vec.x);
	std::from_chars(str.data() + comma + 1 + (plusSignY ? 1 : 0), str.data() + str.size(), vec.y);
	return vec;
}

int main() {
	std::string input = readFileContents("07_lava_flows.txt");
	std::vector<std::vector<std::string>> instructions;
	splitLines(trim(input), [&](std::string_view ln) {
		if(ln.empty()) return;
		instructions.emplace_back();
		for(auto subrange : std::ranges::views::split(ln, ' ')) instructions.back().emplace_back(std::string(subrange.begin(), subrange.end()));
	});
	std::unordered_map<std::string, vec2> locations;

	while(!locations.contains("SHOVEL")) {
		for(const std::vector<std::string>& instruction : instructions) {
			const std::string& target = instruction[0];
			if(instruction[2].starts_with('a')) {
				// at
				locations[target] = readCoordinate(instruction[3]);
			} else if(instruction[2].starts_with('b')) {
				// between
				auto a = locations.find(instruction[3]);
				auto b = locations.find(instruction[5]);
				if(a != locations.end() && b != locations.end()) locations[target] = (a->second + b->second) / 2;
			} else {
				// from
				const std::string& other = instruction.back();
				auto it = locations.find(other);
				if(it != locations.end())
					locations[target] = readCoordinate(instruction[2]) + it->second;
			}
		}
	}

	std::cout << locations["SHOVEL"].x << "," << locations["SHOVEL"].y;
}
