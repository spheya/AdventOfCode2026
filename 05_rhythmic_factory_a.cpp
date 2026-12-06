#include <algorithm>
#include <charconv>
#include <string_view>
#include <unordered_set>

#include "utils.hpp"

int64_t run(std::span<const std::string_view> instructions) {
	std::string num = "0";
	int64_t n = 0;

	for(std::string_view instruction : instructions) {
		bool processed = false;
		if(instruction[0] == '*') {
			n *= instruction[1] - '0';
			num = std::to_string(n);
		} else if(instruction[0] == '/') {
			n /= instruction[1] - '0';
			num = std::to_string(n);
		} else if(instruction[0] == 'o') {
			num = std::vformat("{:o}", std::make_format_args(n));
		} else if(instruction[0] == 'b') {
			num.pop_back();
		} else if(instruction.contains('-')) {
			char a = instruction[0];
			char b = instruction[3];
			for(char& c : num)
				if(c == a) c = b;
		} else {
			num += instruction;
		}

		std::from_chars(num.data(), num.data() + num.size(), n);
		num = std::format("{}", n);
	}

	return n;
}

int main() {
	std::string input = readFileContents("05_rhythmic_factory.txt");
	std::vector<std::string_view> instructions;

	for(const auto subrange : std::views::split(input, '[')) {
		std::string_view instruction(subrange.begin(), subrange.end());
		if(trim(instruction).empty()) continue;
		instruction = instruction.substr(0, instruction.find(']'));
		instructions.push_back(instruction);
	}

	size_t s = instructions.size();
	for(size_t i = 0; i < s; ++i) {
		instructions.push_back(instructions[i]);
		instructions.push_back(instructions[i]);
	}

	std::unordered_set<int64_t> numbers;
	std::ranges::sort(instructions);
	do {
		numbers.emplace(run(std::span<std::string_view>(instructions.begin(), 1)));
		numbers.emplace(run(std::span<std::string_view>(instructions.begin(), 2)));
		numbers.emplace(run(std::span<std::string_view>(instructions.begin(), 3)));
        std::reverse(instructions.begin() + 3, instructions.end());
	} while(std::next_permutation(instructions.begin(), instructions.end()));

	int64_t result = 0;
	for(int64_t n : numbers) result += n;
	std::cout << result << std::endl;
}
