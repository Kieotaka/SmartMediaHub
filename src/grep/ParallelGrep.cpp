#include "grep/ParallelGrep.h"

#include <algorithm>
#include <fstream>
#include <mutex>
#include <queue>
#include <thread>

namespace smh {

std::vector<GrepMatch> ParallelGrep::search(
    const std::vector<std::string>& files,
    const std::string& pattern,
    std::size_t thread_count
) {
    std::vector<GrepMatch> results;

    if (files.empty() || pattern.empty()) {
        return results;
    }

    std::queue<std::string> file_queue;

    for (const auto& file : files) {
        file_queue.push(file);
    }

    std::mutex queue_mutex;
    std::mutex results_mutex;

    if (thread_count == 0) {
        thread_count = std::thread::hardware_concurrency();
    }

    if (thread_count == 0) {
        thread_count = 1;
    }

    thread_count = std::min(thread_count, files.size());

    auto worker = [&]() {
        while (true) {
            std::string file_path;

            {
                std::lock_guard<std::mutex> lock(queue_mutex);

                if (file_queue.empty()) {
                    return;
                }

                file_path = file_queue.front();
                file_queue.pop();
            }

            std::ifstream file(file_path);

            if (!file.is_open()) {
                continue;
            }

            std::string line;
            std::size_t line_number = 0;

            while (std::getline(file, line)) {
                ++line_number;

                if (line.find(pattern) != std::string::npos) {
                    GrepMatch match{
                        file_path,
                        line_number,
                        line
                    };

                    std::lock_guard<std::mutex> lock(results_mutex);
                    results.push_back(std::move(match));
                }
            }
        }
    };

    std::vector<std::thread> workers;
    workers.reserve(thread_count);

    for (std::size_t i = 0; i < thread_count; ++i) {
        workers.emplace_back(worker);
    }

    for (auto& thread : workers) {
        thread.join();
    }

    std::sort(
        results.begin(),
        results.end(),
        [](const GrepMatch& a, const GrepMatch& b) {
            if (a.file_path != b.file_path) {
                return a.file_path < b.file_path;
            }

            return a.line_number < b.line_number;
        }
    );

    return results;
}

} // namespace smh
