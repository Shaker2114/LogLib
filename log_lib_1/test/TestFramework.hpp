#pragma once

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace test {

struct TestCase {
	std::string name;
	std::function<void()> function;
};

inline std::vector<TestCase>& registry() {
	static std::vector<TestCase> tests;
	return tests;
}

class registerTest {
public:
	registerTest(std::string name, std::function<void()> function) {
		registry().push_back({
			std::move(name),
			std::move(function)}
	);
}
};

inline std::size_t passed = 0;
inline std::size_t failed = 0;

inline void check(bool condition, std::string_view expression, std::string_view test_name, int line) {
	if (condition) {
		return;
	}

	std::cerr
		<< "[FAILED] " << test_name
		<< " | line " << line
		<< " | " << expression << '\n';

	throw std::runtime_error("test assertion failed");
}

inline int runAllTests() {
	for(const auto& testCase : registry()) {
		try {
			testCase.function();

			++passed;
			std::cout << "[PASSED] " << testCase.name << '\n';
		}
		catch (const std::exception& ex) {
			++failed;

			std::cerr << "[FAILED] " << testCase.name << ": " << ex.what() << '\n';
		}
		catch (...) {
			++failed;
			std::cerr << "[FAILED] " << testCase.name << ": unknown exception\n";
		}
	}

	std::cout << "\nTests passed: " << passed
			  << "\nTests failed: " << failed << '\n';

	return test::failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

} // namespace test

#define TEST_CHECK(expr) \
	::test::check(static_cast<bool>(expr), #expr, __func__, __LINE__)

#define TEST_CASE(name) 						   \
	static void name(); 						   \
	namespace { 								   \
	const test::registerTest testRegister_##name { \
		#name,									   \
		name 									   \
	}; 											   \
	}											   \
	static void name()
