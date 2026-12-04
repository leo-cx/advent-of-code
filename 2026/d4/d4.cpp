#include "../../aoc.hpp"

int main()
{
	std::string filename = "input";
	std::string text;
	std::ifstream readFile(filename);
	
	int sum = 0;
	while (getline(readFile, text)) {
		if (text.empty()) continue;
		std::vector<std::pair<int, char>> presentChars;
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
				if (check != instructions.end()) {
				}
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
	}
	readFile.close();
	std::cout << "Part A: " << sum << std::endl;
}

