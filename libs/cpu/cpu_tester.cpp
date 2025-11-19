/**
 * @file cpu_tester.cpp
 * @brief Implementation of CPU peripheral tester.
 * @author Sandesh Ghimire
 * @copyright (C) Soccentric LLC. All rights reserved.
 */

#include "cpu_tester.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include <filesystem>
#include <cmath>
#include <algorithm>
#include <numeric>

namespace fs = std::filesystem;

namespace cm5_peripheral_test {

/**
 * @brief Constructs a CPU tester instance.
 *
 * Initializes the CPU tester by checking for CPU information availability
 * and retrieving initial CPU information from /proc/cpuinfo.
 */
CPUTester::CPUTester() : cpu_available_(false) {
    // Check if CPU information is available
    cpu_available_ = fs::exists("/proc/cpuinfo");
    if (cpu_available_) {
        cpu_info_ = get_cpu_info();
    }
}

/**
 * @brief Performs short verification test of CPU functionality.
 *
 * Executes a comprehensive short test that covers:
 * - CPU information retrieval and validation
 * - Basic computational benchmarking
 * - Temperature monitoring capability
 * - Multi-core functionality verification
 *
 * @return TestReport containing detailed test results and timing information.
 *
 * @note This test provides a quick assessment of CPU health and performance.
 */
TestReport CPUTester::short_test() {
    auto start_time = std::chrono::steady_clock::now();

    if (!cpu_available_) {
        return create_report(TestResult::NOT_SUPPORTED, "CPU information not available", std::chrono::milliseconds(0));
    }

    std::stringstream details;
    bool all_passed = true;

    // Test CPU info retrieval
    details << "CPU Model: " << cpu_info_.model_name << "\n";
    details << "Cores: " << cpu_info_.cores << "\n";
    details << "Architecture: " << cpu_info_.architecture << "\n";
    details << "Frequency: " << cpu_info_.frequency_mhz << " MHz\n";

    // Test basic computation
    TestResult benchmark_result = benchmark_cpu();
    details << "Benchmark: " << (benchmark_result == TestResult::SUCCESS ? "PASS" : "FAIL") << "\n";
    if (benchmark_result != TestResult::SUCCESS) all_passed = false;

    // Test temperature
    TestResult temp_result = test_temperature();
    details << "Temperature: " << (temp_result == TestResult::SUCCESS ? "PASS" : "FAIL");
    if (temp_result == TestResult::SUCCESS) {
        details << " (" << cpu_info_.temperature_c << "°C)\n";
    } else {
        details << "\n";
    }
    if (temp_result != TestResult::SUCCESS && temp_result != TestResult::NOT_SUPPORTED) all_passed = false;

    // Test multi-core
    TestResult multi_core_result = test_multi_core();
    details << "Multi-core: " << (multi_core_result == TestResult::SUCCESS ? "PASS" : "FAIL") << "\n";
    if (multi_core_result != TestResult::SUCCESS) all_passed = false;

    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    TestResult overall_result = all_passed ? TestResult::SUCCESS : TestResult::FAILURE;
    return create_report(overall_result, details.str(), duration);
}

/**
 * @brief Performs extended monitoring of CPU peripherals.
 *
 * Monitors CPU temperature over a specified duration to detect:
 * - Thermal stability issues
 * - Overheating conditions
 * - Cooling system effectiveness
 *
 * @param duration The time period over which to monitor CPU functionality.
 * @return TestReport containing monitoring results and temperature statistics.
 *
 * @note This is a long-running test that monitors thermal behavior over time.
 */
TestReport CPUTester::monitor_test(std::chrono::seconds duration) {
    auto start_time = std::chrono::steady_clock::now();

    if (!cpu_available_) {
        return create_report(TestResult::NOT_SUPPORTED, "CPU information not available", std::chrono::milliseconds(0));
    }

    TestResult result = monitor_temperature(duration);

    auto end_time = std::chrono::steady_clock::now();
    auto test_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    std::string details = "CPU monitoring completed for " + std::to_string(duration.count()) + " seconds";
    return create_report(result, details, test_duration);
}

/**
 * @brief Checks if CPU peripheral is available on the current system.
 *
 * Verifies the presence of /proc/cpuinfo which is required for
 * CPU information retrieval on Linux systems.
 *
 * @return true if CPU information is accessible, false otherwise.
 */
bool CPUTester::is_available() const {
    return cpu_available_;
}

/**
 * @brief Retrieves comprehensive CPU information from system files.
 *
 * Parses /proc/cpuinfo and other system files to gather detailed
 * information about the CPU including model, cores, architecture,
 * frequency, and current temperature.
 *
 * @return CPUInfo structure containing all retrieved CPU information.
 *
 * @note This function caches the CPU information for performance.
 */
CPUInfo CPUTester::get_cpu_info() {
    CPUInfo info;
    std::ifstream cpuinfo("/proc/cpuinfo");

    if (!cpuinfo.is_open()) {
        return info;
    }

    std::string line;
    while (std::getline(cpuinfo, line)) {
        if (line.find("model name") != std::string::npos) {
            size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                info.model_name = line.substr(colon_pos + 2);
            }
        } else if (line.find("cpu cores") != std::string::npos) {
            size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                info.cores = std::stoi(line.substr(colon_pos + 2));
            }
        } else if (line.find("CPU architecture") != std::string::npos) {
            size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                info.architecture = line.substr(colon_pos + 2);
            }
        }
    }

    // Get CPU frequency
    std::ifstream freq_file("/sys/devices/system/cpu/cpu0/cpufreq/cpuinfo_max_freq");
    if (freq_file.is_open()) {
        std::string freq_str;
        std::getline(freq_file, freq_str);
        try {
            info.frequency_mhz = std::stod(freq_str) / 1000.0;
        } catch (...) {
            info.frequency_mhz = 0.0;
        }
    }

    // Get temperature
    info.temperature_c = get_cpu_temperature();

    return info;
}

