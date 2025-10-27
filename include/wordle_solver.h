#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <cmath>  // for log function
#include "word_manager.h"

namespace wordle {

    class WordleSolver {
        
    public:
    //constructor and destructor
        WordleSolver(const std::shared_ptr<WordManager>& wordManager);
        ~WordleSolver();

    //initial user guess set it to be (5,0)

    std::vector<int> guessresult;

    std::vector<int> simulateFeedback(const std::string& guess, const std::string& target,std::vector<int> guessresult);
    std::vector<std::string> filterWords(const std::vector<std::string>& possibleWords, const std::string& guess, const std::vector<int>& feedback);
   

    // BASIC strategy
        std::vector<std::string> solve_basic(const std::string& target);
        
    //Frequency strategy
        std::vector<std::string> solve_frequency(const std::string& target);
        std::vector<std::map<char,int>> calculatePosition_frequency(const std::vector<std::string>& words);
        std::string selectBestWord_frequency(const std::vector<std::string>& words, const std::vector<std::map<char,int>>& frequencies);
        int calculateWordScore_frequency(const std::string& word, const std::vector<std::map<char,int>>& frequencies);
        
    //ENTROPY strategy
        std::vector<std::string> solve_entropy(const std::string& target);
        double calculateEntropy(const std::string& word, const std::vector<std::string>& possibleWords);
        std::string selectBestWord_entropy(const std::vector<std::string>& words);
        double log2(double x) { return log(x) / log(2.0); }

    private:
        std::shared_ptr<WordManager> wordManager_;
    };
} // namespace wordle