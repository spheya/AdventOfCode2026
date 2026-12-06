#include <algorithm>
#include <charconv>
#include <ranges>
#include <unordered_set>
#include <vector>

#include "utils.hpp"

int distance(int from, int to, const std::vector<std::vector<int>>& connections) {
	if(from == to) return 0;

	std::unordered_set<int> visited{ from };
	std::vector<int> a{ from };
	std::vector<int> b;

	return [&]() {
		for(int i = 0;; ++i) {
			for(int node : a) {
				for(int connection : connections[node]) {
					if(connection == to) return i + 1;
					if(visited.emplace(connection).second) b.push_back(connection);
				}
			}
			std::swap(a, b);
			b.clear();
		}
	}();
}

std::vector<vec2> findPosition(std::span<const vec2> p, std::span<const int> d) {
	std::vector<vec2> result;
	for(int64_t x = p[0].x - d[0] - 1; x <= p[0].x + d[0] + 1; ++x) {
		for(int64_t y = p[0].y - d[0] - 1; y <= p[0].y + d[0] + 1; ++y) {
			if([&]() {
				   for(size_t i = 0; i < p.size(); ++i)
					   if(manhattan(vec2(x, y), p[i]) != d[i]) return false;
				   return true;
			   }())
				result.push_back(vec2(x, y));
		}
	}
	return result;
}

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

	int pointIds[] = { 1, 2, 3 };
	vec2 points[] = {
		{ 47, 30 },
        { 29, 59 },
        { 56, 35 }
	};

	std::vector<int> corners;
	int size = 0;
	for(int i = 0; i < connections.size(); ++i) {
		if(connections[i].size() == 2) corners.push_back(i);
		if(!connections[i].empty()) ++size;
	}
	int width = int(sqrt(size));

	std::vector<vec2> possibleCornerPositions[4];
	std::vector<int> cornerDistances[4];
	for(int i = 0; i < 4; ++i) {
		for(int j = 0; j < 3; ++j) cornerDistances[i].push_back(distance(pointIds[j], corners[i], connections));
		possibleCornerPositions[i] = findPosition(points, cornerDistances[i]);
	}

	vec2 cornerPositions[4];
	for(vec2 a : possibleCornerPositions[0]) {
		for(vec2 b : possibleCornerPositions[1]) {
			for(vec2 c : possibleCornerPositions[2]) {
				for(vec2 d : possibleCornerPositions[3]) {
					vec2 min = vec2(std::min({ a.x, b.x, c.x, d.x }), std::min({ a.y, b.y, c.y, d.y }));
					vec2 max = vec2(std::max({ a.x, b.x, c.x, d.x }), std::max({ a.y, b.y, c.y, d.y }));
					vec2 delta = max - min;
					if(delta.x != width - 1) continue;
					if(delta.y != width - 1) continue;
					if(!((a.x == min.x || a.x == max.x) && (a.y == min.y || a.y == max.y))) continue;
					if(!((b.x == min.x || b.x == max.x) && (b.y == min.y || b.y == max.y))) continue;
					if(!((c.x == min.x || c.x == max.x) && (c.y == min.y || c.y == max.y))) continue;
					if(!((d.x == min.x || d.x == max.x) && (d.y == min.y || d.y == max.y))) continue;
					cornerPositions[0] = a;
					cornerPositions[1] = b;
					cornerPositions[2] = c;
					cornerPositions[3] = d;
				}
			}
		}
	}

	std::vector<int> d;
	for(int i = 0; i < 4; ++i) d.push_back(distance(corners[i], 2026, connections));
	vec2 p = findPosition(cornerPositions, d).front();
	std::cout << p.x << "," << p.y << std::endl;

	return 0;
}
