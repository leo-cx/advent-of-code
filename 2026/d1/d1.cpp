#include "../../aoc.hpp"

int main()
{
	std::string filename = "input";
	std::unordered_map<std::string, int> freqMap;
	std::string text;
	std::ifstream readFile(filename);

	while (getline(readFile, text)) {
		if (text.empty()) continue;
		freqMap[text]++;
	}
	readFile.close();

	std::vector<std::pair<int, int>> keyValues;
	for (auto [id, freq]: freqMap) {
		keyValues.emplace_back(freq, std::stoi(id));
	}
	std::sort(keyValues.begin(), keyValues.end());

	int aProd = 1;
	int bProd = 1;
	for (int i = 0; i < 3; i++) {
		aProd *= keyValues[keyValues.size() - 1 - i].second;
		bProd *= keyValues[i].second;
	}

	std::cout << "Part A: " << aProd << std::endl;
	std::cout << "Part B: " << bProd << std::endl;
}
