#include "../../aoc.hpp"

int main()
{
	std::string filename = "input";
	std::string text;
	std::ifstream readFile(filename);
	std::vector<std::string> grid;

	while (getline(readFile, text)) {
		if (text.empty()) continue;
		grid.push_back(text);
	}
	readFile.close();

	int squareTally = 0;	
	for (int row = 0; row < grid.size(); row++) {
		std::vector<int> hits;
		for (int col = 0; col < grid[row].size(); col++) {
			if (grid[row][col] == '#') {
				hits.push_back(col);
				for (auto hit: hits) {
					if (hit == col) {
						continue;
					}
					int distance = col - hit;
					// Bounds check
					if (row + distance >= grid[row].size()) {
						continue;
					}
					// Check bottom left and right corners
					if (grid[row + distance][hit] != '#') {
						continue;
					}
					if (grid[row + distance][col] != '#') {
						continue;
					}
					squareTally++;
				}
			}
		}
	}
	std::cout << "Part A: " << squareTally << std::endl;
}
