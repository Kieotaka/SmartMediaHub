#ifndef SMH_PARALLEL_GREP_H
#define SMH_PARALLEL_GREP_H

#include <cstddef>
#include <string>
#include <vector>

namespace smh {

struct GrepMatch {
    std::string file_path;
    std::size_t line_number;
    std::string line;
};

class ParallelGrep {
public:
    static std::vector<GrepMatch> search(
        const std::vector<std::string>& files,
        const std::string& pattern,
        std::size_t thread_count = 0
    );
};

} // namespace smh

#endif // SMH_PARALLEL_GREP_H
