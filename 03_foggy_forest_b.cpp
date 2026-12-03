#include "utils.hpp"

int main() {
	std::string input = readFileContents("03_foggy_forest.txt");
	std::vector<std::string_view> grid = splitLines(trim(input));
	const int size = grid.size();

	size_t count = 0;
	for(int y = 0; y < size - 1; ++y)
		for(int x = 0; x < size - 1; ++x)
			for(int i = 0; i < std::min(int(size) - y, x + 1); ++i)
				for(int j = 1; j < std::min(int(size) - x, int(size) - y - i); ++j)
					if(grid[y][x] == '#' && grid[y + i][x + j] == '#' && grid[y + j][x - i] == '#' && grid[y + j + i][x - i + j] == '#') ++count;

	std::cout << count << std::endl;
}
