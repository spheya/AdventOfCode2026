#include "utils.hpp"

int main() {
	constexpr char cols[] = "roygbv";
	constexpr char sorted[] = "rvbgyo";

	std::string input = readFileContents("02_fulminating_farmland.txt");
	std::ranges::sort(input, [&](char a, char b) { return std::ranges::find(sorted, a) < std::ranges::find(sorted, b); });

	size_t pos = 0;
	for(char c : trim(input)) {
		int delta = (std::ranges::find(cols, c) - cols) - (pos % 6);
		if(delta <= 0) delta += 6;
		pos += delta;
	}

	std::cout << pos << std::endl;
}
