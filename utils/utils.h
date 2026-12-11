#ifndef UTILS_H
#define UTILS_H

#include <regex>
#include <queue>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <memory>
#include <math.h>
#include <unordered_map>
#include <unordered_set>
#include <array>
#include <deque>
#include <filesystem>
#include <set>
#include <map>
#include <iostream>
#include <functional>
#include <sstream>
#include <numeric>

#ifdef _WIN32
#define NOMINMAX
#define NOGDI
#include <windows.h>
#endif

#include <spdlog/spdlog.h>

#include "Matrix.h"


/* ====================================================================================================
 * Typedefs
 */
template <typename Value>
using Table = std::vector<std::vector<Value>>;

template <typename Key, typename Value>
using NamedTable = std::unordered_map<Key, std::unordered_map<Key, Value>>;

/* ====================================================================================================
 * Structs
 */
struct Point {
	int x;
	int y;
};

template<>
struct std::hash<Point> {
	size_t operator()(const Point& point) const {
		return static_cast<size_t>(point.x) ^ (static_cast<size_t>(point.y) << 32);
	}
};

/* ====================================================================================================
 * Whitespace Correction
 */

/**
 * fills the left side of a string to the given length using the filler character
 * @param s string to be filled
 * @param len length to be filled to
 * @param filler char used to fill the string - default space
 * @return filled string
 */
std::string padLeft(const std::string& s, int len, char filler = ' ');

/**
 * fills the right side of a string to the given length using the filler character
 * @param s string to be filled
 * @param len length to be filled to
 * @param filler char used to fill the string - default space
 * @return filled string
 */
std::string padRight(const std::string& s, int len, char filler = ' ');
std::string padCenter(const std::string& s, int len, char filler = ' ');

std::string repeat(char c, int n);

/**
 * trims whitespace (recognized using
 * std::isspace()) from both ends of the string
 * @param s string to be trimmed
 * @return trimmed string
 */
std::string trim(std::string s);

std::string replaceAll(const std::string& str, const std::string& pattern, const std::string& replace);
std::string replaceRegex(const std::string& str, const std::regex& pattern, const char* replace);
std::string replaceRegexAll(const std::string& str, const std::regex& pattern, const char* replace);

size_t findNth(const std::string& str, const std::string& pattern, size_t n);
size_t findNth(const std::string& str, const std::regex& pattern, size_t n);

std::optional<std::string> replaceNth(const std::string& str, const std::string& pattern, std::string replace, int n);

/* ====================================================================================================
 * Logging
 */
void initLogger();

/* ====================================================================================================
 * Reading Data
 */
/**
 * Reads file
 * @param filename
 * @return content
 * @throws 0xDEAD If file could not be found or opened
 */
std::string readFile(const std::string& filename);

std::vector<std::string> splitLines(const std::string& s);

/* ====================================================================================================
 * Printing Data
 */
/**
 * Prints a 2d unordered_map
 * @param mat data to print
 * @param keyFormatter transformation function for key-values
 * @param valueFormatter transformation function for data-values
 */
template<typename Key, typename Value>
void printAdjacencyMatrix(const NamedTable<Key, Value>& mat,
	std::function<std::string(Key)> keyFormatter, std::function<std::string(Value)> valueFormatter) {

	std::set<Key> keys;
	int max_key_len = 0;
	for (const auto& [key, row] : mat) {
		keys.emplace(key);
		max_key_len = std::max(max_key_len, (int)(keyFormatter(key).size()));
		for (const auto& [key2, _] : row) {
			keys.emplace(key2);
			max_key_len = std::max(max_key_len, (int)(keyFormatter(key2).size()));
		}
	}

	int keyCounter = 0;
	std::unordered_map<Key, int> keyIdx;
	for (const auto& key : keys) {
		keyIdx.emplace(key, keyCounter);
		keyCounter++;
	}

	std::vector<std::vector<std::string>> values;
	for (int i = 0; i < keyCounter; i++) {
		values.emplace_back(keyCounter, padLeft("-", max_key_len) + "  ");
	}

	for (const auto& [key, row] : mat) {
		const auto x = keyIdx.find(key);
		for (const auto& [key2, value] : row) {
			const auto y = keyIdx.find(key2);
			values[x->second][y->second] = padLeft(valueFormatter(value), max_key_len) + "  ";
		}
	}

	std::cout << padRight("", max_key_len);
	for (const auto& key : keys) {
		std::cout << "  " << padRight(std::string(key), max_key_len);
	}
	std::cout << std::endl;

	for (const auto& [key, row] : mat) {
		std::cout << padRight(std::string(key), max_key_len) << "  ";
		const auto idx = keyIdx.find(key);
		for (const auto& value : values[idx->second]) {
			std::cout << value;
		}
		std::cout << std::endl;
	}
}

