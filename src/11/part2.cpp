#include <utils.h>

enum class OperationType {
	PLUS,
	SUBTRACT_FROM,
};

struct Operation {
	OperationType type;
	int64_t num;
	char compare = ' ';
	int64_t compare_num = 0;
};

struct Range { // inclusive
	int64_t start;
	int64_t end;
	int64_t count;
};

bool checkComparison(const Operation& op, int64_t value) {
	if (op.compare == '<') {
		return value < op.compare_num;
	}
	return value > op.compare_num;
}

Range applyOp(const Operation& op, const Range& range) {
	if (op.type == OperationType::PLUS) {
		return {
			range.start + op.num,
			range.end + op.num,
			range.count
		};
	}
	return { // always inverts start & end
		op.num - range.end,
		op.num - range.start,
		range.count
	};
}

std::vector<Range> mergeRanges(const std::vector<Range>& ranges) {
	std::vector<int64_t> points;
	for (const auto& r : ranges) {
		points.emplace_back(r.start);
		points.emplace_back(r.end+1);
	}

	std::ranges::sort(points);
	points.erase(std::unique(points.begin(), points.end()), points.end());

	std::vector<Range> result;
	for (int i = 0; i < points.size()-1; i++) {
		int64_t count = 0;
		for (const auto& r : ranges) {
			if (r.start <= points[i] && points[i+1]-1 <= r.end) {
				count += r.count;
			}
		}

		result.emplace_back(
			points[i],
			points[i+1]-1,
			count
		);
	}

	return result;
}

int64_t solve(const std::string &input) {
	std::vector<Operation> operations;
	auto lines = split(input, "\n");

	for (int j = 0; j < lines.size(); ++j) {
		auto l = lines[j].substr(6);
		Operation op;

		auto pos_if = l.find("if");
		if (pos_if != std::string::npos) {
			int64_t i = std::stoll(l.substr(pos_if + 9));
			op.compare_num = i;
			op.compare = l[pos_if + 7];
			if (op.compare != '>' && op.compare != '<') {
				spdlog::error("could not compare using '{}' at idx {} (line {})", op.compare, pos_if+7, j);
				return -1;
			}
			l = l.substr(0, pos_if);
		}

		if (l[0] == 'a') { // acc + X
			int64_t i = std::stoll(l.substr(6));
			op.num = i;
			op.type = OperationType::PLUS;
		} else { // X - acc
			auto pos_a = l.find('a');
			if (pos_a == std::string::npos) {
				spdlog::error("could not find 'a' in '{}' (line {})", l, j);
				return -1;
			}

			int64_t i = std::stoll(l.substr(0, pos_a - 3));
			op.num = i;
			op.type = OperationType::SUBTRACT_FROM;
		}

		operations.push_back(op);
	}

	std::vector<Range> ranges = {
		{
			-std::numeric_limits<int64_t>::max() / 8,
			std::numeric_limits<int64_t>::max() / 8,
			1
		}
	};

	std::vector<Range> new_ranges{};
	for (const auto& op : operations) {
		new_ranges.clear();
		// apply op to ranges
		for (const auto& range : ranges) {
			if (op.compare != ' ') {

				const bool bl = checkComparison(op, range.start);
				const bool br = checkComparison(op, range.end);
				if (bl != br) { // check if range needs to be split
					const int64_t cut_point = op.compare == '<' ? op.compare_num : (op.compare_num + 1);
					auto rl = Range{
						range.start,
						cut_point-1,
						range.count
					};
					auto rr = Range{
						cut_point,
						range.end,
						range.count
					};
					if (bl) {
						rl = applyOp(op, rl);
					} else {
						rr = applyOp(op, rr);
					}
					new_ranges.emplace_back(rl);
					new_ranges.emplace_back(rr);
				} else if (bl) { // apply op to whole range
					new_ranges.emplace_back(applyOp(op, range));
				} else { // otherwise don't apply at all
					new_ranges.emplace_back(range);
				}
			} else {
				new_ranges.emplace_back(applyOp(op, range));
			}
		}

		// merge ranges
		ranges = mergeRanges(new_ranges);
	}

	for (const auto& r : ranges) {
		if (r.start <= 2026 && 2026 <= r.end) {
			return r.count;
		}
	}

	spdlog::warn("No range covering 2026 was found");
	return 0;
}

int main(int argc, char** argv) {
	auto runner = Runner<int64_t>(solve, 2026, 11);
	runner.addTestFile("t2.txt", 2);
	runner.addTestFile("t1.txt", 40);

	runner.addInputFile("i1.txt");

	runner.run();
}