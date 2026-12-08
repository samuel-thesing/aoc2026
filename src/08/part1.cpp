#include <utils.h>

std::string solve(const std::string &input) {
	const auto lines = split(input, "\n");
	const std::string seed = lines[0].substr(6);
	const int pwd_start = std::stoi(lines[1].substr(16));
	const int pwd_len = std::stoi(lines[2].substr(17));

	std::vector<char> pwd(seed.begin(), seed.end());
	pwd.reserve(pwd_start + pwd_len);

	int step = 1;
    while (pwd.size() < pwd_start + pwd_len) {
    	for (int i = step-1 + step-1; i >= step-1; --i) {
    		pwd.emplace_back(pwd[i]);
    	}
    	step++;
    }

	return std::string(pwd.begin() + (pwd_start - 1), pwd.begin() + (pwd_start + pwd_len - 1));
}

int main(int argc, char** argv) {
    auto runner = Runner<std::string>(solve, 2026, 8);
    runner.addTestFile("t1.txt", "dceacbed");

    runner.addInputFile("i1.txt");

    runner.run();
}