void printMap(const std::vector<std::vector<int>>& map, int padLen);

/* ====================================================================================================
 * Splitting
 */

template<typename T>
T stringToGeneric(std::string s) {
	spdlog::critical("No implementation for generating this generic");
	std::exit(0xDEAD);
}

template<>
inline std::string stringToGeneric<std::string>(std::string s) {
	return s;
}

template<>
inline int stringToGeneric<int>(std::string s) {
	return std::stoi(s);
}

template<>
inline long stringToGeneric<long>(std::string s) {
	return std::stol(s);
}

template<>
inline double stringToGeneric<double>(std::string s) {
	return std::stod(s);
}

template<>
inline char stringToGeneric<char>(std::string s) {
	return s[0];
}
template<>
inline long long stringToGeneric<long long>(std::string s) {
	return std::stoll(s);
}


/**
 *	Splits a given string at the given delimiter and trims the parts
 *	@param s string to be split
 *	@param delim delimiter (can be longer than 1 char)
 */
std::vector<std::string> split(const std::string& s, const std::string& delim, bool trim_parts=true);

/**
 *	Splits a given string at the given delimiter and trims the parts before converting them using the given function.
 *	@param s string to be split
 *	@param delim delimiter (can be longer than 1 char)
 *	@param fn converts parts after splitting using this function
 */
template<typename T>
std::vector<T> split(const std::string& s, const std::string& delim, std::function<T(std::string)> fn) {
	auto splitted = split(s, delim);
	auto result = std::vector<T>();
	result.reserve(splitted.size());
	for (auto str : splitted) {
		result.emplace_back(fn(str));
	}
	return result;
}

/**
 *	Splits a given string at the given delimiter and trims the parts before converting them to the generic type using the stringToGeneric function.
 *	@param s string to be split
 *	@param delim delimiter (can be longer than 1 char)
 *	@param fn converts parts after splitting using this function
 */
template<typename T>
std::vector<T> split(const std::string& s, const std::string& delim) {
	auto splitted = split(s, delim);
	auto result = std::vector<T>();
	result.reserve(splitted.size());
	for (auto str : splitted) {
		result.emplace_back(stringToGeneric<T>(str));
	}
	return result;
}

std::vector<int> splitInt(const std::string& s, const std::string& delim);

/**
 *	Splits a given string at the first occurrence of the given delimiter and returns both parts as pair
 *	@param s string to be split
 *	@param delim delimiter (can be longer than 1 char)
 *	@param fn converts parts after splitting using this function
 */
std::pair<std::string, std::string> splitOnce(const std::string& s, const std::string& delim);

template<typename T, typename U>
std::pair<T, U> splitOnce(const std::string& s, const std::string& delim) {
	auto idx = s.find(delim);
	if (idx == std::string::npos) {
		spdlog::critical("Failed split_once");
		std::exit(0xDEAD);
	}

	return {
		stringToGeneric<T>(s.substr(0, idx)),
		stringToGeneric<U>(s.substr(idx + delim.size()))
	};
}

template<typename T>
std::pair<T, T> splitOnce(const std::string& s, const std::string& delim, std::function<T(std::string)> fn) {
	auto idx = s.find(delim);
	if (idx == std::string::npos) {
		spdlog::critical("Failed split_once");
		std::exit(0xDEAD);
	}

	return {
		fn(s.substr(0, idx)),
		fn(s.substr(idx + delim.size()))
	};
}

template<typename T, typename... Args> requires (std::is_same_v<T, Args...> && sizeof...(Args) > 1)
T max(T arg, Args... args) {
	return max(arg, max(args...));
}

template<typename T, typename U> requires (std::is_same_v<T, U>)
T max(T t, U u) {
	return t > u ? t : u;
}

