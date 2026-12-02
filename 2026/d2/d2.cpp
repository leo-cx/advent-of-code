#include "../../aoc.hpp"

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

	int total = 0;
	int position = 0;

	while (getline(readFile, text)) {
		if (text.empty()) continue;
		for (auto instruction: text) {
			int pos = map[instruction];
			int diff = position - pos;
			// Move to same letter
			if (diff == 0) {
				total += 6;
				continue;
			}
			// Move to letter (no wrap)
			if (diff < 0) {
				position = (position - diff) % 6;
				total -= diff;
				continue;
			}
			// Move to letter (wrap back around)
			position = position - diff;
			total += 6 - diff;
		}
	}
	std::cout << "Part A: " << total << std::endl;
}
