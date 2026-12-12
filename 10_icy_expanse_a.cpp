#include <algorithm>
#include <format>
#include <limits>
#include <queue>
#include <ranges>
#include <set>
#include <unordered_set>

#include "utils.hpp"

constexpr unsigned wall = std::numeric_limits<unsigned>::max();
constexpr unsigned unprocessed = std::numeric_limits<unsigned>::max() - 1;
constexpr vec2 directions[] = {
	vec2(-1, 0),
	vec2(+1, 0),
	vec2(0, -1),
	vec2(0, +1),
};

struct Map {
	std::vector<vec2> robots;
	std::vector<vec2> endpoints;
	std::vector<Grid<unsigned>> robotFloodMaps;
	Grid<char> grid;
};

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

	// Run floodfill on the maps
	for(Map& map : maps) {
		for(vec2 robot : map.robots) {
			Grid<unsigned> floodMap(map.grid.width(), map.grid.height(), wall);
			for(size_t y = 0; y < map.grid.height(); ++y)
				for(size_t x = 0; x < map.grid.width(); ++x) floodMap.at(x, y) = map.grid.at(x, y) == '#' ? wall : unprocessed;

			std::queue<vec2> queue;
			std::set<vec2> enqueued;
			queue.push(robot);
			enqueued.emplace(robot);
			floodMap.at(robot) = 0;

			while(!queue.empty()) {
				vec2 pos = queue.front();
				queue.pop();
				unsigned value = floodMap.at(pos);
				for(auto direction : directions) {
					vec2 newPos = pos + direction;
					if(floodMap.get(newPos) == unprocessed && !enqueued.contains(newPos)) {
						queue.push(newPos);
						enqueued.emplace(newPos);
						floodMap.at(newPos) = value + 1;
					}
				}
			}

			map.robotFloodMaps.emplace_back(std::move(floodMap));
		}
	}

	// Calculate optimal instructions
	uint64_t score = 1;
	for(const Map& map : maps) {
		std::vector<std::pair<size_t, size_t>> robots;
		for(size_t robot = 0; robot < map.robots.size(); ++robot)
			for(size_t endpoint = 0; endpoint < map.endpoints.size(); ++endpoint) robots.emplace_back(robot, endpoint);

        std::unordered_set<size_t> usedRobots;
        std::unordered_set<size_t> usedEndpoints;

		std::ranges::sort(
		    robots,
		    [&](std::pair<size_t, size_t> a, std::pair<size_t, size_t> b) {
			    unsigned dA = map.robotFloodMaps[a.first].get(map.endpoints[a.second]);
			    unsigned dB = map.robotFloodMaps[a.first].get(map.endpoints[b.second]);
			    return dA < dB;
		    }
		);

        score *= std::ranges::fold_left(robots, 0u, [&](uint64_t instructions, std::pair<size_t, size_t> combi){
            if(usedRobots.contains(combi.first) || usedEndpoints.contains(combi.second)) return instructions;
            usedRobots.emplace(combi.first);
            usedEndpoints.emplace(combi.second);
            return instructions + uint64_t(map.robotFloodMaps[combi.first].get(map.endpoints[combi.second]));
        });
	}
	std::cout << score;
}
