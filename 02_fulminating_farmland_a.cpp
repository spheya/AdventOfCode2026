#include "utils.hpp"

int main() {
	constexpr char cols[] = "roygbv";
	std::cout << std::ranges::fold_left(trim(readFileContents("02_fulminating_farmland.txt")), 0, [&](size_t pos, char c) {
		return pos + (std::ranges::find(cols, c) - cols - pos % 6 + 11) % 6 + 1;
	}) << std::endl;
}
