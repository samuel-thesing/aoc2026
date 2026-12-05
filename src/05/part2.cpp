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

void permutate(const std::vector<Op>& ops, const uint64_t num, std::queue<uint64_t>& queue) {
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
		if (num == new_num || new_num >= 10000) continue;
		queue.emplace(new_num);
	}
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

	// had to switch to queue because of stack overflow
	uint64_t result = 0;
	std::unordered_set<uint64_t> visited;
	std::queue<uint64_t> queue;
	queue.emplace(0);
	while (!queue.empty()) {
		uint64_t num = queue.front();
		queue.pop();
		if (visited.contains(num)) continue;
		visited.insert(num);
		result += num;
		permutate(ops, num, queue);
	}

	return result;
}

int main(int argc, char** argv) {
    auto runner = Runner<uint64_t>(solve, 2026, 1);
    runner.addTestFile("t1.txt", 35332647ull);

    runner.addInputFile("i1.txt");

    runner.run();
}