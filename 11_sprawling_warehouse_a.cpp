#include <charconv>
#include <limits>
#include <ranges>
#include <string_view>

#include "utils.hpp"

int main() {
	std::string input = readFileContents("11_sprawling_warehouse.txt");
	int64_t acc = 2026;
	splitLines(trim(input), [&](std::string_view ln) {
		int64_t other = 0;
		int64_t req = std::numeric_limits<int64_t>::min();
		bool greaterThan = true;
		bool sub = false;

		size_t i = 0;
		for(auto substr : std::views::split(ln, ' ')) {
			std::string_view token(substr.data(), substr.size());
			switch(i++) {
			case 2:
				if(token[0] != 'a') {
					sub = true;
					std::from_chars(token.data(), token.data() + token.size(), other);
				}
				break;
			case 4:
				if(token[0] != 'a') std::from_chars(token.data(), token.data() + token.size(), other);
				break;
			case 7:
				if(token[0] == '<') greaterThan = false;
				break;
			case 8: std::from_chars(token.data(), token.data() + token.size(), req); break;
			default: break;
			}
		}

		if((greaterThan && acc > req) || (!greaterThan && acc < req)) {
			if(sub) acc = -acc;
			acc += other;
		}
	});

	std::cout << acc << std::endl;
}