template<typename T, typename... Args> requires (std::is_same_v<T, Args...> && sizeof...(Args) > 1)
T min(T arg, Args... args) {
	return min(arg, min(args...));
}

template<typename T, typename U> requires (std::is_same_v<T, U>)
T min(T t, U u) {
	return t < u ? t : u;
}

template<typename... Args, std::size_t... Indices>
std::tuple<Args...> makeTupleFromMatch(const std::smatch& match, std::index_sequence<Indices...>) {
	return std::make_tuple<Args...>(stringToGeneric<Args>(match[Indices + 1].str())...);
}

/**
 * Extracts data from a given string using a regex and converts the matches to the correct type using the generics provided
 * @tparam Args Types of the matches. A template specialization of string_to_generic must be provided
 * @param pattern regex pattern to match
 * @param s	string to be matched
 * @return tuple of the converted matches
 */
template<typename... Args>
std::tuple<Args...> extractData(std::string s, const std::regex& pattern) {
	std::smatch match;
	if (!std::regex_match(s, match, pattern)) {
		spdlog::critical("Failed to match regex for '{}'", s);
		std::exit(0xDEAD);
	}

	return makeTupleFromMatch<Args...>(match, std::index_sequence_for<Args...>{});
}

template<typename... Args>
std::vector<std::tuple<Args...>> extractDataAll(std::string s, const std::regex& pattern) {
	std::sregex_iterator iter(s.begin(), s.end(), pattern);
	std::sregex_iterator end;
	std::vector<std::tuple<Args...>> result{};
	while (iter != end) {
		std::smatch match = *iter;
		result.push_back(makeTupleFromMatch<Args...>(match, std::index_sequence_for<Args...>{}));
		++iter;
	}

	return result;
}

template<typename... Args>
std::optional<std::tuple<Args...>> extractDataOpt(std::string s, const std::regex& pattern) {
	std::smatch match;
	if (!std::regex_match(s, match, pattern)) {
		return std::nullopt;
	}

	return makeTupleFromMatch<Args...>(match, std::index_sequence_for<Args...>{});
}

std::vector<std::string> splitRegex(const std::string& s, std::regex& pattern);

template<typename T>
std::vector<std::string> splitRegex(const std::string& s, std::regex& pattern) {
	std::sregex_token_iterator iter(s.begin(), s.end(), pattern, -1);
	std::sregex_token_iterator end;
	auto result = std::vector<T>();
	for (; iter != end; ++iter) {
		result.emplace_back(stringToGeneric<T>(*iter));
	}
	return result;
}

template<typename T>
std::vector<T> splitRegex(const std::string& s, std::regex& pattern, std::function<T(std::string)> fn) {
	std::sregex_token_iterator iter(s.begin(), s.end(), pattern, -1);
	std::sregex_token_iterator end;
	auto result = std::vector<T>();
	for (; iter != end; ++iter) {
		result.emplace_back(fn(*iter));
	}
	return result;
}

std::pair<std::string, std::string> splitOnceRegex(const std::string& s, const std::regex& pattern);

template<typename T, typename U>
std::pair<T, U> splitOnceRegex(const std::string& s, const std::regex& pattern) {
	std::smatch match;
	if (!std::regex_search(s, match, pattern)) {
		spdlog::critical("Failed to find regex in '{}'", s);
		std::exit(0xDEAD);
	}

	auto match_start = match.position(0);
	auto match_end = match_start + match.length(0);

	return {
		stringToGeneric<T>(s.substr(0, match_start)),
		stringToGeneric<U>(s.substr(match_end))
	};
}

template<typename T>
std::pair<T, T> splitOnceRegex(const std::string& s, const std::regex& pattern, std::function<T(std::string)> fn) {
	std::smatch match;
	if (!std::regex_search(s, match, pattern)) {
		spdlog::critical("Failed to find regex in '{}'", s);
		std::exit(0xDEAD);
	}

	auto match_start = match.position(0);
	auto match_end = match_start + match.length(0);

	return {
		fn(s.substr(0, match_start)),
		fn(s.substr(match_end))
	};
}

std::vector<std::string> findAllRegex(const std::string& s, std::regex& pattern);

bool isDigit(char c);
bool isLowercase(char c);
bool isUppercase(char c);
bool isHex(char c);

