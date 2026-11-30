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

	Grid<int> result(layerWidth, layerHeight);
	for(int& i : result) i = 2;

	for(int i = 0; i < layerCount; ++i) {
		for(int j = 0; j < layerWidth * layerHeight; ++j) {
			int& num = result.data()[j];
			if(num != 2) continue;
			num = input[j + i * layerWidth * layerHeight] - '0';
		}
	}

	result.asciiMap(" @").print("", true);
}
