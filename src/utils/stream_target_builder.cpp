#include "stream_target_builder.hpp"

std::string StreamTargetBuilder::build(const std::vector<std::string> &streams)
{
    std::string url = "/stream?streams=";

    for (size_t i = 0; i < streams.size(); ++i)
    {
        url += streams[i];
        if (i != streams.size() - 1)
            url += "/";
    }

    return url;
}