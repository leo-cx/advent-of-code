#include "../../aoc.hpp"

using square = std::vector<std::string>;
using coords = std::pair<int, int>;

void checkGrid(const square& grid, coords hit, int row, int col, int& squareTally);
void checkRotated(const square& grid, coords hit, int row, int col, int& squareTally);

int main()
{
	std::string filename = "input";
	std::string text;
	std::ifstream readFile(filename);
	square grid;

	while (getline(readFile, text)) {
		if (text.empty()) continue;
		grid.push_back(text);
	}
	readFile.close();

	int squareTally = 0;
	int rotTally = 0;
	std::vector<coords> hits;
	for (int row = 0; row < grid.size(); row++) {
		for (int col = 0; col < grid[row].size(); col++) {
			if (grid[row][col] == '#') {
				std::cout << "Hit at " << row << ", " << col << std::endl;
				hits.emplace_back(row, col);
				for (auto hit: hits) {
					checkGrid(grid, hit, row, col, squareTally);
					checkRotated(grid, hit, row, col, rotTally);
				}
			}
		}
	}
	std::cout << "Part A: " << squareTally << std::endl;
	std::cout << "Part B: " << squareTally + rotTally << std::endl;
}

void checkGrid(const square& grid, coords hit, int row, int col, int& squareTally)
{
		// Skip same column
		if (hit.second == col) {
			return;
		}
		// Skip different row
		if (hit.first != row) {
			return;
		}
		int distance = col - hit.second;
		// Bounds check
		if (row + distance >= grid[row].size()) {
			return;
		}
		// Check bottom left and right corners
		if (grid[row + distance][hit.second] != '#') {
			return;
		}
		if (grid[row + distance][col] != '#') {
			return;
		}
		squareTally++;
}

void checkRotated(const square& grid, coords hit, int row, int col, int& squareTally)
{
	// Prevent double counting
	if (hit.first == row) {
		return;
	}
	if (hit.second == col) {
		return;
	}
	// Offset should not go negative
	coords offset = { col - hit.second, row - hit.first };
	if (offset.first < 0 || offset.second < 0) {
		return;
	}
	// Check lower corners
	int llRow = hit.first + offset.first;
	int llCol = hit.second - offset.second;
	if (llRow >= grid[row].size()) {
		return;
	}
	if (llCol < 0) {
		return;
	}
	int lrRow = row + offset.first;
	int lrCol = col - offset.second;
	if (lrRow >= grid[row].size()) {
		return;
	}
	if (lrCol < 0) {
		return;
	}
	if (grid[llRow][llCol] != '#' || grid[lrRow][lrCol] != '#') {
		return;
	}
	squareTally++;
}
