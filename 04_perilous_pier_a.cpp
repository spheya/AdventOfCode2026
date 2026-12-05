#include "utils.hpp"

bool isPossible(std::string_view input, int size) {
	if(size == 0) return false;
	std::string str(size, '?');
	for(int i = 0; i < input.size(); i += size) {
		for(int j = 0; j < size; ++j) {
			if(i + j >= input.size()) return true;
			if(input[i + j] != '?') {
				if(str[j] != '?' && str[j] != input[i + j]) return false;
				str[j] = input[i + j];
			}
		}
	}
	return true;
}

int main() {
	std::string input = readFileContents("04_perilous_pier.txt");

	size_t count = 0;

	splitLines(input, [&](std::string_view&& ln) {
		if(ln.empty()) return;

		for(int i = 0; i < ln.size(); ++i) {
			if(isPossible(ln, i)) break;
            ++count;
		}
	});

	std::cout << count << std::endl;
}
