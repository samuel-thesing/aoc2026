#include <utils.h>

const auto dirs = allDirs();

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

	std::vector<Vec2i> robots {};
	for (int i = 0; i < robot_count; ++i) {
		robots.emplace_back(i * bw + 1, 1);
	}
	std::queue<std::pair<std::vector<Vec2i>, int>> q;
	std::set<std::vector<Vec2i>> visited{};
	std::vector<Vec2i> robots_new = robots;
	q.emplace(robots, 0);
	while (!q.empty()) {
		const auto [ps, step] = q.front();
		q.pop();
		for (const auto dir : dirs) {
			int solved = 0;
			for (int i = 0; i < robot_count; ++i) {
				const auto v = ps[i] + dir;
				if (lines[v.y()][v.x()] == '#') {
					robots_new[i] = ps[i];
					continue;
				}
				if (lines[v.y()][v.x()] == 'S') {
					solved++;
				}
				robots_new[i] = v;
			}
			if (visited.contains(robots_new)) continue;
			if (solved == robot_count) {
				return step;
			}
			visited.emplace(robots_new);
			q.emplace(robots_new, step + 1);
		}
	}

	spdlog::error("No path to shelter found");
	std::exit(-1);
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
	runner.addTestFile("t1.txt", 21);
	runner.addTestFile("t2.txt", 16);
	runner.addTestFile("t3.txt", 34);
	runner.addTestFile("t4.txt", 11424);

	runner.addInputFile("i1.txt");

	runner.run();
}