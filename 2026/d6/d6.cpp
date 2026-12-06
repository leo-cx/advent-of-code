#include "../../aoc.hpp"
#include <unordered_map>
#include <unordered_set>

using namespace std;

int search(unordered_map<int, unordered_set<int>> &grid);
void buildMat(const unordered_map<int, unordered_set<int>> &grid, vector<vector<int>> &mat);

int main()
{
	std::string filename = "input";
	std::string line;
	std::ifstream readFile(filename);

	unordered_map<int, unordered_set<int>> grid;
	vector<vector<int>> mat;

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

void buildMat(const unordered_map<int, unordered_set<int>> &grid, vector<vector<int>> &mat)
{
	int currInd;
	vector<vector<int>> vec(sqrt(grid.size()));
	unordered_set<int> seen;
	for (const auto &[id, set]: grid) {
		if (set.size() != 2) {
			continue;
		}
		currInd = id;
	}
	int moveRight = 1;
	int row = 0;
	for (int i = 0; i < grid.size(); i++) {
		if (moveRight) {
			vec[row].push_back(currInd);
		} else {
			vec[row].insert(vec[row].begin(), currInd);
		}
		
		if (vec[row].size() == sqrt(grid.size())) {
			row++;
		}
		seen.insert(currInd);
		vector<int> unseenLinks;
		for (const auto &link: grid.at(currInd)) {
			if (seen.find(link) != seen.end()) {
				continue;
			}
			unseenLinks.push_back(currInd);
		}
		// End of a row or start if inserting from left
		if (unseenLinks.size() == 1) {
			currInd = unseenLinks[0];
			continue;
		}
		for (const auto &link: unseenLinks) {
			// First row connected to edge/corner lights, edge has 3 connections, corner has 2
			if (row == 0) {
				if (grid.at(link).size() <= 3) {
					currInd = link;
					break;
				}
			}
			int connectedLinks = 0;
			for (const auto &linkedLight: grid.at(link)) {
				if (seen.find(linkedLight) != seen.end()) {
					connectedLinks++;
				}
			}
			if (connectedLinks == 2) {
				currInd = link;
			}
		}
	}
}

