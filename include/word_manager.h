#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <mutex> // use for multiple operations serve for vectors, maps, strings
#include <thread>
#include <omp.h>

namespace wordle {

    class WordManager {
        public:
            //constructor and destructor
            WordManager();
            ~WordManager();

            //core implementation - now with parallel programming
            std::string getRandomWord() const;   //get random word (thread-safe)
            bool loadWords(const std::string& filename); //load words from file (with OpenMP)
            std::vector<std::string> getWords() const;  //get all words (thread-safe)

        private:
            std::vector<std::string> words; // list of words
            mutable std::mutex getwordsMutex_; // prevent multiple threads accessing data simultaneously
    };

} // namespace wordle