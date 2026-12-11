#include <utils.h>

struct State {
	int steps;
	uint32_t max_dist;
	std::vector<Vec2i> positions;
	std::string path;

	bool operator>(const State& other) const {
		return steps + max_dist > other.steps + other.max_dist;
	}
};

constexpr char dir_char[4] = {'R', 'D', 'L', 'U'};
const auto dirs = allDirs();

void dfs(const std::vector<std::string>& lines, std::vector<std::vector<uint32_t>>& dists) {
	std::unordered_set<Vec2i> visited{};
	const int h = lines.size();
	const int w = lines[0].size();
	std::queue<std::pair<Vec2i, int>> q;
	q.emplace(Vec2i{w-2, h-2}, 0); // start from shelter to make dist-map
	visited.emplace(Vec2i{w-2, h-2});
	while (!q.empty()) {
		const auto [p, step] = q.front();
		q.pop();
		for (const auto& dir : dirs) {
			const auto v = p + dir;
			if (lines[v.y()][v.x()] == '#') continue;
			if (lines[v.y()][v.x()] == 'S') continue;
			if (dists[v.y()][v.x()] != 0) continue;
			dists[v.y()][v.x()] = step + 1;
			q.emplace(v, step + 1);
		}
	}
}

uint64_t getShortestPath(const std::vector<std::vector<std::string>>& mazes, const std::vector<std::vector<std::vector<uint32_t>>>& dists) {
	const int robot_count = mazes.size();

	std::vector<Vec2i> start_positions;
	uint32_t start_max_dist = 0;
	for (int i = 0; i < robot_count; ++i) {
		start_positions.emplace_back(1, 1);
		start_max_dist = std::max(start_max_dist, dists[i][1][1]);
	}
	std::set<std::vector<Vec2i>> visited{};

	std::priority_queue<State, std::vector<State>, std::greater<>> pq{};
	pq.emplace(0, start_max_dist, start_positions, "");
	std::vector<Vec2i> new_positions = start_positions;
	while (!pq.empty()) {
		const auto [steps, max_dist, positions, path] = pq.top();
		pq.pop();
		// std::string pos_str;
		// for (int i = 0; i < robot_count; ++i) {
		// 	pos_str += std::format("({},{})", positions[i].x(), positions[i].y());
		// }
		// spdlog::info("{} {} {} {}", pos_str, steps, max_dist, path);
		if (visited.contains(positions)) continue;
		visited.emplace(positions);

		if (max_dist == 0) {
			return steps;
		}

		for (int d = 0; d < 4; ++d) {
			uint32_t new_max_dist = 0;
			for (int i = 0; i < robot_count; ++i) {
				Vec2i np = positions[i] + dirs[d];
				if (mazes[i][np.y()][np.x()] == '#') {
					new_positions[i] = positions[i];
				} else {
					new_positions[i] = np;
				}
				new_max_dist = std::max(new_max_dist, dists[i][new_positions[i].y()][new_positions[i].x()]);
			}
			pq.emplace(steps + 1, new_max_dist, new_positions, path + dir_char[d]);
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

	std::vector<std::vector<std::string>> mazes;
	std::vector<std::vector<std::vector<uint32_t>>> dists;
	mazes.resize(robot_count);
	dists.resize(robot_count);
	for (int i = 0; i < robot_count; ++i) {
		mazes[i].resize(fh);
		dists[i].resize(fh);
		for (int y = 0; y < fh; ++y) {
			mazes[i][y] = lines[y].substr(i * (bw+1), bw+2);
			dists[i][y].resize(bw+2);
		}
		dfs(mazes[i], dists[i]);
	}

	uint64_t result = getShortestPath(mazes, dists);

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
    runner.addTestFile("t1.txt", 21);
    runner.addTestFile("t2.txt", 16);
    runner.addTestFile("t3.txt", 34);
    runner.addTestFile("t4.txt", 11424);

    runner.addInputFile("i1.txt");

    runner.run();
}