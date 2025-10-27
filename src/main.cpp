#include <iostream>
#include <vector>
#include <memory>
#include "word_manager.h"
#include "wordle_solver.h"

using namespace wordle;

void displayResult(const std::string& strategy, const std::string& target, const std::vector<std::string>& guesses) {
    std::cout << "\n=== " << strategy << " Strategy Results ===" << std::endl;
    std::cout << "Number of guesses: " << guesses.size() << std::endl;
    std::cout << "Guess sequence: ";
    for (size_t i = 0; i < guesses.size(); ++i) {
        std::cout << guesses[i];
        if (i < guesses.size() - 1) std::cout << " -> ";
    }
    std::cout << std::endl;
    
    if (!guesses.empty() && guesses.back() == target) {
        std::cout << "Successfully solved!" << std::endl;
    } else {
        std::cout << "Failed to solve" << std::endl;
    }
    std::cout << std::string(40, '-') << std::endl;
}

int main() {
    std::cout << "=== Wordle Solver Strategy Comparison ===" << std::endl;
    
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
    
    // Get a random target word
    std::string target = wordManager->getRandomWord();
    std::cout << "\nToday's word: " << target << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    
    // Test basic strategy
    auto basicGuesses = solver.solve_basic(target);
    displayResult("Basic", target, basicGuesses);
    
    // Test frequency strategy
    auto freqGuesses = solver.solve_frequency(target);
    displayResult("Frequency", target, freqGuesses);
    
    // Test entropy strategy
    auto entropyGuesses = solver.solve_entropy(target);
    displayResult("Entropy", target, entropyGuesses);
    
    return 0;
}