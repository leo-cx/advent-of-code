#include "../../aoc.hpp"

using namespace std;

int search(unordered_map<int, unordered_set<int>> &grid);

int main()
{
	std::string filename = "input";
	std::string line;
	std::ifstream readFile(filename);

	unordered_map<int, unordered_set<int>> grid;

	while (getline(readFile, line)) {
		if (line.empty()) continue;
		string id = "";
		string linkedLight = "";
		unordered_set<int> lightIDs;
		int idDone = 0;
		for (int i = 0; i < line.size(); i++) {
			char c = line[i];
			if (c == '-') {
				idDone = 1;
				int idNum = stoi(id);
				if (grid.find(idNum) == grid.end()) {
					grid[idNum] = {};
				}
				continue;
			}
			if (idDone) {
				int idNum = stoi(id);
				linkedLight += c;
				if (c == ',' || i == line.size() - 1) {
					int linkedID = stoi(linkedLight);
					if (grid.find(linkedID) == grid.end()) {
						grid[linkedID] = {};
					}
					grid[idNum].insert(linkedID);
					grid[linkedID].insert(idNum);
					linkedLight = "";
				}
				continue;
			}
			id += c;
		}
	}
	readFile.close();
	cout << "Part A: " << search(grid) << endl;
}


int search(unordered_map<int, unordered_set<int>> &grid)
{
	int discard;
	// Whichever corner we find first, same journey
	int currInd;
	for (const auto &[id, set]: grid) {
		if (set.size() != 2) {
			continue;
		}
		currInd = id;
	}
	int moves = sqrt(grid.size()) / 2;
	for (int i = 0; i < moves; i++) {
		discard = currInd;
		unordered_set<int> currNode = grid.at(currInd);
		if (currNode.size() == 2) {
			auto left = currNode.begin();
			auto right = next(left);
			for (const auto &link: grid.at(*left)) {
				if (link == discard) {
					continue;
				}
				unordered_set<int> rightNode = grid.at(*right);
				if (rightNode.find(link) != rightNode.end()) {
					currInd = link;
					grid.at(link).erase(*left);
					grid.at(link).erase(*right);
				}
			}
			continue;
		}
	}
	return currInd;
}
