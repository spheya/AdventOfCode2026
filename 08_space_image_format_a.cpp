#include <iostream>

#include "utils.hpp"

int main() {
	std::string input = readFileContents("08_space_image_format.txt");

	int layerWidth = 25;
	int layerHeight = 6;
	int layerCount = input.size() / (layerWidth * layerHeight);

	int bestLayer = 0;
	int bestLayerZeroes = 25 * 6;
	int bestLayerResult = 0;

	for(int i = 0; i < layerCount; ++i) {
		int numbers[10] = {};

		for(int j = 0; j < layerWidth * layerHeight; ++j) {
			int num = input[j + i * layerWidth * layerHeight] - '0';
			++numbers[num];
		}

		if(numbers[0] < bestLayerZeroes) {
			bestLayer = i;
			bestLayerZeroes = numbers[0];
			bestLayerResult = numbers[1] * numbers[2];
		}
	}

	std::cout << bestLayerResult << std::endl;
}
