#include <algorithm>
#include <charconv>
#include <string_view>
#include <unordered_set>

#include "utils.hpp"

int64_t press(int64_t start, std::string_view instruction) {
	int64_t n = start;
	std::string num = std::to_string(start);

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
	num = std::to_string(n);
	if(num.size() > 4) return start;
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

	std::unordered_set<int64_t> numbers;
	std::vector<int64_t> newNumbers;
	numbers.emplace(0);

	while(true) {
		size_t n = numbers.size();
		newNumbers.clear();
		for(int64_t n : numbers)
			for(auto instruction : instructions)
				newNumbers.push_back(press(n, instruction));
		for(int64_t n : newNumbers) numbers.emplace(n);
		if(n == numbers.size()) break;
	}

	int64_t result = 0;
	for(int64_t n : numbers) result += n;
	std::cout << result << std::endl;
}
