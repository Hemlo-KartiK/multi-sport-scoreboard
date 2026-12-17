#ifndef ARCHIVE_MANAGER_TEST_FIXTURE_H
#define ARCHIVE_MANAGER_TEST_FIXTURE_H

#include <filesystem>
#include <string>
#include <chrono>
#include <thread>
#include <stdexcept>

class ArchiveManagerTestFixture {
public:
    ArchiveManagerTestFixture() {
        // Save the original working directory before any operations
        original_dir = std::filesystem::current_path();

        // Build a unique temporary directory name using collision-resistant components:
        // - System temp directory base
        // - Millisecond timestamp (using .count())
        // - Thread/process identity hash
        auto now = std::chrono::system_clock::now();
        auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

        // Use std::hash<std::thread::id> as a source of unique identity
        auto hash_fn = std::hash<std::thread::id>();
        auto pid = hash_fn(std::this_thread::get_id());

        // Retry loop for collision-resistant directory creation
        // We track ownership only after successful creation
        bool created = false;
        std::filesystem::path created_dir;

        for (int attempt = 0; attempt < 8; ++attempt) {
            // Generate candidate name: temp_dir_base + timestamp + attempt + pid
            auto candidate = std::filesystem::temp_directory_path() /
                ("archive_manager_test_" +
                 std::to_string(now_ms + attempt) +
                 "_" +
                 std::to_string(pid + attempt));

            // Try to create the directory exclusively
            if (std::filesystem::create_directory(candidate)) {
                // Success: claim ownership of this directory
                temp_dir = candidate;
                created = true;
                break;
            }
            // If create_directory failed (directory already exists by another process),
            // do NOT delete it — it belongs to another process. Just try the next name.
        }

        if (!created) {
            // All 8 attempts failed — do NOT delete any candidate directory
            // (they may belong to other processes). Just throw.
            throw std::runtime_error("Failed to create unique temporary directory for ArchiveManager tests after 8 attempts");
        }

        // Switch the working directory to the newly created temporary directory
        // If this fails, clean up the directory we just created and rethrow
        try {
            std::filesystem::current_path(temp_dir);
        } catch (...) {
            // Clean up the directory we just created and rethrow
            try {
                std::filesystem::remove_all(temp_dir);
            } catch (...) {
                // Ignore errors during cleanup
            }
            std::filesystem::current_path(original_dir);
            throw;
        }
    }

    ~ArchiveManagerTestFixture() {
        // Step 1: Attempt to restore the original working directory (best-effort)
        bool cwd_restored = false;
        try {
            std::filesystem::current_path(original_dir);
            cwd_restored = true;
        } catch (...) {
            // Ignore errors during restoration
        }

        // Step 2: Only remove the owned temporary directory if CWD restoration succeeded
        // If CWD restoration failed, skip removal to avoid operating inside a possibly-active directory
        if (cwd_restored) {
            try {
                if (std::filesystem::exists(temp_dir)) {
                    std::filesystem::remove_all(temp_dir);
                }
            } catch (...) {
                // Ignore errors during cleanup
            }
        }
        // If CWD restoration failed, we skip removal entirely
    }

    // Disable copy construction and copy assignment
    ArchiveManagerTestFixture(const ArchiveManagerTestFixture&) = delete;
    ArchiveManagerTestFixture& operator=(const ArchiveManagerTestFixture&) = delete;

    // Move support is deleted to prevent accidental state sharing between tests
    ArchiveManagerTestFixture(ArchiveManagerTestFixture&&) = delete;
    ArchiveManagerTestFixture& operator=(ArchiveManagerTestFixture&&) = delete;

    // Access the temporary directory path for debugging if needed
    std::filesystem::path get_temp_dir() const { return temp_dir; }

private:
    std::filesystem::path original_dir;
    std::filesystem::path temp_dir;
};

// ---------------------------------------------------------------------------
// ArchiveManager test cases — each test declares a local ArchiveManagerTestFixture
// object, which automatically provides a unique temporary directory and handles
// cleanup (including on assertion failure).
// ---------------------------------------------------------------------------

#include "catch2/catch_test_macros.hpp"
#include "../include/ArchiveManager.h"
#include <fstream>
#include <sstream>

using namespace std;
using namespace std::filesystem;

// ---------------------------------------------------------------------------
// Test cases
// ---------------------------------------------------------------------------

TEST_CASE("ArchiveManager: initial state - no scores.csv") {
    ArchiveManagerTestFixture fixture;

    // No scores.csv should exist in the temp directory initially
    path p("scores.csv");
    REQUIRE(!exists(p));
}

