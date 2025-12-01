#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <future>
#include <syncstream>
#include <vector>

void process_task(const std::string& name, int duration_sec) {
    std::this_thread::sleep_for(std::chrono::seconds(duration_sec));

    std::osyncstream(std::cout) << name << " finished (" << duration_sec << "s)"<<"\n";
}

void slow(const std::string& name) {
    process_task(name, 7);
}

void quick(const std::string& name) {
    process_task(name, 1);
}

void work() {
    std::cout << "Main thread ID: " << std::this_thread::get_id() << "\n";
    std::cout << "Starting work...\n";

    auto start_time = std::chrono::high_resolution_clock::now();
    auto f_a1 = std::async(std::launch::async, slow, "A1");
    auto f_a2 = std::async(std::launch::async, slow, "A2");

    quick("A3");
    quick("A4");
    quick("C");
    f_a1.get();
    f_a2.get();

    quick("B");

    quick("D");

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::osyncstream(std::cout) << "Work is done! Total time: " << elapsed.count() << " seconds.\n";
}

int main() {
    work();
    return 0;
}