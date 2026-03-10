#include <fstream>
#include <unordered_map>
#include <chrono>
#include <iomanip>
#include <sstream>

class StatsFileWriter {
public:
    explicit StatsFileWriter(const std::string& path)
        : file_(path, std::ios::app)
    {}

    template<typename StatsMap>
    void write(const StatsMap& stats)
    {
        if(stats.empty()) return;

        file_ << "timestamp=" << now_iso8601() << "\n";

        for (const auto& [symbol, s] : stats)
        {
            if (s.isEmpty()) continue;

            file_
                << "symbol=" << symbol
                << " " << s
                << "\n";
        }

        file_ << "\n";
        file_.flush();
    }

private:
    std::ofstream file_;

    static std::string now_iso8601()
    {
        using namespace std::chrono;

        auto now = system_clock::now();
        std::time_t tt = system_clock::to_time_t(now);

        std::tm tm{};
        gmtime_r(&tt, &tm);

        std::ostringstream ss;
        ss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
        return ss.str();
    }
};