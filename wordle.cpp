
#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <vector>
#include <random>

# define COLOR_RESET        "\33[0m"            // ANSI code for COLOR_RESET output
# define CYAN               "\033[36m"
# define GREEN_BG           "\x1b[102m"         // ANSI code for green background output
# define YELLOW             "\33[33m"           // ANSI code for yellow output
# define GREEN              "\33[32m"           // ANSI code for green output
# define RED                "\33[31m"           // ANSI code for red output
# define HIDE_CURSOR        "ESC[?25l"      


using namespace std;        



// read the dictionary file and fetch all the words and into the listOfWords vector

vector<string> fetchWordsFromFile(const string& filename) {
    vector<string> listOfWords;

    ifstream fileStream(filename);

    // 3. Check if the file was successfully opened.
    if (!fileStream.is_open()) {
        cerr << "Error: Could not open the file '" << filename << "'." << endl;
        return listOfWords; // Return the empty vector.
    }
    string currentWord;
    while (fileStream >> currentWord) {
        listOfWords.push_back(currentWord);
    }
    return listOfWords;
}

// for orange hints
bool charInString(string& src, char target){

    for (char& c: src)
    {
        c=toupper(c);
    }

    for (char c: src)
    {
        if (c==target){
            c='-'; // make that char into a null
            return true;
        } 
    }
    return false;
}

bool validWord(string src, vector<string> list){
    
    for(const auto& element : list){
        string newElement = element;
        for (char& c: src)
        {
            c= toupper(c);
        }
        
        for (char& c: newElement)
        {
            c= toupper(c);
        }
        


        // cout<< newElement <<" " << src << endl;
        if (newElement == src)
        {
            return true;
        }
    }
    return false;
}

bool matchPosition(char c, char d){
 return c==d;
}

int RandIntGen(){
    std::mt19937 engine;

    // 2. Seed the engine.
    // Use std::random_device to generate a non-deterministic seed.
    std::random_device rd;
    engine.seed(rd());

    // As a fallback or for better seeding on some platforms, you can also mix in the time
    // auto seed = rd() ^ static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    // engine.seed(seed);

    // 3. Create a distribution object.
    // This one will generate integers uniformly distributed between 1 and 100 (inclusive).
    std::uniform_int_distribution<int> distribution(1, 5757);
    // Generate a random number by calling the distribution with the engine
    return distribution(engine);
    
}

int main(){

    // fetch from dictionary
    vector<string> listOfWords  = fetchWordsFromFile("dictionary.txt");
    
    
    // choose a random word from list
    string secretWord = listOfWords[RandIntGen()];
    // string secretWord = "apple";
    string guessedWords[5] = {"     ","     ","     ","     ","     "};
    string enteredWord;



    //////////////////COMPLETED//////////////////
    // convert root word to capital
    for (char& c: secretWord)
    {
        c = toupper(c);
    }
    //////////////////COMPLETED//////////////////


    //////////////////COMPLETED//////////////////
    // convert all guessed words in to CAPITAL
    for (size_t i = 0; i < 5; i++)
    {
        for (char& c: guessedWords[i])
        {
            c = toupper(c);
        }
    }
    //////////////////COMPLETED//////////////////

    
    

    //////////////////:: MAIN LOOP :://////////////////

    // for loop to 5 / for 5 chances in guessing
    for (size_t i = 0; i < 5; i++) // 5 chances
    {
        system("cls");
        
        // print the entered words
        for (size_t j = 0; j < 5; j++) // prints each guess word
        {
            int k = 0; // ued to comapare the 'word' and entered word char side by side
            for (char& c : guessedWords[j])
            {   

                c = toupper(c);

                string temp = secretWord;
                if (matchPosition(c,secretWord[k++]))
                {
                    cout<< GREEN<< c << COLOR_RESET<< " ";
                }
                // used temp to prevent func from changing secretWord
                else if (charInString(temp, c))
                {
                    
                    cout<< YELLOW<< c << COLOR_RESET<< " ";
                }
                else
                {
                    cout<< c << " ";
                }
                
                
            }
            cout<<endl;
        }
        cout<<endl<<endl;

        // prompt
        cout << "\r\033[2K>>>>>> ";
        cin>>enteredWord;

        for (char& c: enteredWord)
        {
            c=toupper(c);
        }
        
        while (!validWord(enteredWord, listOfWords))
        {
            
            cout << "Not a word"<<endl;
            cout << "\r\033[2K>>>>>> ";
            cin>>enteredWord;

            for (char& c: enteredWord)
            {
                c=toupper(c);
            }
        }
        guessedWords[i] = enteredWord;
        if (enteredWord == secretWord)
        {
            break;
        }
        
    }
    system("cls");
    // print the entered words
    for (size_t j = 0; j < 5; j++) // prints each guess word
    {
        int k = 0; // ued to comapare the 'word' and entered word char side by side
        for (char& c : guessedWords[j])
        {   

            c = toupper(c);


            string temp = secretWord;
            if (matchPosition(c,secretWord[k++]))
            {
                cout<< GREEN<< c << COLOR_RESET<< " ";
            }
            // to make this hint reflect the number of char in the word we will make the secretWord smaller
            else if (charInString(temp, c))
            {
                
                cout<< YELLOW<< c << COLOR_RESET<< " ";
            }
            else
            {
                cout<< c << " ";
            }
        }
        cout<<endl;
    }
    

    cout<<CYAN<< "---------"<<endl;
    
    for (char& c : secretWord)
    {   
        c = toupper(c);
        cout<< CYAN<< c << COLOR_RESET<< " ";
    }
}