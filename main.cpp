#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <string>
#include <queue>
#include <thread>
#include <type_traits>
#include <unordered_map>


class ThreadPool {
private:
    std::atomic<bool> stop = false; // остановка
    
    std::mutex queMutex; // для контроля общих данных
    std::queue<std::function<void()>> task; // пул не должен знать, что он выполняеть, а просто делать это


    std::condition_variable cv; // для ожидания потоков без потребления ресурсов

    std::vector<std::thread> workers; // потоки
   

public:
    explicit ThreadPool(size_t countThread); // только явное преобразование
    ~ThreadPool();

    /*
    std::future - предоставляет механизм для получения результатов вычислений 
    invoke_result_t c t для более того, что бы не явно указывать type
    && - универсальная ссылка в отличие от &
    */

    template<class F, class... Args> // с вардическим шаблоном, принимающий произвольное количество аргуметов
    auto enqueue (F&& f, Args&&... args) -> std::future<typename  std::invoke_result_t<F, Args...>>;
    
};


inline ThreadPool::ThreadPool(size_t countThread) : stop(false) {
    for (size_t i = 0; i < countThread; i++) {
        workers.emplace_back([this] {
            for(;;) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(this -> queMutex); // привыходе из зоны сам разблокирует
                    cv.wait(lock, [this] {
                        return (this -> stop || !(this -> task.empty()));
                    });
                    if (this -> stop && this -> task.empty()) return;
                    task = std::move(this -> task.front());
                    this -> task.pop();
                }
                task();
            }
        });
    }
}


std::unordered_map<std::string, int> result;

std::queue<std::string> scan_dir(const std::string& start_dir) {
    // потом все равно менять))
    std::queue<std::string> res;

    for (const auto& f : std::filesystem::recursive_directory_iterator(start_dir)) {
        if (f.is_regular_file()){
            res.push(f.path().string());
        }
    }
    return res;
}

void read_from_file(const std::string& file) {
    std::ifstream r(file);
    std::string word = " ";

    if (r.is_open()) {
        while (r >> word) {
            if (result.count(word)) {
                result[word] += 1;    
            }
            else {
                result[word] = 1;
            }
        }
    }
    
}

int main() {
    std::queue<std::string> que = scan_dir("/home/emochka/Behemoth/");

    while (!que.empty()) {
        read_from_file(que.front());
        que.pop();
    }

    for(auto& r :result ) {
        std::cout << r.first << " " << r.second << "\n"; 
    }
}