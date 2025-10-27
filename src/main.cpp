#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <iomanip>
#include "word_manager.h"
#include "wordle_solver.h"

using namespace wordle;
using namespace std::chrono;

void displayResult(const std::string& strategy, const std::string& target, const std::vector<std::string>& guesses, double time_taken) {
    std::cout << "\n=== " << strategy << " Strategy Results ===" << std::endl;
    std::cout << "Target word: " << target << std::endl;
    std::cout << "Number of guesses: " << guesses.size() << std::endl;
    std::cout << "Time taken: " << std::fixed << std::setprecision(2) << time_taken << " seconds" << std::endl;
    std::cout << "Guess sequence: ";
    for (size_t i = 0; i < guesses.size(); ++i) {
        std::cout << guesses[i];
        if (i < guesses.size() - 1) std::cout << " -> ";
    }
    std::cout << std::endl;
    
    if (!guesses.empty() && guesses.back() == target) {
        std::cout << "✓ Successfully solved!" << std::endl;
    } else {
        std::cout << "✗ Failed to solve" << std::endl;
    }
    std::cout << std::string(40, '-') << std::endl;
}

int main() {
    try {
        std::cout << "=== Wordle Solver Performance Comparison ===" << std::endl;
        
        // Initialize WordManager
        auto wordManager = std::make_shared<WordManager>();
        
        // Load words from file
        if (!wordManager->loadWords("data/words.txt")) {
            std::cerr << "Failed to load words from file!" << std::endl;
            return 1;
        }
        
        std::cout << "Loaded " << wordManager->getWords().size() << " words" << std::endl;
        
        // Create solver
        WordleSolver solver(wordManager);
        
        // Test words
        std::vector<std::string> testWords = {"CRUDE", "ABOUT", "RAISE", "LIGHT"};
        
        for(const auto& target : testWords) {
            std::cout << "\nTesting word: " << target << std::endl;
            std::cout << std::string(40, '=') << std::endl;
            
            // Test basic strategy
            auto start = high_resolution_clock::now();
            auto basicGuesses = solver.solve_basic(target);
            auto end = high_resolution_clock::now();
            double time_taken = duration_cast<milliseconds>(end - start).count() / 1000.0;
            displayResult("Basic", target, basicGuesses, time_taken);
            
            // Test frequency strategy
            start = high_resolution_clock::now();
            auto freqGuesses = solver.solve_frequency(target);
            end = high_resolution_clock::now();
            time_taken = duration_cast<milliseconds>(end - start).count() / 1000.0;
            displayResult("Frequency", target, freqGuesses, time_taken);
            
            // Test entropy strategy
            start = high_resolution_clock::now();
            auto entropyGuesses = solver.solve_entropy(target);
            end = high_resolution_clock::now();
            time_taken = duration_cast<milliseconds>(end - start).count() / 1000.0;
            displayResult("Entropy", target, entropyGuesses, time_taken);
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}