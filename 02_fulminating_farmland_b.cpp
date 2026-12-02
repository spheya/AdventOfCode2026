#include "utils.hpp"

int main() {
	std::cout << trim(readFileContents("02_fulminating_farmland.txt")).size() * 6 - 5 << std::endl;
}
