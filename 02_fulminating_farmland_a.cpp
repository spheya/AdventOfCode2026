#include "utils.hpp"

int main() {
	constexpr char cols[] = "roygbv";

	std::string input = readFileContents("02_fulminating_farmland.txt");
	size_t pos = 0;
	for(char c : trim(input)) {
		int delta = (std::ranges::find(cols, c) - cols) - (pos % 6);
		if(delta <= 0) delta += 6;
		pos += delta;
	}

	std::cout << pos << std::endl;
}
