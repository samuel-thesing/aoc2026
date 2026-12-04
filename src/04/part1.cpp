#include <utils.h>

int solve(const std::string &input) {
	int result = 0;

	auto lines = split(input, "\n");

    for (const auto& line : lines) {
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
    	result += i;
    }

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<int>(solve, 2026, 4);
	runner.addTestString("rgbrgbrgbr", 3);
	runner.addTestString("?rv", 2);
	runner.addTestString("o??v???y", 5);
	runner.addTestString("??bg?v??", 4);
	runner.addTestString("??b?????", 1);
	runner.addTestString("???", 1);

    runner.addInputFile("i1.txt");

    runner.run();
}