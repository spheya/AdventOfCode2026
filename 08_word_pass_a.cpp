#include <charconv>
#include <ranges>
#include <sstream>
#include <string_view>

#include "utils.hpp"

int main() {
	std::string input = readFileContents("08_word_pass.txt");
	std::string seed;
	size_t start;
	size_t length;

	std::vector<std::string_view> lines = splitLines(input);
	seed = lines[0].substr(lines[0].find(' ') + 1);
	std::from_chars(lines[1].data() + lines[1].find_last_of(' ') + 1, lines[1].data() + lines[1].size(), start);
	std::from_chars(lines[2].data() + lines[2].find_last_of(' ') + 1, lines[2].data() + lines[2].size(), length);

	std::stringstream str;
	str << seed;

	for(size_t step = 0;; ++step) {
		std::string_view buffer = str.view();
		if(buffer.size() > start + length) {
			std::cout << std::string(buffer.substr(start - 1, length));
			return 0;
		}

		std::string section = std::string(buffer.substr(step, step + 1));
		for(char c : section | std::views::reverse) str << c;
	}
}
