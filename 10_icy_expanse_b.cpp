#include <algorithm>
#include <queue>
#include <unordered_map>
#include <unordered_set>

#include "utils.hpp"

constexpr vec2 directions[] = {
	vec2(-1, 0),
	vec2(+1, 0),
	vec2(0, -1),
	vec2(0, +1),
};

struct MapState {
	std::vector<vec2> robots;
	auto operator<=>(const MapState& other) const = default;
};

struct ScoredMapState {
	uint64_t score;
	uint64_t length;
	MapState state;
	int64_t operator<=>(const ScoredMapState& other) const noexcept { return int64_t(other.score) - int64_t(score); }
};

struct Map {
	std::vector<vec2> robots;
	std::vector<vec2> endpoints;
	std::vector<Grid<unsigned>> robotFloodMaps;
	Grid<char> grid;
};

namespace std {
	template<>
	struct hash<MapState> {
		size_t operator()(const MapState& m) const noexcept {
			size_t seed = 0;
			for(vec2 v : m.robots) seed ^= std::hash<vec2>{}(v) + 0x9E3779B97f4A7C55ull + (seed << 6) + (seed >> 2);
			return seed;
		}
	};
} // namespace std

uint64_t optimalPathLength(const MapState& state, const Map& map) {
	size_t len = 0;
	for(size_t i = 0; i < state.robots.size(); ++i) len = std::max(len, uint64_t(manhattan(state.robots[i], map.endpoints[i])));
	return len;
}

int main() {
	// Take input
	std::string input = readFileContents("10_icy_expanse.txt");
	std::vector<std::vector<std::string_view>> inputGrids(1);
	splitLines(input, [&](std::string_view ln) {
		if(ln.empty()) {
			inputGrids.emplace_back();
		} else {
			inputGrids.back().push_back(ln);
		}
	});
	inputGrids.pop_back();

	// Create maps
	std::vector<Map> maps;
	for(std::vector<std::string_view>& inputGrid : inputGrids) {
		Map map;
		map.grid = Grid<char>(inputGrid[0].size(), inputGrid.size(), '#');
		for(size_t y = 0; y < inputGrid.size(); ++y) {
			for(size_t x = 0; x < inputGrid[y].size(); ++x) {
				char c = inputGrid[y][x];
				map.grid.at(x, y) = c;
				if(c == '@') map.robots.emplace_back(x, y);
				if(c == 'S') map.endpoints.emplace_back(x, y);
			}
		}
		maps.emplace_back(std::move(map));
	}

	// ⭐ <-- look its a star
	uint64_t score = 1;
	for(const Map& map : maps) {
		MapState initialState{ .robots = map.robots };
		std::priority_queue<ScoredMapState> queue;
		std::unordered_map<MapState, uint64_t> gScore;
		queue.emplace(0, 0, initialState);
		gScore.emplace(initialState, 0);

		while(!queue.empty()) {
			ScoredMapState state = std::move(queue.top());
			queue.pop();

			if(std::ranges::all_of(state.state.robots, [&](vec2 v) { return map.grid.get(v) == 'S'; })) {
				score *= state.length;
				std::cout << "path found: " << state.length << std::endl;
				break;
			}

			for(vec2 direction : directions) {
				ScoredMapState newState = state;
				++newState.length;

				for(vec2& robot : newState.state.robots)
					if(map.grid.get(robot + direction) != '#') robot += direction;

				auto it = gScore.find(newState.state);
				if(it == gScore.end() || newState.length < it->second) {
					gScore.emplace(newState.state, newState.length);
					newState.score = newState.length + optimalPathLength(newState.state, map);
					queue.emplace(std::move(newState));
				}
			}
		}
	}

	std::cout << score << std::endl;
}
