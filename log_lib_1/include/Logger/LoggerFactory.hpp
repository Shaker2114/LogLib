#pragma once

#include <type_traits>
#include <memory>

#include <BaseLogger.hpp>

namespace logger {

class LoggerFactory {
public:
	template <typename Lt, typename... Args>
	static std::unique_ptr<details::BaseLogger> create(Args&&... args) {
		static_assert(std::is_base_of_v<details::BaseLogger, Lt>,
			"Lt must derive from details::BaseLogger");

		return std::make_unique<Lt>(std::forward<Args>(args)...);
	}
};

} // namespace logger
