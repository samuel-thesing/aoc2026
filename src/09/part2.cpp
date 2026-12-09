#include <utils.h>


int w = 0;
int h = 0;
const auto dirs = allDirs();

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
	if (!inBounds(x, y, w, h)) {
		spdlog::error("out of bounds");
		std::exit(-1);
	}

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

void placeForcedChars(std::vector<std::string>& lines) {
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
}

void expandHole(const std::vector<std::string>& lines, std::unordered_set<Vec2i>& visited, std::vector<Vec2i>& hole, Vec2i p) {
	for (const auto& d : dirs) {
		const auto v = p + d;
		if (!inBounds(v.x(), v.y(), w, h)) continue;
		if (lines[v.y()][v.x()] != '.') continue;
		if (visited.contains(v)) continue;

		hole.emplace_back(v);
		visited.emplace(v);
		expandHole(lines, visited, hole, v);
	}
}

void findHoles(const std::vector<std::string>& lines, std::vector<std::vector<Vec2i>>& holes) {
	std::unordered_set<Vec2i> visited{};
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			if (lines[y][x] != '.') continue;
			Vec2i v{x, y};
			if (visited.contains(v)) continue;

			std::vector<Vec2i> hole = {v};
			visited.emplace(v);
			expandHole(lines, visited, hole, v);
			holes.emplace_back(std::move(hole));
		}
	}
}

bool runLine()

bool hasLoop(const std::vector<std::string>& lines) {
	int obstructed = 0;
	bool unfinished = false;
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			if (lines[y][x] == '#') {
				obstructed++;
			} else if (lines[y][x] == '.') {
				unfinished = true;
			}
		}
	}

	std::unordered_set<Vec2i> visited{};
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			if (lines[y][x] == '.' || lines[y][x] == '#') continue;
			if (visited.contains(Vec2i{x, y})) continue;


		}
	}
}

void fillHole(const std::vector<std::string>& lines, std::vector<Vec2i>& holes) {

}

uint64_t solve(const std::string &input) {
	auto lines = split(input, "\n");

	h = lines.size();
	w = lines[0].size();

	placeForcedChars(lines);

	// forced from initial state
	std::cout << std::endl;
	for (int y = 0; y < h; y++) {
		std::cout << lines[y] << std::endl;
	}

	std::vector<std::vector<Vec2i>> holes{};
	findHoles(lines, holes);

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
    runner.addTestFile("t1.txt", 662985);
    runner.addTestFile("t3.txt", 2663193);

    runner.addInputFile("i1.txt");

    runner.run();
}