#include <iostream>
#include <vector>
#include <memory>
#include "word_manager.h"
#include "wordle_solver.h"

using namespace wordle;

int main() {
    try {
        std::cout << "=== Wordle Solver Test - Basic Strategy ===" << std::endl;
        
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
        
        // Test with a known word
        std::string target = "CRUDE";
        std::cout << "\nTesting with target word: " << target << std::endl;
        
        // Solve using basic strategy
        auto guesses = solver.solve_basic(target);
        
        // Display results
        std::cout << "\nBasic Strategy Results:" << std::endl;
        std::cout << "Number of guesses: " << guesses.size() << std::endl;
        std::cout << "Guess sequence: ";
        for (size_t i = 0; i < guesses.size(); ++i) {
            std::cout << guesses[i];
            if (i < guesses.size() - 1) std::cout << " -> ";
        }
        std::cout << std::endl;
        
        // Check if solved
        if (!guesses.empty() && guesses.back() == target) {
            std::cout << "✓ Successfully solved!" << std::endl;
        } else {
            std::cout << "✗ Failed to solve" << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}