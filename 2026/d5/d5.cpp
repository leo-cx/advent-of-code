#include "../../aoc.hpp"

void press(const std::string &button, std::string &state);
void bfs(int maxPresses, const std::vector<std::string> &buttons, std::string &state, std::set<int> &distinctResults);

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
	std::set<int> distinctResults;
	bfs(3, buttons, state, distinctResults);
	int sum = 0;
	for (int result: distinctResults) {
		sum += result;
	}
	std::cout << "Part A: " << sum << " " << std::endl;
}

void bfs(int maxPresses, const std::vector<std::string> &buttons, std::string &state, std::set<int> &distinctResults)
{
	int numButtons = buttons.size();
	// std::vector<std::vector<int>> result;
	std::queue<std::vector<int>> q;
	q.push({});

	while (!q.empty()) {
		auto seq = std::move(q.front());
		q.pop();

		if (seq.size() == maxPresses) {
			// All 0-, 1-, 2-presses are encompassed in 3-press
			state = "0";
			for (auto item: seq) {
				press(buttons[item], state);
				distinctResults.insert(std::stoi(state));
			}
			continue;
		}

		for (int b = 0; b < numButtons; b++) {
			auto next = seq;
			next.push_back(b);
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
			int num = std::stoll(state);
			int multiplier = std::stoll(button.substr(1));
			state = std::to_string(num * multiplier);
			return;
		}
		case '/': {
			int num = std::stoll(state);
			int divisor = std::stoll(button.substr(1));
			state = std::to_string(num / divisor);
			return;
		}
		case 'o': {
			std::stringstream ss;
			int num = std::stoll(state);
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
