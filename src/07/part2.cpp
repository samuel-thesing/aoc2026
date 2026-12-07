#include <ranges>
#include <utils.h>

/*
 * I give up. For now.
 * This is the first year where i didn't immediately grab Z3 after seeing equations. Maybe i should have done that ...
 * The first part is solved correctly so my equation solver can't be complete garbage.
 * For part 2 It spits out a result that seems viable and except for 2 equations that don't hold up under the computed values everything seems ok.
 * Maybe it's something about the middle-point problem with rounding?
 */

enum class LocationType {
	RELATIVE,
	MIDDLE,
	EQUAL
};

struct LocationData {
	LocationType type;
	int n = -1;
	int n1 = -1;
	int n2 = -1;
	Vec2i v;
};

struct Equation {
	std::unordered_map<int, int64_t> coeffs;
	Vec2d rhs;
};

int64_t gcd(int64_t a, int64_t b) {
	while (a % b != 0) {
		a %= b;
		std::swap(a, b);
	}
	return b;
}

int64_t lcm(const int64_t a, const int64_t b) {
	return a * b / gcd(a, b);
}

int findRowWithCoeff(const std::vector<Equation>& eqs, const int c) {
	for (int i = 0; i < eqs.size(); i++) {
		if (!eqs[i].coeffs.contains(c)) continue;
		if (eqs[i].coeffs.at(c) == 0) continue;

		bool found_smaller = false;
		for (const auto& [a, b] : eqs[i].coeffs) {
			if (a < c) {
				found_smaller = true;
				break;
			}
		}
		if (!found_smaller) {
			return i;
		}
	}
	return -1;
}

void replaceCoeffWithRHS(std::vector<Equation>& eqs, const int c, const Vec2d& rhs) {
	for (auto& eq : eqs) {
		if (eq.coeffs.contains(c)) {
			const int64_t s = eq.coeffs[c];
			eq.rhs -= s * rhs;
			eq.coeffs.erase(c);
		}
	}
}

bool validate(const std::vector<LocationData>& locs, const std::unordered_map<int, Vec2d>& v, const std::unordered_map<int, std::string>& id_to_name) {
	bool valid = true;
	for (const auto& loc : locs) {
		if (loc.type == LocationType::RELATIVE) {
			if (!v.contains(loc.n) || !v.contains(loc.n1)) continue;
			if (v.at(loc.n) != v.at(loc.n1) + loc.v) {
				std::cout << "REL: " << id_to_name.at(loc.n) << " = " << id_to_name.at(loc.n1) << " + " << loc.v.x() << ',' << loc.v.y() << std::endl;
				std::cout << v.at(loc.n) << " = " << v.at(loc.n1) << " + " << loc.v.x() << ',' << loc.v.y() << std::endl;
				valid = false;
			}
		} else if (loc.type == LocationType::MIDDLE) {
			if (!v.contains(loc.n) || !v.contains(loc.n1) || !v.contains(loc.n2)) continue;
			if (v.at(loc.n) != v.at(loc.n1) / 2 + v.at(loc.n2) / 2) {
				std::cout << "MID: " << id_to_name.at(loc.n) << " = " << id_to_name.at(loc.n1) << " / 2 + " << id_to_name.at(loc.n2) << " / 2" << std::endl;
				std::cout <<  v.at(loc.n) << " = " << v.at(loc.n1) << " / 2 + " << v.at(loc.n2) << " / 2" << std::endl;
				valid = false;
			}
		}
	}
	return valid;
}

