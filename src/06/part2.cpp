#include <ranges>
#include <utils.h>

int getOtherEdgeOfCorner(const std::unordered_map<int, std::vector<int>>& conns, const int corner,
	const int prev_edge) {
	const auto& bs = conns.at(corner);
	return bs[0] == prev_edge ? bs[1] : bs[0];
}

int commonValueNot(const std::vector<int>& a, const std::vector<int>& b, const int notNumber) {
	for (const auto v1 : a) {
		for (const auto v2 : b) {
			if (v1 != v2 || v1 == notNumber) continue;
			return v1;
		}
	}
	return -1;
}

bool buildEdge(const std::vector<int>& corners, const std::vector<int>& edges,
	const std::unordered_map<int, std::vector<int>>& conns, std::vector<int>& edgeVec) {

	for (;;) {
		bool found = false;
		const auto& bs = conns.at(edgeVec.back());
		for (const auto& b : bs) {
			if (edgeVec[edgeVec.size()-2] == b) continue;
			if (std::ranges::find(edges, b) == edges.end()) {
				if (std::ranges::find(corners, b) != corners.end()) {
					edgeVec.emplace_back(b);
					return true;
				}
				continue;
			}
			edgeVec.emplace_back(b);
			found = true;
			break;
		}
		if (!found) {
			spdlog::error("Could not find next light for {}", edgeVec.back());
			return false;
		}
	}
}

int solve(const std::string &input) {
    std::regex pattern("(\\d+)-(.*)");

	std::unordered_map<int, std::vector<int>> conns;

	auto blocks = split(input, "\n");
	for (const auto& block : blocks) {
        const auto [a, rest] = extractData<int, std::string>(block, pattern);

		const auto bs = splitInt(rest, ",");
		const auto it_a = conns.find(a);
		if (it_a == conns.end()) {
			conns[a] = bs;
		} else {
			conns[a].append_range(bs);
		}
		for (const auto b : bs) {
			const auto it_b = conns.find(b);
			if (it_b == conns.end()) {
				conns[b] = {a};
			} else {
				conns[b].emplace_back(a);
			}
		}
	}

	std::vector<int> corners;
	std::vector<int> edges;
	std::vector<int> inside;
	std::vector<int> counts;
	counts.resize(5, 0);
	// the order could change with other implementations of map because order is not guaranteed,
	// thus invalidating the result
	for (const auto& [a, bs] : conns) {
		if (bs.size() == 2) {
			corners.emplace_back(a);
		} else if (bs.size() == 3) {
			edges.emplace_back(a);
		} else if (bs.size() == 4) {
			inside.emplace_back(a);
		}

		counts[bs.size()]++;
	}

	// only 4 corners -> input is a filled square with no gaps
	// std::cout << counts << std::endl;

	// reconstruct edges
	std::array<std::vector<int>, 4> edgeVecs;
	int first_corner = corners[0];
	edgeVecs[0].emplace_back(first_corner);
	edgeVecs[0].emplace_back(conns[first_corner][0]);
	buildEdge(corners, edges, conns, edgeVecs[0]);
	for (int i = 1; i < 4; i++) {
		const int corner = edgeVecs[i-1].back();
		const int last_edge = edgeVecs[i-1][edgeVecs[i-1].size()-2];
		const int next_edge = getOtherEdgeOfCorner(conns, corner, last_edge);
		edgeVecs[i].emplace_back(corner);
		edgeVecs[i].emplace_back(next_edge);
		buildEdge(corners, edges, conns, edgeVecs[i]);
	}

	const auto w = edgeVecs[0].size();
	const auto h = edgeVecs[1].size();

	std::vector<std::vector<int>> map;
	map.resize(h);
	for (int i = 0; i < h; i++) {
		map[i].resize(w, -1);
	}
	// fill in edges
	for (int i = 0; i < w; i++) {
		map[0][i] = edgeVecs[0][i];
		map[h-1][w-i-1] = edgeVecs[2][i];
	}
	for (int j = 0; j < h; j++) {
		map[j][w-1] = edgeVecs[1][j];
		map[h-j-1][0] = edgeVecs[3][j];
	}

	// fill the rest using the top and left neighbors
	for (int y = 1; y < h-1; y++) {
		for (int x = 1; x < w-1; x++) {
			const int a1 = map[y][x-1];
			const int a2 = map[y-1][x];
			const int a3 = map[y-1][x-1];
			const int b = commonValueNot(conns[a1], conns[a2], a3);
			map[y][x] = b;
		}
	}

	// printMap(map, 5);

	Vec2i l1, l2, l3, l2026;
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			if (map[y][x] == 1) {
				l1 = Vec2i(x, y);
			} else if (map[y][x] == 2) {
				l2 = Vec2i(x, y);
			} else if (map[y][x] == 3) {
				l3 = Vec2i(x, y);
			} else if (map[y][x] == 2026) {
				l2026 = Vec2i(x, y);
			}
		}
	}
	std::cout << l1 << ", " << l2 << ", " << l3 << std::endl;

	// simply look at the coordinates and figure out what rotation/flip/offset is needed

	// 1: 13, 4
	// 2: 31, 33
	// 3: 4, 9

	// flip x

	// 1: -13, 4
	// 2: -31, 33
	// 3: -4, 9

	// x+=60, y+=26

	// 1: 47, 30
	// 2: 29, 59
	// 3: 56, 35

	l2026.x() = -l2026.x();
	l2026.x() += 60;
	l2026.y() += 26;

	std::cout << l2026.x() << "," << l2026.y() << std::endl;

	return 0;
}

int main(int argc, char** argv) {
    auto runner = Runner<int>(solve, 2026, 6);

    runner.addInputFile("i1.txt");

    runner.run();
}