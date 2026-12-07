#include <charconv>
#include <ranges>
#include <string_view>
#include <unordered_set>

#include "utils.hpp"

fvec2 readCoordinate(std::string_view str) {
	vec2 vec;
	size_t comma = str.find(',');
	bool plusSignX = *str.data() == '+';
	bool plusSignY = *(str.data() + comma + 1) == '+';
	std::from_chars(str.data() + (plusSignX ? 1 : 0), str.data() + comma, vec.x);
	std::from_chars(str.data() + comma + 1 + (plusSignY ? 1 : 0), str.data() + str.size(), vec.y);
	return fvec2(vec.x, vec.y);
}

struct Equation {
	std::vector<std::pair<std::string, double>> coefficients;
	fvec2 result;
};

int main() {
	std::string input = readFileContents("07_lava_flows.txt");
	std::vector<std::vector<std::string>> instructions;
	splitLines(trim(input), [&](std::string_view ln) {
		if(ln.empty()) return;
		instructions.emplace_back();
		for(auto subrange : std::ranges::views::split(ln, ' ')) instructions.back().emplace_back(std::string(subrange.begin(), subrange.end()));
	});

	std::unordered_set<std::string> identifiers;
	std::vector<Equation> equations;
	for(const std::vector<std::string>& instruction : instructions) {
		const std::string& target = instruction[0];
		if(instruction[2].starts_with('a')) {
			// at
			identifiers.emplace(instruction[0]);
			equations.push_back({ .coefficients = { { instruction[0], 1.0 } }, .result = readCoordinate(instruction[3]) });
		} else if(instruction[2].starts_with('b')) {
			// between
			identifiers.emplace(instruction[0]);
			identifiers.emplace(instruction[3]);
			identifiers.emplace(instruction[5]);
			equations.push_back(
			    {
			        .coefficients = { { instruction[0], -1.0 }, { instruction[3], 0.5 }, { instruction[5], 0.5 } },
                      .result = fvec2(0.0, 0.0)
            }
			);
		} else {
			// from
			identifiers.emplace(instruction[0]);
			identifiers.emplace(instruction[4]);
			equations.push_back(
			    {
			        .coefficients = { { instruction[0], 1.0 }, { instruction[4], -1.0 } },
                      .result = readCoordinate(instruction[2])
            }
			);
		}
	}

	Grid<double> matrix(identifiers.size(), equations.size());
	std::vector<double> x(equations.size());
	std::vector<double> y(equations.size());
	for(int i = 0; i < equations.size(); ++i) {
		for(const auto& coefficient : equations[i].coefficients) {
			size_t idx = std::distance(identifiers.begin(), identifiers.find(coefficient.first));
			matrix.at(idx, i) = coefficient.second;
		}
		x[i] = equations[i].result.x;
		y[i] = equations[i].result.y;
	}

	auto xAnswers = gaussJordan(matrix, x);
	auto yAnswers = gaussJordan(matrix, y);
	size_t idx = std::distance(identifiers.begin(), identifiers.find("X"));
	std::cout << xAnswers[idx] << "," << yAnswers[idx] << std::endl;
}
