#include <charconv>
#include <cmath>
#include <string_view>

#include "utils.hpp"

char charAt(std::string_view seed, size_t idx) {
	if(idx < seed.size()) return seed[idx];
	size_t triangle = idx - seed.size();
	size_t n = 2 + (size_t(std::sqrt(8 * triangle + 1)) - 1) / 2;
	return charAt(seed, (n * (n + 1)) / 2 - triangle - 3);
}

int main() {
	std::string input = readFileContents("08_word_pass.txt");
	
	std::vector<std::string_view> lines = splitLines(input);
	std::string_view seed = lines[0].substr(lines[0].find(' ') + 1);
	size_t start;
	size_t length;
	std::from_chars(lines[1].data() + lines[1].find_last_of(' ') + 1, lines[1].data() + lines[1].size(), start);
	std::from_chars(lines[2].data() + lines[2].find_last_of(' ') + 1, lines[2].data() + lines[2].size(), length);
	start += 100000000000000;

	for(size_t i = start; i < start + length; ++i) std::cout << charAt(seed, i - 1);
	std::cout << std::endl;
}
