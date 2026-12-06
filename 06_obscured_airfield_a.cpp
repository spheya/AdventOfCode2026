#include <algorithm>
#include <charconv>
#include <ranges>
#include <unordered_set>
#include <vector>

#include "utils.hpp"

int main() {
	std::string input = readFileContents("06_obscured_airfield.txt");
	std::vector<std::vector<int>> connections;

	splitLines(input, [&](std::string_view ln) {
		if(ln.empty()) return;
		size_t idxEnd = ln.find('-');

		int idx;
		std::from_chars(ln.data(), ln.data() + idxEnd, idx);
		if(idx >= connections.size()) connections.resize(idx + 1);
		for(const auto subrange : std::views::split(ln.substr(idxEnd + 1), ',')) {
			int c;
			std::from_chars(subrange.data(), subrange.data() + subrange.size(), c);
			connections[idx].push_back(c);
			if(c >= connections.size()) connections.resize(c + 1);
			connections[c].push_back(idx);
		}
	});

	std::vector<int> corners;
	int size;
	for(int i = 0; i < connections.size(); ++i) {
		if(connections[i].size() == 2) corners.push_back(i);
		if(!connections[i].empty()) ++size;
	}
	int width = int(sqrt(size));

	std::vector<std::vector<int>> reachable;
	for(int start : corners) {
		std::unordered_set<int> visited{ start };
		std::vector<int> a{ start };
		std::vector<int> b;

		for(int i = 0; i < width - 1; ++i) {
			for(int node : a) {
				for(int connection : connections[node]) {
					if(visited.emplace(connection).second) b.push_back(connection);
				}
			}
			std::swap(a, b);
		}
		reachable.emplace_back(std::move(a));
	}

	for(int i : reachable[0]) {
		bool center = true;
		[&]() {
			for(auto& vec : reachable)
				if(!std::ranges::contains(vec, i)) return;
			std::cout << i << std::endl;
		}();
	}
	return 0;
}
