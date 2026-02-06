#include <filesystem>
#include <iostream>
#include <queue>

std::queue<std::string> get_all_files(std::string& start_dir) {
    std::queue<std::string> files;

     for (const auto & f : std::filesystem::directory_iterator(start_dir)) {
        if (f.is_regular_file()) {
            files.push(f.path().string());
        }
     } 
    
    return files;
}


int main() {
    std::queue<std::string> files;
    
    std::string dir = "/home/emochka/";

    files = get_all_files(dir);

    while (!files.empty()) {
        std::cout << files.front() << "\n";
        files.pop();
    }

} 