Vec2d solve(const std::string &input, const std::string& target) {
    std::regex pattern("([-+]?\\d+),([-+]?\\d+)");

	auto lines = split(input, "\n");

	int id = 1;
	std::unordered_map<std::string, int> name_to_id;
	auto v = std::unordered_map<int, Vec2d>();
	auto locs = std::vector<LocationData>();
    for (const auto& line : lines) {
    	const auto parts = split(line, " ");
    	const auto& name = parts[0];
    	if (!name_to_id.contains(name)) {
    		name_to_id[name] = id;
    		id++;
    	}
    	if (parts[2] == "at") {
    		const auto [x, y] = extractData<int, int>(parts[3], pattern);
    		v[name_to_id[name]] = Vec2i(x, y);
    	} else if (parts[2] == "between") {
			const auto& n1 = parts[3];
			const auto& n2 = parts[5];
    		if (!name_to_id.contains(n1)) {
    			name_to_id[n1] = id;
    			id++;
    		}
    		if (!name_to_id.contains(n2)) {
    			name_to_id[n2] = id;
    			id++;
    		}
    		locs.emplace_back(
    			LocationType::MIDDLE,
    			name_to_id[name],
    			name_to_id[n1],
    			name_to_id[n2],
    			Vec2i{}
    		);
    	} else {
    		const auto& rel_name = parts[4];
    		const auto [x, y] = extractData<int, int>(parts[2], pattern);
    		if (!name_to_id.contains(rel_name)) {
    			name_to_id[rel_name] = id;
    			id++;
    		}
    		locs.emplace_back(
    			LocationType::RELATIVE,
    			name_to_id[name],
    			name_to_id[rel_name],
    			-1,
    			Vec2i(x, y)
    		);
    	}
    }

	const auto id_to_name = invertMap(name_to_id);

	// build equations
	std::vector<Equation> eqs;
	for (const auto & loc : locs) {
		if (loc.type == LocationType::EQUAL) {
			std::unordered_map<int, int64_t> coeffs{};
			coeffs[loc.n1] = 1;
			coeffs[loc.n2] = -1;
			eqs.emplace_back(
				std::move(coeffs),
				Vec2d{}
			);
		} else if (loc.type == LocationType::RELATIVE) {
			std::unordered_map<int, int64_t> coeffs{};
			coeffs[loc.n] = 1;
			coeffs[loc.n1] = -1;
			eqs.emplace_back(
				std::move(coeffs),
				loc.v
			);
		} else if (loc.type == LocationType::MIDDLE) {
			std::unordered_map<int, int64_t> coeffs{};
			coeffs[loc.n] = -2;
			coeffs[loc.n1] = 1;
			coeffs[loc.n2] = 1;
			eqs.emplace_back(
				std::move(coeffs),
				Vec2d{}
			);
		}
	}

	// replace coeffs with rhs if possible
	for (const auto& [c, rhs] : v) {
		replaceCoeffWithRHS(eqs, c, rhs);
	}

	const auto num_ids = id;
	int offset = 0;
	for (int i = 1; i < num_ids; i++) {
		if (v.contains(i)) continue;
		int a = findRowWithCoeff(eqs, i);
		if (a == -1) {
			// if (!v.contains(i)) {
			// 	std::cout << "not solvable: " << id_to_name.at(i) << std::endl;
			// }
			continue;
		}
		// order rows
		std::swap(eqs[a], eqs[offset]);
		a = offset;
		offset++;

		const auto a_s = eqs[a].coeffs[i];
		const auto a_rhs = eqs[a].rhs;

		// subtract a from all rows where coeff i appears
		for (int b = a+1; b < eqs.size(); b++) {
			auto& eq_b = eqs[b];
			if (!eq_b.coeffs.contains(i)) continue;

			const auto b_s = eq_b.coeffs[i];

			// get factor for a & b
			const auto lcm_s = lcm(std::abs(a_s), std::abs(b_s));
			const auto a_m = lcm_s / a_s;
			auto b_m = lcm_s / b_s;
			if (a_s * a_m != b_s * b_m) { //
				b_m = -b_m;
			}

			// multiply row
			eq_b.rhs *= b_m;
			for (const auto &j: eq_b.coeffs | std::views::keys) {
				eq_b.coeffs[j] *= b_m;
			}
			// subtract a
			eq_b.rhs -= a_m * a_rhs;
			for (const auto& [c, s] : eqs[a].coeffs) {
				if (eq_b.coeffs.contains(c)) {
					eq_b.coeffs[c] -= s * a_m;
				} else {
					eq_b.coeffs[c] = -s * a_m;
				}
			}

			// erase 0s from eq_b
			int c_count = 0;
			std::vector<int> to_erase{};
			for (const auto& [c, s] : eq_b.coeffs) {
				if (s == 0) {
					to_erase.push_back(c);
				} else {
					c_count++;
				}
			}
			for (const auto c : to_erase) {
				eq_b.coeffs.erase(c);
			}

			// only 1 coeff left => mark as solved & remove from others
			if (c_count == 1) {
				const int c = eq_b.coeffs.begin()->first;
				const int64_t s = eq_b.coeffs.begin()->second;
				const Vec2d rhs = eq_b.rhs / s;
				if (v.contains(c) && v[c] != rhs) {
					std::cout << "contradiction: two different values for same variable!" << std::endl;
				} else {
					v[c] = rhs;
				}
				replaceCoeffWithRHS(eqs, c, rhs);
			}
		}

		std::vector<int> zero_rows{};
		for (int j = 0; j < eqs.size(); j++) {
			if (!eqs[j].coeffs.empty()) continue;
			// if (eqs[j].rhs.x() != 0 || eqs[j].rhs.y() != 0) {
			// 	spdlog::error("found non-zero rhs in zero row!");
			// }
			zero_rows.push_back(j);
		}
	}

	bool found_one = false;
	do {
		found_one = false;
		for (auto & eq : eqs) {
			if (eq.coeffs.size() != 1) continue;

			found_one = true;
			int c = eq.coeffs.begin()->first;
			int64_t s = eq.coeffs.begin()->second;
			Vec2i rhs = eq.rhs / s;
			if (!v.contains(c)) {
				v[c] = rhs;
			}
			eq.coeffs.clear();
			replaceCoeffWithRHS(eqs, c, rhs);
		}
	} while (found_one);

	validate(locs, v, id_to_name);

	const auto x = v.at(name_to_id[target]);
	std::cout << x.x() << ',' << x.y() << std::endl;
	return x;
}

int main(int argc, char** argv) {
    auto runner = Runner<Vec2i, std::string>(solve, 2026, 7);
	runner.setResultTransformation([](const Vec2i& v) {
		return std::to_string(v.x()) + ',' + std::to_string(v.y());
	});
    runner.addTestFile("t1.txt", Vec2d{10185, 13797}, "SHOVEL");
    runner.addTestFile("i1.txt", Vec2d{10473, 16877}, "SHOVEL");

    runner.addInputFile("i1.txt", "X");

	// -151239,-136554 wrong
	// -152568,-141344 wrong
	// 19085,16533 wrong

    runner.run();
}