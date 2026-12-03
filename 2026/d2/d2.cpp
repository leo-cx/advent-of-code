#include "../../aoc.hpp"

void moveRobot(int& position, int newPos, int& total);

int main()
{
	std::string filename = "input";
	std::string text;
	std::string pattern = "roygbv";
	std::ifstream readFile(filename);
	std::unordered_map<char, int> map = {
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5}	
	};
	std::unordered_map<char, int> freqMap;

	int aTotal = 0;
	int aPosition = 0;

	while (getline(readFile, text)) {
		if (text.empty()) continue;
		for (auto instruction: text) {
			freqMap[instruction]++;
			int newPos = map[instruction];
			moveRobot(aPosition, newPos, aTotal);
		}
	}
	readFile.close();

	int bTotal = 0;
	int bPosition = 0;
	for (auto c: "rvbgyo") {
		std::cout << bTotal << " " << bPosition << std::endl;
		auto find = freqMap.find(c);
		if (find == freqMap.end()) {
			continue;
		}
		if (bPosition == map[c]) {
			bTotal += (6 * freqMap[c]);
			continue;
		}
		moveRobot(bPosition, map[c], bTotal);
		bTotal += (6 * (freqMap[c] - 1));
	}
	std::cout << "Part A: " << aTotal << std::endl;
	std::cout << "Part B: " << bTotal << std::endl;
}

void moveRobot(int& position, int newPos, int& total) {
	int diff = position - newPos;
	// Move to same letter
	if (diff == 0) {
		total += 6;
		return;
	}
	// Move to letter (no wrap)
	if (diff < 0) {
		position = (position - diff) % 6;
		total -= diff;
		return;
	}
	// Move to letter (wrap back around)
	position = position - diff;
	total += 6 - diff;
	return;
}
