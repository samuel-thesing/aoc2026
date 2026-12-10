#include <utils.h>

const auto dirs = allDirs();

uint64_t getShortestPath(const std::vector<std::string>& lines) {
	const int h = lines.size();
	const int w = lines[0].size();

	std::unordered_set<Vec2i> visited{};
	std::queue<std::pair<Vec2i, int>> q;
	q.emplace(Vec2i{1, 1}, 0);
	visited.emplace(Vec2i{1, 1});
	while (!q.empty()) {
		const auto [p, step] = q.front();
		q.pop();
		for (const auto dir : dirs) {
			const auto v = p + dir;
			if (lines[v.y()][v.x()] == '#') continue;
			if (lines[v.y()][v.x()] == 'S') return step + 1;
			if (visited.contains(v)) continue;
			visited.emplace(v);
			q.emplace(v, step + 1);
		}
	}

	spdlog::error("No path to shelter found");
	std::exit(-1);
}

uint64_t solveBlock(const std::vector<std::string>& lines) {
	const int fh = lines.size();
	const int fw = lines[0].size();

	int second_robot_x = -1;
	for (int x = 2; x < fw; ++x) {
		if (lines[1][x] == '@') {
			second_robot_x = x;
			break;
		}
	}
	if (second_robot_x == -1) {
		spdlog::error("Failed to find second robot");
		std::exit(-2);
	}

	const int bw = second_robot_x - 2;
	const int robot_count = (fw-1) / (bw + 1);

	uint64_t result = 0;
	for (int i = 0; i < robot_count; ++i) {
		std::vector<std::string> block;
		for (int y = 0; y < fh; ++y) {
			block.emplace_back(lines[y].substr(i * (bw+1), bw+2));
		}
		result += getShortestPath(block);
	}

	return result;
}

uint64_t solve(const std::string &input) {
	uint64_t result = 1;

	auto blocks = split(input, "\n\n");
	for (const auto& block : blocks) {
		auto lines = split(block, "\n");
		result *= solveBlock(lines);
	}

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<uint64_t>(solve, 2026, 10);
    runner.addTestFile("t1.txt", 28);
    runner.addTestFile("t2.txt", 36);
    runner.addTestFile("t3.txt", 48);
    runner.addTestFile("t4.txt", 48384);

    runner.addInputFile("i1.txt");

    runner.run();
}