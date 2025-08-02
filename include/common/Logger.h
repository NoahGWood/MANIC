#pragma once
#include <memory>
#include <spdlog/spdlog.h>

namespace MANIC
{
    class Logger {
        public:
            static void Init();
            inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
            inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }
        private:
            static std::shared_ptr<spdlog::logger> s_CoreLogger;
            static std::shared_ptr<spdlog::logger> s_ClientLogger;
    };
} // namespace MANIC

#define CORE_TRACE(...) MANIC::Logger::GetCoreLogger()->trace(__VA_ARGS__)
#define CORE_INFO(...) MANIC::Logger::GetCoreLogger()->info(__VA_ARGS__)
#define CORE_WARN(...) MANIC::Logger::GetCoreLogger()->warn(__VA_ARGS__)
#define CORE_ERROR(...) MANIC::Logger::GetCoreLogger()->error(__VA_ARGS__)
#define CORE_CRITICAL(...) MANIC::Logger::GetCoreLogger()->critical(__VA_ARGS__)
// Client logging macros (user logs)
#define TRACE(...) MANIC::Logger::GetClientLogger()->trace(__VA_ARGS__)
#define INFO(...) MANIC::Logger::GetClientLogger()->info(__VA_ARGS__)
#define WARN(...) MANIC::Logger::GetClientLogger()->warn(__VA_ARGS__)
#define ERROR(...) MANIC::Logger::GetClientLogger()->error(__VA_ARGS__)
#define CRITICAL(...) MANIC::Logger::GetClientLogger()->critical(__VA_ARGS__)

#define CORE_FATAL(...) \
    do { \
        MANIC::Logger::GetCoreLogger()->critical(__VA_ARGS__); \
        std::exit(-1); \
    } while(0)

#define FATAL(...) \
    do { \
        MANIC::Logger::GetCoreLogger()->critical(__VA_ARGS__); \
        std::exit(-1); \
    } while(0)
