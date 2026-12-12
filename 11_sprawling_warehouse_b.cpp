#include <charconv>
#include <limits>
#include <ranges>
#include <string_view>

#include "utils.hpp"

struct Instruction {
	int64_t other;
	int64_t req;
	bool greaterThan;
	bool sub;
};

int main() {
	std::string input = readFileContents("11_sprawling_warehouse.txt");
	std::vector<Instruction> instructions;
	splitLines(trim(input), [&](std::string_view ln) {
		Instruction instruction = { .other = 0, .req = std::numeric_limits<int64_t>::min(), .greaterThan = true, .sub = false };

		size_t i = 0;
		for(auto substr : std::views::split(ln, ' ')) {
			std::string_view token(substr.data(), substr.size());
			switch(i++) {
			case 2:
				if(token[0] != 'a') {
					instruction.sub = true;
					std::from_chars(token.data(), token.data() + token.size(), instruction.other);
				}
				break;
			case 4:
				if(token[0] != 'a') std::from_chars(token.data(), token.data() + token.size(), instruction.other);
				break;
			case 7:
				if(token[0] == '<') instruction.greaterThan = false;
				break;
			case 8: std::from_chars(token.data(), token.data() + token.size(), instruction.req); break;
			default: break;
			}
		}

		instructions.push_back(instruction);
	});

	std::vector<vec2> currentValues;
	std::vector<vec2> values{ vec2(2026, 2027) };

	while(!instructions.empty()) {
		Instruction& instruction = instructions.back();
		instructions.pop_back();
		std::cout << instructions.size() << " : " << values.size() << std::endl;

		for(vec2 range : values) {
			vec2 newRange = range;
			newRange.x -= instruction.other;
			newRange.y -= instruction.other;
			if(instruction.sub) {
				newRange.x = -newRange.x + 1;
				newRange.y = -newRange.y + 1;
				std::swap(newRange.x, newRange.y);
			}

			if(instruction.greaterThan) {
				vec2 noopRange = range;
				noopRange.y = std::min(noopRange.y, instruction.req + 1);
				newRange.x = std::max(newRange.x, instruction.req + 1);
				if(noopRange.y > noopRange.x) currentValues.push_back(noopRange);
				if(newRange.y > newRange.x) currentValues.push_back(newRange);
			} else {
				vec2 noopRange = range;
				noopRange.x = std::max(noopRange.x, instruction.req);
				newRange.y = std::min(newRange.y, instruction.req);
				if(noopRange.y > noopRange.x) currentValues.push_back(noopRange);
				if(newRange.y > newRange.x) currentValues.push_back(newRange);
			}
		}

		std::ranges::sort(currentValues);
		values.clear();

		for(size_t i = 0; i < currentValues.size();) {
			vec2 range = currentValues[i];
			for(size_t j = i; j < currentValues.size(); ++j) {
				vec2 other = currentValues[j];
				if(other.x <= range.y) {
					range.y = std::max(range.y, other.y);
					++i;
				} else {
					break;
				}
			}
			values.push_back(range);
		}

		currentValues.clear();
	}

	size_t size = 0;
	for(vec2 range : values) size += size_t(range.y - range.x);
	std::cout << size << std::endl;
}
