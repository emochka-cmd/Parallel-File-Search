#include <filesystem>
#include <iostream>
#include <string>
#include <queue>

std::queue<std::string> scan_dir(const std::string& start_dir) {
    std::queue<std::string> res;

    for (const auto& f : std::filesystem::recursive_directory_iterator(start_dir)) {
        if (f.is_regular_file()){
            res.push(f.path().string());
        }
    }
    return res;
}


int main() {
    std::queue<std::string> que = scan_dir("/home/emochka/Behemoth/");

    while (!que.empty()) {
        std::cout << que.front() << "\n";
        que.pop();
    }
}