#include <utils.h>

uint64_t costOfChar(char c) {
	switch (c) {
		case '|': return 2;
		case '-': return 3;
		case 'F': return 5;
		case '7': return 7;
		case 'L': return 11;
		case 'J': return 13;
		default: return 0;
	}
}

// tlbr
std::array<uint8_t, 4> patternOfChar(char c) {
	switch (c) {
		// rblt
		case '#': return {2, 2, 2, 2};
		case '|': return {2, 1, 2, 1};
		case '-': return {1, 2, 1, 2};
		case 'L': return {1, 2, 2, 1};
		case 'F': return {1, 1, 2, 2};
		case '7': return {2, 1, 1, 2};
		case 'J': return {2, 2, 1, 1};
		case '.': return {0, 0, 0, 0};
	}

	spdlog::error("unknown char");
	std::exit(-1);
}

char charOfPattern(uint8_t pattern) {
	switch (pattern) {
		//     tlbr
		case 0b1010: return '|';
		case 0b0101: return '-';
		case 0b1001: return 'L';
		case 0b0011: return 'F';
		case 0b0110: return '7';
		case 0b1100: return 'J';
	}

	spdlog::error("unsolvable pattern");
	std::exit(-1);
}

std::array<uint8_t, 4> neighbors(const std::vector<std::string>& lines, int y, int x) {
	const int h = lines.size();
	const int w = lines[0].size();
	if (!inBounds(x, y, w, h)) {
		spdlog::error("out of bounds");
		std::exit(-1);
	}
	const auto dirs = allDirs();

	std::array<uint8_t, 4> neighbors{};
	for (int i = 0; i < 4; i++) {
		const auto dx = x + dirs[i].x();
		const auto dy = y + dirs[i].y();
		if (!inBounds(dx, dy, w, h)) {
			neighbors[i] = 2;
			continue;
		}

		const auto np = patternOfChar(lines[dy][dx]);
		neighbors[i] = np[(i + 2) % 4];
	}
	return neighbors;
}

char matchingChar(const std::array<uint8_t, 4>& pattern) {
	int count1 = 0;
	int count2 = 0;
	for (int i = 0; i < 4; i++) {
		if (pattern[i] == 1) {
			count1++;
		} else if (pattern[i] == 2) {
			count2++;
		}
	}
	if (count2 == 2) {
		uint8_t p = 0;
		for (int i = 0; i < 4; i++) {
			if (pattern[i] != 2)
				p |= 1 << i;
		}
		return charOfPattern(p);
	} else if (count1 == 2) {
		uint8_t p = 0;
		for (int i = 0; i < 4; i++) {
			if (pattern[i] == 1)
				p |= 1 << i;
		}
		return charOfPattern(p);
	} else {
		return '.';
	}
}

uint64_t solve(const std::string &input) {
	auto lines = split(input, "\n");

	const int h = lines.size();
	const int w = lines[0].size();

	bool changed;
	do {
		changed = false;
		for (int y = 0; y < h; y++) {
			for (int x = 0; x < w; x++) {
				if (lines[y][x] != '.') continue;

				const auto np = neighbors(lines, y, x);
				const char c = matchingChar(np);
				if (c != '.') {
					changed = true;
					lines[y][x] = c;
				}
			}
		}
	} while (changed);
	std::cout << std::endl;
	for (int y = 0; y < h; y++) {
		std::cout << lines[y] << std::endl;
	}

	uint64_t result = 0;
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			result += costOfChar(lines[y][x]) * (1 + y + 1000 * x);
		}
	}

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<uint64_t>(solve, 2026, 9);
    runner.addTestFile("t1.txt", 290521);
    runner.addTestFile("t2.txt", 50104);
    runner.addTestFile("t3.txt", 1853455);

    runner.addInputFile("i1.txt");

    runner.run();
}