#include "utils.hpp"

int main() {
	std::string input = readFileContents("03_foggy_forest.txt");
	std::vector<std::string_view> lines = splitLines(trim(input));

	size_t count = 0;
	for(int y = 0; y < lines.size() - 1; ++y)
		for(int x = 0; x < lines[y].size() - 1; ++x)
			for(int i = 1; i + y < lines.size() && i + x < lines.size(); ++i)
				if(lines[y][x] == '#' && lines[y][x + i] == '#' && lines[y + i][x + i] == '#' && lines[y + i][x] == '#') ++count;

	std::cout << count;
}
