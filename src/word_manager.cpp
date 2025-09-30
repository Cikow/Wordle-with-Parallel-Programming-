//hold a list of words and need to be able to load them from a file

#include "word_manager.h"
#include <fstream> // for file operations
#include <iostream>
#include <algorithm>
#include <random>     // for random number generation
#include <chrono>     // for random seed
#include <cctype>     // for ::isspace and ::toupper
// #include <omp.h>      // for OpenMP parallel processing - temporarily disabled

namespace wordle {

    WordManager::WordManager() {
        // Nothing to initialize in empty constructor
        std::cout << "Word Manager is created" << std::endl;
    }

    
    WordManager::~WordManager() {
    }
    
    //load word function
    bool WordManager::loadWords(const std::string& filename){
        // Open the file for reading, equivalent to std::ifstream file; file.open(filename);
        std::ifstream file(filename);

        //always check if the file is opened successfully
        if (file.fail()){
            std::cerr <<"Error: failed to open file "<< filename <<std::endl;
            return false;
        }
        
        std::vector<std::string> temp;
        std::string line;
       
        //count total lines in the file
        while(std::getline(file,line)){
            temp.push_back(line);
        }

        file.close(); //close the file after reading all lines

        // Clear any existing words to avoid duplicates
        words.clear();  

        //num of thread = 4, dynamic adjustment enabled - temporarily disabled
        // omp_set_num_threads(4);
        // omp_set_dynamic(1);

        // #pragma omp parallel for - temporarily disabled
        for (int i = 0; i < static_cast<int>(temp.size());i++){

            std::string word = temp[i];

            //erase(pos, len) remove len characters starting from pos
            //remove_if(begin, end, condition) reorders the range [begin, end),returning an iterator where the garbage starts
            word.erase(std::remove_if(word.begin(),word.end(),::isspace),word.end());


            if(word.length()==5){
                //transform(start, end, destination_start, operation) 
                //scan from [start, to , end) and destination_start = location where the output starts
                std::transform(word.begin(),word.end(), word.begin(), ::toupper);
                
                // #pragma omp critical - temporarily disabled
                // {
                    //add to list, push_back() adds an element to the end of the vector, increasing its size by one
                    words.push_back(word);
                // }
            }
        }
        return !words.empty(); //return true if words is not empty
    } 


    //getrandomword function
    std::string WordManager::getRandomWord() const {

        //add mutex to let each thread get random word at a time
        std::lock_guard<std::mutex> lock(getwordsMutex_);

        if (words.empty()) {
            return "";  // Return an empty string if no words are available
        }

        // Generate a random index to select a word

        //combine random device with chrono to get a better seed
        std::random_device rd; //seed generator with hardware entropy , produce non-deterministic random numbers
        unsigned int seed = rd() ^ std::chrono::system_clock::now().time_since_epoch().count();

        //input seed to number generator
        std::mt19937 gen(seed); // Mersenne Twister RNG generator seeded with seed

        //use distribution to map the random number to the range of indices in words vector
        std::uniform_int_distribution<int> dis(0,words.size()-1);

        //get random index
        int randomIndex = dis(gen);

        //return the word of the vector based on the index produced by the distribution
        return words[randomIndex];
    }

    // Get all words (thread-safe copy)
    std::vector<std::string> WordManager::getWords() const {
        std::lock_guard<std::mutex> lock(getwordsMutex_);
        return words; 
    }

} // namespace wordle