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
	int matRows = sqrt(grid.size());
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
	buildMat(grid, mat);
	cout << mat[20][20] << endl;
	for (const auto &row: mat) {
		for (const auto &light: row) {
			cout << light << " ";
		}
		cout << endl;
	}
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
	unordered_set<int> seen;
	const int kMaxRowLen = sqrt(grid.size());
	for (const auto &[id, set]: grid) {
		if (set.size() != 2) {
			continue;
		}
		currInd = id;
		break;
	}
	int moveRight = 1;
	int row = 0;
	mat.push_back(vector<int>());
	for (int i = 0; i < grid.size(); i++) {
		seen.insert(currInd);
		// Insert at start or end of vector
		if (moveRight) {
			mat.at(row).push_back(currInd);
			if (currInd == 1 || currInd == 2 || currInd == 3 || currInd == 2026) {
				cout << "Inserting " << currInd << " at " << row << " " << mat.at(row).size() - 1 << endl;
			}
		} else {
			mat.at(row).insert(mat.at(row).begin(), currInd);
			if (currInd == 1 || currInd == 2 || currInd ==3 || currInd == 2026) {
				cout << "Inserting " << currInd << " at " << row << " " << kMaxRowLen - mat.at(row).size() << endl;
			}
		}
		// Insert new row when row is filled
		if (mat.at(row).size() == kMaxRowLen) {
			if (row == kMaxRowLen) {
				break;
			}
			row++;
			moveRight = moveRight == 1 ? 0 : 1;
			mat.push_back(vector<int>());
		}
		// Select new currInd
		vector<int> unseenLinks;
		for (const auto &link: grid.at(currInd)) {
			// Linked light found in seen set
			if (seen.find(link) != seen.end()) {
				continue;
			}
			unseenLinks.push_back(link);
		}
		// First row logic works different
		// Wants least connected neigbor over most connected
		if (row == 0) {
			for (const auto &link: unseenLinks) {
				if (grid.at(link).size() <= 3) {
					currInd = link;
					break;
				}
			}
			continue;
		}
		if (unseenLinks.size() == 1) {
			currInd = unseenLinks.at(0);
			continue;
		}
		for (const auto &link: unseenLinks) {
			int seenLights = 0;
			for (const auto &light: grid.at(link)) {
				if (seen.find(light) != seen.end()) {
					seenLights++;
				}
			}
			if (seenLights == 2) {
				currInd = link;
				break;
			}
		}
	}
}