std::string formatTime(std::chrono::duration<std::chrono::nanoseconds::rep, std::chrono::nanoseconds::period> duration);

template<typename Result, typename... Args>
struct Test {
	std::string input;
	Result expected;
	bool file;
	std::tuple<Args...> args;
};

template<typename... Args>
struct Input {
	std::string input;
	bool file;
	std::tuple<Args...> args;
};

template <typename Result, typename... Args>
class Runner {
private:
	typedef std::function<Result(std::string, Args...)> SolverFn;
	typedef std::function<std::string(Result)> ResultTransformFn;

	SolverFn solve_fn;
	ResultTransformFn result_transform_fn = nullptr;

	std::vector<Test<Result, Args...>> tests;
	std::vector<Input<Args...>> inputs;
	std::vector<Result> results;

	unsigned tests_failed;
	unsigned tests_succeeded;

public:
	Runner(SolverFn solve_fn, const int year, const int day) : solve_fn(solve_fn), tests_failed(0), tests_succeeded(0) {
#ifdef _WIN32
		SetConsoleOutputCP(CP_UTF8);
#endif
		initLogger();
		spdlog::info("==================================================");
		spdlog::info("=========== Advent of Code {} Day {} ===========", year, padLeft(std::to_string(day), 2, '0'));
		spdlog::info("==================================================");
	}

	void setResultTransformation(std::function<std::string(Result)> result_transform_fn) {
		this->result_transform_fn = result_transform_fn;
	}

	void addTestString(const std::string& input, Result expected, Args... args) {
		tests.push_back(Test<Result, Args...>(input, expected, false, {args...}));
	}

	void addTestFile(const std::string& filename, Result expected, Args... args) {
		tests.push_back(Test<Result, Args...>(filename, expected, true, {args...}));
	}

	void addInputString(const std::string& input, Args... args) {
		inputs.push_back(Input<Args...>(input, false, {args...}));
	}

	void addInputFile(const std::string& filename, Args... args) {
		inputs.push_back(Input<Args...>(filename, true, {args...}));
	}

	bool runTest(const Test<Result, Args...>& test) {
		auto input = test.input;
		if (test.file) {
			input = readFile(input);
		}
		Result result = std::apply(
			[&](auto&&... args) -> Result {
				return solve_fn(input, args...);
			},
			test.args
		);

		if (result == test.expected) {
			tests_succeeded++;
			return true;
		}

		std::stringstream expected, result_str;
		if constexpr (requires (Result t, std::ostream& os) { os << t; }) {
			expected << test.expected;
			result_str << result;
		} else {
			assert(result_transform_fn != nullptr);
			expected << result_transform_fn(test.expected);
			result_str << result_transform_fn(result);
		}

		spdlog::error("Failed Test '{}': Expected {} but got {}", test.input, expected.str(), result_str.str());

		tests_failed++;
		return false;
	}

	bool runTests() {
		if (tests.empty()) return true;

		spdlog::info("==================================================");
		spdlog::info("Running {} Test(s)", tests.size());
		spdlog::info("==================================================");

		tests_failed = 0;
		tests_succeeded = 0;

		for (auto& test : tests) {
			runTest(test);
		}

		spdlog::info("==================================================");
		spdlog::info("Test(s) Finished");
		spdlog::info("--------------------------------------------------");
		if (tests_succeeded != 0) {
			spdlog::info("Succeded: {}", tests_succeeded);
		}

		if (tests_failed != 0) {
			spdlog::error("Failed: {}", tests_failed);
		}
		spdlog::info("==================================================");

		return tests_failed == 0;
	}

	Result runInput(const Input<Args...>& input) {
		auto input_str = input.input;
		if (input.file) {
			input_str = readFile(input_str);
		}
		auto start_time = std::chrono::high_resolution_clock::now();
		Result result = std::apply(
			[&](auto&&... args) -> Result {
				return solve_fn(input_str, args...);
			},
			input.args
		);
		auto end_time = std::chrono::high_resolution_clock::now();
		auto duration =
			std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);

