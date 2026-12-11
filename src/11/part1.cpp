#include <utils.h>

int64_t solve(const std::string &input) {
	int64_t result = 2026;

	auto lines = split(input, "\n");
    for (int j = 0; j < lines.size(); ++j) {
    	auto l = lines[j].substr(6);

    	auto pos_if = l.find("if");
    	if (pos_if != std::string::npos) {
    		int64_t i = std::stoll(l.substr(pos_if + 9));
			char comp_sign = l[pos_if + 7];
    		if (comp_sign == '>') {
				if (result <= i) continue;
    		} else if (comp_sign == '<') {
				if (result >= i) continue;
    		} else {
    			spdlog::error("could not compare using '{}' at idx {} (line {})", comp_sign, pos_if+7, j);
    			return -1;
    		}
    		l = l.substr(0, pos_if);
    	}

    	if (l[0] == 'a') { // acc + X
    		int64_t i = std::stoll(l.substr(6));
    		result += i;
    	} else { // X - acc
    		auto pos_a = l.find('a');
    		if (pos_a == std::string::npos) {
    			spdlog::error("could not find 'a' in '{}' (line {})", l, j);
    			return -1;
    		}

    		int64_t i = std::stoll(l.substr(0, pos_a - 3));
    		result = i - result;
    	}
    }

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<int64_t>(solve, 2026, 11);
    runner.addTestFile("t1.txt", 3545ll);

    runner.addInputFile("i1.txt");

    runner.run();
}