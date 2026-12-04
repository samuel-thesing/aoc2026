#include <utils.h>

int solve(const std::string &input) {
	const auto line = replaceAll(input, "\n", "");

	int i = 1;
	for (; i < line.length(); ++i) {
		auto chars = std::string(i, '-');
		int j = 0;
		for (; j < line.length(); ++j) {
			if (line[j] == '?') continue;
			if (chars[j % i] == '-') {
				chars[j % i] = line[j];
			} else if (chars[j % i] != line[j]) {
				break;
			}
		}
		if (j == line.length()) {
			break;
		}
	}

	return i;
}

int main(int argc, char** argv) {
	auto runner = Runner<int>(solve, 2026, 4);
	runner.addTestFile("t1.txt", 16);

	runner.addInputFile("i1.txt");

	runner.run();
}