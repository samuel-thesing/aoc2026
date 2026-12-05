#include <utils.h>

enum class OpType {
	Append,
	Multiply,
	Divide,
	Replace,
	Oct,
	Backspace
};

struct Op {
	OpType type;
	uint64_t num1 = 0;
	uint64_t num2 = 0;
};

uint64_t toOct(uint64_t num) {
	uint64_t result = 0;
	uint64_t pow = 1;
	while (num > 0) {
		result += pow * (num & 0b111);
		pow *= 10;
		num >>= 3;
	}
	return result;
}

uint64_t replace(const uint64_t from, const uint64_t to, uint64_t num) {
	if (from == 0 && num == 0) {
		return to;
	}

	uint64_t result = 0;
	uint64_t pow = 1;
	while (num != 0) {
		const auto rest = num % 10;
		if (rest == from) {
			result += pow * to;
		} else {
			result += pow * rest;
		}
		num /= 10;
		pow *= 10;
	}
	return result;
}

uint64_t permutate(const std::vector<Op>& ops, std::unordered_map<uint64_t, uint8_t>& visited,
	const uint64_t count_pressed, const uint64_t num) {
	uint64_t result = 0;

	auto it = visited.find(num);
	if (it == visited.end()) {
		visited.emplace(num, count_pressed);
		result += num;
		if (count_pressed >= 3) return result;
	} else if (it->second > count_pressed) {
		it->second = count_pressed;
	} else {
		return 0;
	}

	for (const auto& op : ops) {
		uint64_t new_num;
		switch (op.type) {
			case OpType::Append: {
				new_num = num * 10 + op.num1;
				break;
			}
			case OpType::Multiply: {
				new_num = num * op.num1;
				break;
			}
			case OpType::Divide: {
				new_num = num / op.num1;
				break;
			}
			case OpType::Replace: {
				new_num = replace(op.num1, op.num2, num);
				break;
			}
			case OpType::Oct: {
				new_num = toOct(num);
				break;
			}
			case OpType::Backspace: {
				new_num = num / 10;
				break;
			}
		}
		if (num == new_num) continue;
		result += permutate(ops, visited, count_pressed+1, new_num);
	}

	return result;
}

uint64_t solve(const std::string &input) {
    std::vector<Op> ops;

	auto parts = split(input.substr(1, input.size()-2), "] [");
    for (const auto& part : parts) {
    	if (part[0] == '*') {
    		uint64_t i = std::stoull(part.substr(1));
    		ops.push_back(Op{OpType::Multiply, i});
    	} else if (part[0] == '/') {
    		uint64_t i = std::stoull(part.substr(1));
    		ops.push_back(Op{OpType::Divide, i});
    	} else if (part == "oct") {
    		ops.push_back(Op{OpType::Oct});
    	} else if (part == "bksp") {
    		ops.push_back(Op{OpType::Backspace});
    	} else if (part.find('>') != std::string::npos) {
    		auto arrow_end = part.find('>');
    		uint64_t i = std::stoull(part.substr(0, arrow_end-1));
    		uint64_t j = std::stoull(part.substr(arrow_end+1));
    		ops.push_back(Op{OpType::Replace, i, j});
    	} else {
    		uint64_t i = std::stoull(part);
    		ops.push_back(Op{OpType::Append, i});
    	}
    }

	std::unordered_map<uint64_t, uint8_t> visited;
	const uint64_t result = permutate(ops, visited, 0, 0);

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<uint64_t>(solve, 2026, 1);
    runner.addTestFile("t1.txt", 4268ull);

    runner.addInputFile("i1.txt");

    runner.run();
}