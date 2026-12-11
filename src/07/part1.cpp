#include <utils.h>

enum class LocationType {
	EXACT,
	RELATIVE,
	MIDDLE
};

struct LocationData {
	LocationType type = LocationType::EXACT;
	std::string n1;
	std::string n2;
	Vec2i v;
};

Vec2i solve(const std::string &input) {
    std::regex pattern("([-+]?\\d+),([-+]?\\d+)");

	auto lines = split(input, "\n");

	auto locs = std::unordered_map<std::string, LocationData>();
    for (const auto& line : lines) {
    	const auto parts = split(line, " ");
    	const auto& name = parts[0];
    	if (parts[2] == "at") {
    		const auto [x, y] = extractData<int, int>(parts[3], pattern);
			locs[name] = LocationData{.type=LocationType::EXACT, .v=Vec2i(x, y)};
    	} else if (parts[2] == "between") {
			const auto& n1 = parts[3];
			const auto& n2 = parts[5];
    		locs[name] = LocationData{.type=LocationType::MIDDLE, .n1=n1, .n2=n2};
    	} else {
    		const auto& rel_name = parts[4];
    		const auto [x, y] = extractData<int, int>(parts[2], pattern);
    		locs[name] = LocationData{.type=LocationType::RELATIVE, .n1=rel_name, .v=Vec2i(x, y)};
    	}
    }

	std::vector<std::string> stack;
	stack.emplace_back("SHOVEL");
	while (!stack.empty()) {
		auto s = stack.back();
		auto& loc = locs[s];
		if (loc.type == LocationType::EXACT) {
			stack.pop_back();
			continue;
		}

		if (loc.type == LocationType::RELATIVE) {
			auto l1 = locs[loc.n1];
			if (l1.type != LocationType::EXACT) {
				stack.emplace_back(loc.n1);
				continue;
			}

			loc.type = LocationType::EXACT;
			loc.v += l1.v;
			stack.pop_back();
		} else if (loc.type == LocationType::MIDDLE) {
			auto l1 = locs[loc.n1];
			auto l2 = locs[loc.n2];
			if (l1.type != LocationType::EXACT) {
				stack.emplace_back(loc.n1);
			}
			if (l2.type != LocationType::EXACT) {
				stack.emplace_back(loc.n2);
			}
			if (l1.type != LocationType::EXACT || l2.type != LocationType::EXACT)
				continue;

			loc.type = LocationType::EXACT;
			loc.v = l1.v + (l2.v - l1.v) / 2;
			stack.pop_back();
		}
	}

	const auto shovel_loc = locs["SHOVEL"];
	return shovel_loc.v;
}

int main(int argc, char** argv) {
    auto runner = Runner<Vec2i>(solve, 2026, 7);
	runner.setResultTransformation([](const Vec2i& v) {
		return std::to_string(v.x()) + ',' + std::to_string(v.y());
	});

    runner.addTestFile("t1.txt", Vec2i(10185, 13797));

    runner.addInputFile("i1.txt");

    runner.run();
}