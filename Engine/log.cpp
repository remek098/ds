#include "log.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <vector>

namespace ds {
static std::shared_ptr<spdlog::logger> s_Logger;

void
Log::Init() {
    std::vector<spdlog::sink_ptr> sinks;

    // 1. Thread-safe colored console sink
    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    consoleSink->set_pattern("%^[%T] [%t] [%n] %v%$");
    sinks.push_back(consoleSink);

    // 2. Thread-safe file sink (true = truncate/overwrite console.log on each run)
    auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("console.log", true);
    fileSink->set_pattern("[%Y-%m-%d %T.%e] [%t] [%l] [%n] %v");
    sinks.push_back(fileSink);

    // Combine both sinks into one thread-safe logger
    s_Logger = std::make_shared<spdlog::logger>("DS_ENGINE", sinks.begin(), sinks.end());
    spdlog::register_logger(s_Logger);

    s_Logger->set_level(spdlog::level::trace);
    s_Logger->flush_on(spdlog::level::err); // Immediately flush file buffer on errors/crashes
}

void
Log::Shutdown() {
    if (s_Logger) {
        s_Logger->flush();
    }
    spdlog::shutdown();
    s_Logger.reset();
}

void
Log::Info(std::string_view msg) {
    if (s_Logger) s_Logger->info(msg);
}
void
Log::Warn(std::string_view msg) {
    if (s_Logger) s_Logger->warn(msg);
}
void
Log::Error(std::string_view msg) {
    if (s_Logger) s_Logger->error(msg);
}
} // namespace ds