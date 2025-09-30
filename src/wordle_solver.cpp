#include "wordle_solver.h"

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


    //FREQUENCY STRATEGY

    //calcualte frequency of each letter in each position
    std::vector<std::map<char,int>> WordleSolver::calculatePosition_frequency(const std::vector<std::string>& words){
        std::vector<std::map<char,int>> position_frequencies(5); //frquencies(5) meaning 5 positions
        
        for(const std::string& word:words){
            for(int pos=0;pos<5;pos++){
                char letter = word[pos];
                position_frequencies[pos][letter]++; 
                //frequencies[0..5] ["A".."Z"] = count
            }
        }
        return position_frequencies;
    }

    //calculate score of a word based on letter frequencies
    int WordleSolver::calculateWordScore_frequency(const std::string& word, const std::vector<std::map<char,int>>& frequencies){
        int score = 0;
        for(int pos=0;pos<5;pos++){
            char letter = word[pos];
            //check if letter exists in "pos" position
            if(frequencies[pos].count(letter)>0){
                score += frequencies[pos][letter];
            } 
        }
        return score;
    }

    std::vector<std::string> WordleSolver::solve_frequency(const std::string& target) {
        // TODO: Implement frequency strategy
        std::vector<std::string> possiblewords = wordManager_->getWords();
        for (int i = 0; i<6; i++){

            if (possiblewords.empty()) break;
        }

    }


    //ENTROPY STRATEGY
    std::vector<std::string> WordleSolver::solve_entropy(const std::string& target) {
        // TODO: Implement entropy strategy  
        // For now, just copy basic strategy
        return solve_basic(target);
    }

} // namespace wordle