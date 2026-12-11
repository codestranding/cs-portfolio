#include "GroceryTracker.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <system_error>

namespace {
constexpr char kCourseInput[] = "CS210_Project_Three_Input_File.txt";
constexpr char kDemoInput[] = "DemoPurchases.txt";
constexpr char kBackupFile[] = "frequency.dat";

bool WriteBackup(const GroceryTracker& tracker) {
    std::ofstream backup(kBackupFile);
    if (!backup) {
        return false;
    }

    // Use the same report for the backup and the on-screen frequency list.
    tracker.PrintFrequencies(backup);
    backup.close();
    return static_cast<bool>(backup);
}

void ShowMenu() {
    std::cout << "\n1. Look up an item\n"
              << "2. List all frequencies\n"
              << "3. Show histogram\n"
              << "4. Exit\n"
              << "Choose 1-4: ";
}

void RunMenu(const GroceryTracker& tracker) {
    std::string line;
    for (;;) {
        ShowMenu();
        if (!std::getline(std::cin, line)) {
            break;
        }

        std::istringstream selection(line);
        char choice = '\0';
        char extra = '\0';
        if (!(selection >> choice) || (selection >> extra) || choice < '1' || choice > '4') {
            std::cout << "Enter a single menu number from 1 to 4.\n";
            continue;
        }

        if (choice == '4') {
            break;
        }

        switch (choice) {
            case '1': {
                std::cout << "Enter a grocery item: ";
                if (!std::getline(std::cin, line)) {
                    return;
                }

                std::istringstream query(line);
                std::string item;
                std::string extraWord;
                if (!(query >> item) || (query >> extraWord)) {
                    std::cout << "Enter one item name.\n";
                    break;
                }

                std::cout << "Frequency of " << item << ": "
                          << tracker.GetFrequency(item) << '\n';
                break;
            }
            case '2':
                std::cout << "\nITEM FREQUENCIES\n";
                tracker.PrintFrequencies(std::cout);
                break;
            case '3':
                std::cout << "\nPURCHASE HISTOGRAM\n";
                tracker.PrintHistogram(std::cout);
                break;
        }
    }
    std::cout << "\nGoodbye.\n";
}
}

int main() {
    // Use the course data whenever it is present. The bundled data is for demos.
    std::error_code pathError;
    const bool courseInputExists = std::filesystem::exists(kCourseInput, pathError);
    if (pathError) {
        std::cerr << "Unable to check for " << kCourseInput << ".\n";
        return 1;
    }

    const char* inputFile = courseInputExists ? kCourseInput : kDemoInput;
    std::ifstream purchases(inputFile);
    GroceryTracker tracker;
    if (!purchases || !tracker.LoadPurchases(purchases)) {
        std::cerr << "Unable to read " << inputFile
                  << ". Place the course input file in the project folder.\n";
        return 1;
    }

    if (!WriteBackup(tracker)) {
        std::cerr << "Unable to write " << kBackupFile
                  << ". Check that the working folder is writable.\n";
        return 1;
    }

    std::cout << "CORNER GROCER\n";
    if (!courseInputExists) {
        std::cout << "Using demo purchases.\n";
    }
    std::cout << "Backup created: " << kBackupFile << '\n';

    RunMenu(tracker);
    return 0;
}