/**
 * @brief Performs CPU computational benchmarking.
 *
 * Executes a computational benchmark by calculating prime numbers
 * up to a predefined limit. This tests CPU computational performance
 * and basic arithmetic capabilities.
 *
 * @return TestResult::SUCCESS if benchmark completes successfully,
 *         TestResult::FAILURE if computation errors are detected.
 *
 * @note Uses a simple prime number calculation as the benchmark workload.
 */
TestResult CPUTester::benchmark_cpu() {
    // Simple CPU benchmark: calculate prime numbers
    const int MAX_PRIME = 10000;
    std::vector<int> primes;

    for (int num = 2; num <= MAX_PRIME; ++num) {
        bool is_prime = true;
        for (int i = 2; i <= std::sqrt(num); ++i) {
            if (num % i == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime) {
            primes.push_back(num);
        }
    }

    // Verify we found some primes
    if (primes.empty() || primes.back() != 9973) { // 10000th prime is 104729, but we use smaller
        return TestResult::FAILURE;
    }

    return TestResult::SUCCESS;
}

/**
 * @brief Tests CPU temperature monitoring capability.
 *
 * Attempts to read the current CPU temperature and validates
 * that it falls within reasonable operating ranges.
 *
 * @return TestResult::SUCCESS if temperature is readable and reasonable,
 *         TestResult::NOT_SUPPORTED if temperature monitoring is unavailable,
 *         TestResult::FAILURE if temperature is outside safe operating range.
 *
 * @note Safe operating range is considered 0-100°C.
 */
TestResult CPUTester::test_temperature() {
    double temp = get_cpu_temperature();
    if (temp < 0) {
        return TestResult::NOT_SUPPORTED;
    }

    // Check if temperature is reasonable (0-100°C)
    if (temp < 0 || temp > 100) {
        return TestResult::FAILURE;
    }

    return TestResult::SUCCESS;
}

/**
 * @brief Monitors CPU temperature stability over time.
 *
 * Continuously monitors CPU temperature for the specified duration,
 * collecting statistics on temperature variation and stability.
 *
 * @param duration The monitoring duration in seconds.
 * @return TestResult::SUCCESS if temperature remains stable (variation ≤ 20°C),
 *         TestResult::FAILURE if temperature fluctuates excessively.
 *
 * @note Temperature readings are taken every second during monitoring.
 * @note Stability is measured by maximum temperature variation.
 */
TestResult CPUTester::monitor_temperature(std::chrono::seconds duration) {
    auto start_time = std::chrono::steady_clock::now();
    auto end_time = start_time + duration;

    std::vector<double> temperatures;
    double min_temp = 999.0;
    double max_temp = -999.0;

    while (std::chrono::steady_clock::now() < end_time) {
        double temp = get_cpu_temperature();
        if (temp >= 0) {
            temperatures.push_back(temp);
            min_temp = std::min(min_temp, temp);
            max_temp = std::max(max_temp, temp);
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (temperatures.empty()) {
        return TestResult::NOT_SUPPORTED;
    }

    // Check temperature stability (variation should be reasonable)
    double temp_variation = max_temp - min_temp;

    // Allow up to 20°C variation during monitoring
    return (temp_variation <= 20.0) ? TestResult::SUCCESS : TestResult::FAILURE;
}

/**
 * @brief Tests multi-core CPU functionality.
 *
 * Verifies that the system can utilize multiple CPU cores by
 * spawning threads equal to the number of available cores and
 * performing computational work in each thread.
 *
 * @return TestResult::SUCCESS if all threads complete successfully,
 *         TestResult::NOT_SUPPORTED if multi-threading is unavailable,
 *         TestResult::FAILURE if thread execution fails.
 *
 * @note Uses std::thread::hardware_concurrency() to determine core count.
 */
TestResult CPUTester::test_multi_core() {
    unsigned int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) {
        return TestResult::NOT_SUPPORTED;
    }

    // Basic multi-threading test
    std::vector<std::thread> threads;
    std::vector<int> results(num_threads, 0);

    for (unsigned int i = 0; i < num_threads; ++i) {
        threads.emplace_back([i, &results]() {
            // Simple computation per thread
            int sum = 0;
            for (int j = 0; j < 1000; ++j) {
                sum += j * i;
            }
            results[i] = sum;
        });
    }

    // Wait for all threads
    for (auto& thread : threads) {
        thread.join();
    }

    // Verify all threads completed
    for (int result : results) {
        if (result == 0) {
            return TestResult::FAILURE;
        }
    }

    return TestResult::SUCCESS;
}

/**
 * @brief Retrieves the current CPU temperature.
 *
 * Attempts to read CPU temperature from various system locations
 * commonly used on Linux systems for thermal monitoring.
 *
 * @return CPU temperature in degrees Celsius, or -1.0 if unavailable.
 *
 * @note Tries multiple sensor locations in order of preference.
 * @note Handles both millidegree and degree formats automatically.
 */
double CPUTester::get_cpu_temperature() {
    // Try different temperature sensor locations
    std::vector<std::string> temp_files = {
        "/sys/class/thermal/thermal_zone0/temp",
        "/sys/class/hwmon/hwmon0/temp1_input",
        "/proc/acpi/thermal_zone/THM0/temperature"
    };

    for (const auto& temp_file : temp_files) {
        std::ifstream temp_stream(temp_file);
        if (temp_stream.is_open()) {
            std::string temp_str;
            std::getline(temp_stream, temp_str);
            try {
                double temp = std::stod(temp_str);
                // Convert millidegrees to degrees if necessary
                if (temp > 1000) {
                    temp /= 1000.0;
                }
                return temp;
            } catch (...) {
                continue;
            }
        }
    }

    return -1.0; // Not available
}

} // namespace cm5_peripheral_test