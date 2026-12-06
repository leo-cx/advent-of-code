#include "../../aoc.hpp"
#include <numeric>

void press(const std::string &button, std::string &state);
void bfs(int maxPresses, const std::vector<std::string> &buttons, std::string &state, std::set<int> &distinctResults);
int sumStates(std::set<int> states);

struct Node {
	std::vector<int> seq;
	std::string state;
};

int main()
{
	std::string filename = "input";
	std::string text;
	std::ifstream readFile(filename);
	std::string state = "0";
	std::vector<std::string> buttons;
	while (getline(readFile, text, ' ')) {
		if (text.empty()) continue;
		// Strip []
		if (text.back() == '\n') {
			text.pop_back();
		}
		text.pop_back();
		text.erase(0, 1);

		buttons.push_back(text);
	}
	readFile.close();

	std::set<int> aStates;
	std::set<int> bStates;
	bfs(3, buttons, state, aStates);
	bfs(9999, buttons, state, bStates);

	int aSum = sumStates(aStates);
	int bSum = sumStates(bStates);
	std::cout << "Part A: " << aSum << " " << std::endl;
	std::cout << "Part B: " << bSum << " " << std::endl;
}

void bfs(int maxPresses, const std::vector<std::string> &buttons, std::string &state, std::set<int> &distinctResults)
{
	std::unordered_set<int> seen;
	const int LIMIT = 9999;
	int numButtons = buttons.size();
	std::queue<Node> q;
	q.push({{}, "0"});

	while (!q.empty()) {
		auto curr = std::move(q.front());
		q.pop();

		if (curr.seq.size() == maxPresses) {
			continue;
		}

		for (int b = 0; b < numButtons; b++) {
			auto next = curr;
			press(buttons[b], next.state);
			int intState = std::stoi(next.state);
			if (intState > LIMIT) {
				continue;
			}
			if (!seen.insert(intState).second) {
				continue;
			}
			distinctResults.insert(intState);
			next.seq.push_back(b);
			q.push(std::move(next));
		}
	}
}

void press(const std::string &button, std::string &state)
{
	if (state.empty()) {
		state = "0";
	}

	switch(button[0]) {
		case '*': {
			int num = std::stoi(state);
			int multiplier = std::stoi(button.substr(1));
			state = std::to_string(num * multiplier);
			return;
		}
		case '/': {
			int num = std::stoi(state);
			int divisor = std::stoi(button.substr(1));
			state = std::to_string(num / divisor);
			return;
		}
		case 'o': {
			std::stringstream ss;
			int num = std::stoi(state);
			ss << std::oct << num;
			state = ss.str();
			return;
		}
		case 'b': {
			state.pop_back();
			if (state.empty()) {
				state = "0";
			}
			return;
		}
	}

	std::string left = "";
	std::string right = "";
	int hitArrow = 0;
	for (int i = 0; i < button.size(); i++) {
		if (button[i] == '-' || button[i] == '>') {
			hitArrow = 1;
			continue;
		}
		if (hitArrow) {
			right += button[i];
			continue;
		}
		left += button[i];
	}
	if (hitArrow) {
		std::string replacedState = std::regex_replace(state, std::regex(left), right);
		state = replacedState;
		return;
	}
	state += left;
}

int sumStates(std::set<int> states)
{
	return std::accumulate(states.begin(), states.end(), 0);
}
