#include <utils.h>

/**
 * @param idx 0-indexed
 */
int64_t getIdxReverse(int64_t idx, int seed_len) {
	if (idx < seed_len) return idx;
	// if idx is 0-zero indexed. returns step as 0-indexed
	const double approx_step = std::sqrt(2.0 * static_cast<double>(idx) - 2.0 * seed_len + 0.25) - 0.5;
	// idx was generated in that step
	const auto step = static_cast<int64_t>(approx_step);
	// start of that step
	const auto step_start = seed_len + step * (step+1) / 2;
	// offset of idx in step
	const auto offset = idx - step_start;

	const auto prev_idx = step + step - offset;

	return getIdxReverse(prev_idx, seed_len);
}

std::string solve(const std::string &input, const bool add_100_trillion) {
	const auto lines = split(input, "\n");
	const std::string seed = lines[0].substr(6);
	const int64_t pwd_start = std::stoll(lines[1].substr(16)) + (add_100_trillion ? 100000000000000 : 0);
	const int64_t pwd_len = std::stoi(lines[2].substr(17));

	std::string result;
	for (int64_t i = pwd_start-1; i < pwd_start+pwd_len-1; i++) {
		const auto org_idx = getIdxReverse(i, seed.size());
		result += seed[org_idx];
	}

	return result;
}

int main(int argc, char** argv) {
	auto runner = Runner<std::string, bool>(solve, 2026, 8);
	runner.addTestFile("t1.txt", "dceacbed", false);
	runner.addTestFile("t1.txt", "edebcaac", true);

	runner.addInputFile("i1.txt", true);

	runner.run();
}