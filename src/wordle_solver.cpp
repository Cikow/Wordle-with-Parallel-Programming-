#include "wordle_solver.h"
#include <cmath>   // for log function
#include <algorithm>
#include <map>

namespace wordle {

    //constructor and destructor
    WordleSolver::WordleSolver(const std::shared_ptr<WordManager>& wordManager)
        : wordManager_(wordManager) {
    }
    WordleSolver::~WordleSolver() {
    }


    std::vector<int>WordleSolver::simulateFeedback(const std::string& guess, const std::string& target, std::vector<int> guessresult){
        for (int i = 0;i<5;i++){
            //1: correct position, 2: wrong position, 0: not in word
            if(guess[i]==target[i]){
                guessresult[i]=1;
            } else if (target.find(guess[i]) != std::string::npos){
                guessresult[i] = 2;
            } else{
                guessresult[i] = 0;
            }
        }
        return guessresult;
    }

    std::vector<std::string> WordleSolver::filterWords(const std::vector<std::string>& possibleWords, const std::string& guess, const std::vector<int>& feedback){
        std::vector<std::string> filtered_words;
        std::vector<int> filter_feedback(5,0);
        for (const std::string& word : possibleWords){
            filter_feedback = simulateFeedback(guess, word, filter_feedback);
            if (filter_feedback == feedback){
                filtered_words.push_back(word);

            }
        }
        return filtered_words;
    }

    //BASIC STRATEGY
    std::vector<std::string> WordleSolver::solve_basic(const std::string& target){
        //get all  words from WordManager
        std::vector<std::string> possiblewords = wordManager_->getWords();

        // vector to store guesses
        std::vector<std::string> guesses;
        std::string firstguess = wordManager_->getRandomWord(); //first guess
        guesses.push_back(firstguess);

        for (int i = 0; i < 6; i++) {
            std::vector<int> guessresult(5, 0);
            std::vector<int> feedback = simulateFeedback(guesses.back(), target, guessresult);
            if (feedback == std::vector<int>{1, 1, 1, 1, 1}) {
                break;
            }

            possiblewords = filterWords(possiblewords, guesses.back(), feedback);

            // Select next guess from filtered possible words

            if (!possiblewords.empty() && i < 5) {  // Don't add guess on last iteration
                std::string nextguess = possiblewords[0];  // Simple strategy: pick first remaining word
                guesses.push_back(nextguess);
            }
        }

        return guesses;
    }

    //SELECT BEST WORD BASED ON FREQUENCY SCORE
    std::string WordleSolver::selectBestWord_frequency(const std::vector<std::string>& words, const std::vector<std::map<char,int>>& frequencies){
        
        if (words.empty()){
            return "";
        }

        std::string best_word;
        int highest_score = -1;

        #pragma omp parallel for
        for (const std::string& word : words){
            int score = calculateWordScore_frequency(word, frequencies);

            #pragma omp critical
            {
                if (score > highest_score){
                    highest_score = score;
                    best_word = word;
                }
            }
        }
        return best_word;
    }


    //FREQUENCY STRATEGY

    //calcualte frequency of each letter in each position
    std::vector<std::map<char,int>> WordleSolver::calculatePosition_frequency(const std::vector<std::string>& words){
        std::vector<std::map<char,int>> position_frequencies(5); //frequencies(5) meaning 5 positions
        
        // First count in thread-local storage
        #pragma omp parallel
        {
            std::vector<std::map<char,int>> local_freq(5);
            
            #pragma omp for nowait
            for(size_t i = 0; i < words.size(); i++) {
                const std::string& word = words[i];
                for(int pos = 0; pos < 5; pos++) {
                    char letter = word[pos];
                    local_freq[pos][letter]++;
                }
            }
            
            // Merge local counts into global counts
            #pragma omp critical
            {
                for(int pos = 0; pos < 5; pos++) {
                    for(const auto& pair : local_freq[pos]) {
                        position_frequencies[pos][pair.first] += pair.second;
                    }
                }
            }
        }
        return position_frequencies;
    }