		std::stringstream result_str;
		if (result_transform_fn != nullptr) {
			assert(result_transform_fn != nullptr);
			result_str << result_transform_fn(result);
		} else if constexpr (requires (Result t, std::ostream& os) { os << t; }) {
			result_str << result;
		} else if constexpr (requires (Result t) { std::to_string(t); }) {
			result_str << std::to_string(result);
		} else if constexpr (requires (Result t) { std::string(t); }) {
			result_str << std::string(result);
		} else {
			spdlog::error("No way found to convert ResultType to string. Need result_transformer.");
		}

		spdlog::info("Input Finished '{}': {} ({})", input.input, result_str.str(), formatTime(duration));

		return result;
	}

	std::vector<Result> runInputs() {
		results.clear();
		for (auto& input : inputs) {
			results.emplace_back(runInput(input));
		}
		return results;
	}

	std::vector<Result> run() {
		if (!runTests()) return {};
		runInputs();
		return results;
	}
};

std::vector<size_t> findAllIdx(const std::string& s, const std::string& pattern);

template<typename T>
std::ostream& operator<< (std::ostream& os, const std::vector<T>& list) {
	os << "{ ";
	for (const T& n : list) {
		os << n << ", ";
	}
	os << "}";
	return os;
}

template<typename T>
T sum(std::vector<T> list) {
	auto sum = static_cast<T>(0);
	for (auto n : list) {
		sum += n;
	}
	return sum;
}

/**
 * create NxN vector<vector<T>>
 */
template <typename T>
std::vector<std::vector<T>> createMat(unsigned size, T fill = static_cast<T>(0)) {
	return std::vector<std::vector<T>>(size, std::vector<T>(size, fill));
}

template <typename T>
T max(std::vector<T> list) {
	T max_val = list[0];
	for (const auto& n : list) {
		max_val = max(max_val, n);
	}
	return max_val;
}

template <typename T>
T min(std::vector<T> list) {
	T min_val = list[0];
	for (const auto& n : list) {
		min_val = min(min_val, n);
	}
	return min_val;
}

enum class Dir {
	LEFT,
	RIGHT,
	UP,
	DOWN
};

Vec2i dirVec(Dir dir);

std::vector<Vec2i> allDirs();

std::vector<Vec2i> allDirsDiag();

std::string str(char c);
std::string str(int i);
std::string str(double i);
std::string str(long i);
std::string str(uint64_t i);

std::vector<size_t> findAllIdx(const std::string& s, char pattern);

size_t findNth(const std::string& s, char pattern, size_t n);

std::string replaceAll(const std::string& s, char pattern, const std::string& replace);

template<typename T>
std::vector<T> maxN(std::vector<T> list, size_t n) {
	std::sort(list.begin(), list.end(), std::greater<T>());
	if (list.size() < n) {
		return list;
	}
	return std::vector<T>(list.begin(), list.begin() + n);
}

template<typename T>
std::vector<T> minN(std::vector<T> list, size_t n) {
	std::sort(list.begin(), list.end(), std::less<T>());
	if (list.size() < n) {
		return list;
	}
	return std::vector<T>(list.begin(), list.begin() + n);
}

template<typename T>
std::set<T> setIntersection(std::set<T> a, std::set<T> b) {
	std::set<T> res{};
	std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), std::inserter(res, res.begin()));
	return res;
}

template<typename T>
std::set<T> setSymDiff(std::set<T> a, std::set<T> b) {
	std::set<T> res{};
	std::set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), std::inserter(res, res.begin()));
	return res;
}

template<typename T>
std::set<T> setDiff(std::set<T> a, std::set<T> b) {
	std::set<T> res{};
	std::set_difference(a.begin(), a.end(), b.begin(), b.end(), std::inserter(res, res.begin()));
	return res;
}

template<typename T, typename U>
std::set<T> mapKeySet(const std::map<T, U>& map) {
	std::set<T> res{};
	for (auto it = map.begin(); it != map.end(); ++it) {
		res.insert(it->first);
	}
	return res;
}

template<typename T, typename U>
std::vector<T> mapKeyList(const std::map<T, U>& map) {
	std::vector<T> res{};
	for (auto it = map.begin(); it != map.end(); ++it) {
		res.push_back(it->first);
	}
	return res;
}

template<typename T, typename U>
std::set<T> mapKeySet(const std::unordered_map<T, U>& map) {
	std::set<T> res{};
	for (auto it = map.begin(); it != map.end(); ++it) {
		res.insert(it->first);
	}
	return res;
}

