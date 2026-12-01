#include <charconv>
#include <unordered_map>

#include "utils.hpp"

int main() {
	std::string input = readFileContents("01_dusty_shed.txt");

	std::unordered_map<int, int> occurances;
	splitLines(input, [&](std::string_view ln) {
		if(ln.empty()) return;
		int num;
		std::from_chars(ln.data(), ln.data() + ln.size(), num);
		++occurances[num];
	});

	std::vector<std::pair<int, int>> sorted;
	for(auto& pair : occurances) sorted.push_back(pair);
	std::ranges::sort(sorted, [](const auto& a, const auto& b) { return a.second > b.second; });

	std::cout << sorted[0].first * sorted[1].first * sorted[2].first << std::endl;
}