    //calculate score of a word based on letter frequencies
    int WordleSolver::calculateWordScore_frequency(const std::string& word, const std::vector<std::map<char,int>>& frequencies){
        int score = 0;
        for(int pos = 0; pos < 5; pos++){
            char letter = word[pos];
            auto it = frequencies[pos].find(letter);
            if(it != frequencies[pos].end()){
                score += it->second;
            }
        }
        return score;
    }

    std::vector<std::string> WordleSolver::solve_frequency(const std::string& target) {
        // Get all possible words
        std::vector<std::string> possiblewords = wordManager_->getWords();
        std::vector<std::string> guesses;
        
        // Try up to 6 times (Wordle rules)
        for (int i = 0; i < 6; i++) {
            // Calculate frequencies for current possible words
            auto frequencies = calculatePosition_frequency(possiblewords);
            
            // Select the best word to guess based on frequencies
            std::string guess = selectBestWord_frequency(possiblewords, frequencies);
            guesses.push_back(guess);
            
            
            std::vector<int> feedback(5, 0);
            feedback = simulateFeedback(guess, target, feedback);
            if (feedback == std::vector<int>{1, 1, 1, 1, 1}) {
                break;  
            }
            
            // If not correct, filter possible words based on feedback
            possiblewords = filterWords(possiblewords, guess, feedback);
            
            // If no possible words left, break
            if (possiblewords.empty()) break;
        }
        
        return guesses;
    }   



    //ENTROPY STRATEGY
    double WordleSolver::calculateEntropy(const std::string& word, const std::vector<std::string>& possibleWords) {
        std::map<std::vector<int>, int> patternCounts;
        std::vector<int> feedback(5, 0);
        
        // Count occurrences of each feedback pattern
        #pragma omp parallel for
        for(size_t i = 0; i < possibleWords.size(); i++) {
            std::vector<int> pattern = simulateFeedback(word, possibleWords[i], feedback);
            #pragma omp critical
            {
                patternCounts[pattern]++;
            }
        }
        
        // Calculate entropy
        double entropy = 0.0;
        double total = possibleWords.size();
        
        for(const auto& pair : patternCounts) {
            double probability = pair.second / total;
            entropy -= probability * log2(probability);
        }
        
        return entropy;
    }

    std::string WordleSolver::selectBestWord_entropy(const std::vector<std::string>& words) {
        if(words.empty()) return "";
        
        std::string bestWord = words[0];
        double maxEntropy = calculateEntropy(bestWord, words);
        
        #pragma omp parallel for
        for(size_t i = 1; i < words.size(); i++) {
            const std::string& currentWord = words[i];
            double currentEntropy = calculateEntropy(currentWord, words);
            
            #pragma omp critical
            {
                if(currentEntropy > maxEntropy) {
                    maxEntropy = currentEntropy;
                    bestWord = currentWord;
                }
            }
        }
        
        return bestWord;
    }

    std::vector<std::string> WordleSolver::solve_entropy(const std::string& target) {
        std::vector<std::string> possiblewords = wordManager_->getWords();
        std::vector<std::string> guesses;
        
        for(int attempt = 0; attempt < 6; attempt++) {
            // Select best word using entropy
            std::string guess = selectBestWord_entropy(possiblewords);
            guesses.push_back(guess);
            
            // Check if we won
            std::vector<int> feedback(5, 0);
            feedback = simulateFeedback(guess, target, feedback);
            if(feedback == std::vector<int>{1, 1, 1, 1, 1}) {
                break;
            }
            
            // Filter possible words based on feedback
            possiblewords = filterWords(possiblewords, guess, feedback);
            if(possiblewords.empty()) break;
        }
        
        return guesses;
    }

} // namespace wordle