template<typename T, typename U>
std::vector<T> mapKeyList(const std::unordered_map<T, U>& map) {
	std::vector<T> res{};
	for (auto it = map.begin(); it != map.end(); ++it) {
		res.push_back(it->first);
	}
	return res;
}

template<typename T, typename U>
std::unordered_map<T, U> invertMap(const std::unordered_map<U, T>& map) {
	std::unordered_map<T, U> res{};
	for (const auto& [key, value] : map) {
		res[value] = key;
	}
	return res;
}

template<typename T, typename U>
std::unordered_map<T, std::vector<U>> invertMapVec(const std::unordered_map<U, std::vector<T>>& map) {
	std::unordered_map<T, std::vector<U>> res{};
	for (const auto& [key, values] : map) {
		for (const auto& value : values) {
			auto it = res.find(value);
			if (it == res.end()) {
				res.emplace(value, std::vector<U>{key});
			} else {
				it->second.push_back(key);
			}
		}
	}
	return res;
}

template<typename T, typename U>
std::map<T, U> invertMap(const std::map<U, T>& map) {
	std::map<T, U> res{};
	for (const auto& [key, value] : map) {
		res[value] = key;
	}
	return res;
}

template<typename T, typename U>
std::map<T, std::vector<U>> invertMapVec(const std::map<U, std::vector<T>>& map) {
	std::map<T, std::vector<U>> res{};
	for (const auto& [key, values] : map) {
		for (const auto& value : values) {
			auto it = res.find(value);
			if (it == res.end()) {
				res.emplace(value, std::vector<U>{key});
			} else {
				it->second.push_back(key);
			}
		}
	}
	return res;
}

/**
 * Difference to previous element; thus size-1
 */
std::vector<int> diffs(const std::vector<int>& vec);

/**
 * v2 - v1; adapts to shorter of the two
 */
std::vector<int> diffs(const std::vector<int>& vec1, const std::vector<int>& vec2);

std::vector<std::string> rotate90c(const std::vector<std::string>& matrix);

template<typename T>
std::vector<std::vector<T>> rotate90c(const std::vector<std::vector<T>>& matrix) {
	int n = matrix.size();
	auto res = std::vector<std::vector<T>>{};
	for (int i = 0; i < n; ++i) {
		res.emplace_back(std::vector<T>{});
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			res[i].emplace_back(matrix[n-j-1][i]);
		}
	}

	return res;
}

template<typename T>
std::vector<std::vector<T>> rotate90cc(const std::vector<std::vector<T>>& matrix) {
	int n = matrix.size();
	auto res = std::vector<std::vector<T>>{};
	for (int i = 0; i < n; ++i) {
		res.emplace_back(std::vector<T>{});
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			res[i].emplace_back(matrix[j][n-i-1]);
		}
	}

	return res;
}

/**
 * check if (x,y) in bounds of [0,w] [0,h]
 */
bool inBounds(int x, int y, int w, int h);

/**
 * check if (x,y) in bounds of [0,w-bw] [0,h-bh]
 */
bool inBounds(int x, int y, int w, int h, int bw, int bh);

/**
 * Returns direction of character like <>v^ as Vec2i
 */
Vec2i arrowDir(char c);

template<typename T, typename U>
struct std::hash<std::pair<T, U>> {
	size_t operator()(const std::pair<T, U>& pair) const noexcept {
		return std::hash<T>()(pair.first) ^ std::hash<U>()(pair.second);
	}
};

template<typename... Ts>
struct std::hash<std::tuple<Ts...>> {
	size_t operator()(const std::tuple<Ts...>& tuple) const noexcept {
		return std::apply([](const auto& ... xs){ return (std::hash<Ts>()(xs) ^ ...); }, tuple);
	}
};

/**
 * Returns number of digits
 */
int numLen(long long n);

/**
 * mathematical modulo; always >= 0
 */
template<typename T>
T modMath(T a, T b) {
	return (a % b + b) % b;
}

template<typename T>
constexpr std::optional<int> leadingZeros(T n) {
	if (n == 0) return std::nullopt;
	int i = sizeof(T) * 8 -1;
	while (((1 << i) & n) == 0) --i;
	return i;
}

#endif //UTILS_H
