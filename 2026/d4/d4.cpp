#include "../../aoc.hpp"

int countInstructions(const std::string &text);

int main()
{
	std::string filename = "input";
	std::string text;
	std::ifstream readFile(filename);
	std::string bigStr = "";
	
	int aSum = 0;
	int bSum;
	while (getline(readFile, text)) {
		if (text.empty()) continue;
		bigStr += text;
		aSum += countInstructions(text);
	}
	readFile.close();
	bSum = countInstructions(bigStr);
	std::cout << "Part A: " << aSum << std::endl;
	std::cout << "Part B: " << bSum << std::endl;
}

int countInstructions(const std::string &text)
{
	std::vector<std::pair<int, char>> presentChars;
	int sum = 0;
	for (int i = 0; i < text.size(); i++) {
		char c = text[i];
		if (c != '?') {
			presentChars.emplace_back(i, c);
		}
	}
	int count = 0;
	int gate = 0;
	for (int n = 1; n <= text.size(); n++) {
		std::unordered_map<int, char> instructions;
		if (presentChars.size() == 0) {
			sum++;
			break;
		}
		int flag = 0;
		for (const auto& [i, c]: presentChars) {
			int ind = i % n;
			auto check = instructions.find(ind);
			if (check != instructions.end() && check->second != c) {
				flag = 0;
				break;
			}
			instructions[ind] = c;
			flag = 1;
		}
		if (flag) {
			sum += n;
			break;
		}
	}
	return sum;
}