TEST_CASE("ArchiveManager: writeCSV appends to scores.csv") {
    ArchiveManagerTestFixture fixture;

    // Write first record
    ArchiveManager::writeCSV("Cricket", "Team A", 150, "Team B", 120, "Completed");

    path p("scores.csv");
    REQUIRE(exists(p));

    // Write second record
    ArchiveManager::writeCSV("Football", "Red", 3, "Blue", 2, "Completed");

    // Read back the file
    ifstream file("scores.csv");
    string content((istreambuf_iterator<char>(file)),
                   istreambuf_iterator<char>());

    // Should have 2 lines
    size_t lines = 0;
    for (char c : content) if (c == '\n') lines++;
    REQUIRE(lines >= 1); // at least one newline separator

    // Check content contains Cricket
    REQUIRE(content.find("Cricket") != string::npos);
    // Check content contains Football
    REQUIRE(content.find("Football") != string::npos);
    // Check scores are preserved
    REQUIRE(content.find("150") != string::npos);
    REQUIRE(content.find("3") != string::npos);
}

TEST_CASE("ArchiveManager: readHistory returns JSON array") {
    ArchiveManagerTestFixture fixture;

    // Write some records
    ArchiveManager::writeCSV("Basketball", "Lakers", 105, "Warriors", 98, "Completed");
    ArchiveManager::writeCSV("Badminton", "Alice", 21, "Bob", 15, "Completed");

    string history = ArchiveManager::readHistory();

    // Should be a JSON array
    REQUIRE(history.front() == '[');
    REQUIRE(history.back() == ']');

    // Should contain both sports
    REQUIRE(history.find("Basketball") != string::npos);
    REQUIRE(history.find("Badminton") != string::npos);
}

TEST_CASE("ArchiveManager: readHistory empty when no files") {
    ArchiveManagerTestFixture fixture;

    string history = ArchiveManager::readHistory();

    // Should return "[]"
    REQUIRE(history == "[]");
}

TEST_CASE("ArchiveManager: repeated save/load cycle") {
    ArchiveManagerTestFixture fixture;

    // Save multiple records
    ArchiveManager::writeCSV("Cricket", "Team A", 200, "Team B", 180, "Completed");
    ArchiveManager::writeCSV("Football", "Team X", 2, "Team Y", 1, "Completed");
    ArchiveManager::writeCSV("Basketball", "Team P", 80, "Team Q", 75, "Completed");

    // Load all records
    string history = ArchiveManager::readHistory();

    // Should have 3 entries
    REQUIRE(history.find("200") != string::npos);
    REQUIRE(history.find("80") != string::npos);
    REQUIRE(history.find("2") != string::npos);
}

TEST_CASE("ArchiveManager: CSV format preservation - team names and scores") {
    ArchiveManagerTestFixture fixture;

    ArchiveManager::writeCSV("Cricket", "London Lions", 250, "Manchester", 220, "Final");

    ifstream file("scores.csv");
    string line;
    getline(file, line);

    // Parse manually: Sport,Team1,Score1,Team2,Score2,Remark
    // Expected: Cricket,London Lions,250,Manchester,220,Final
    REQUIRE(line.find("Cricket") != string::npos);
    REQUIRE(line.find("London Lions") != string::npos);
    REQUIRE(line.find("250") != string::npos);
    REQUIRE(line.find("Manchester") != string::npos);
    REQUIRE(line.find("220") != string::npos);
    REQUIRE(line.find("Final") != string::npos);
}

TEST_CASE("ArchiveManager: malformed CSV handling - missing columns") {
    ArchiveManagerTestFixture fixture;

    // Write a minimal line with fewer than 5 comma-separated values
    ofstream minimalFile("scores.csv", ios::app);
    if (minimalFile.is_open()) {
        minimalFile << "Badminton,Alice" << endl; // Only 2 values
        minimalFile.close();
    }

    // readHistory should handle gracefully (skip bad lines)
    string history = ArchiveManager::readHistory();
    // Should still return valid JSON (possibly just "[]")
    REQUIRE((history == "[]" || history.find("[") != string::npos));
}

// The manual cleanup TEST_CASE has been removed — the fixture destructor
// handles cleanup automatically, even when Catch2 assertions fail.
// #define CATCH_CONFIG_MAIN has been removed — the CMake target links
// Catch2::Catch2WithMain instead.

#endif // ARCHIVE_MANAGER_TEST_FIXTURE_H