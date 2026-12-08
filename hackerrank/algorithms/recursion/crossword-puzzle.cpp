// Problem: https://www.hackerrank.com/challenges/crossword-puzzle/problem
// Approach: Recursive backtracking trying horizontal and vertical word placements on a 10x10 grid
// Complexity: Time O(W! * G^2 * L) | Space O(G^2)

#include <bits/stdc++.h>
#include <string>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'crosswordPuzzle' function below.
 *
 * The function is expected to return a STRING_ARRAY.
 * The function accepts following parameters:
 *  1. STRING_ARRAY crossword
 *  2. STRING words
 */
vector<string> crosswordComplete(10);

bool fitH(vector<string> &crossword, string &word, int x, int y){  
    int qt = 0;
    while(x + qt < crossword.size() && qt < word.size() && 
         (crossword[y][x + qt] == '-' || crossword[y][x + qt] == word[qt])){
        qt++;
    }
    
    //If you couldn't measure the exact size of the word, it doesn't fit.
    if(qt != word.size()) return false;
    //The space before and after should be a border or a '+'
    if(x > 0 && crossword[y][x - 1] != '+') return false;
    if(x + word.size() < crossword.size() && crossword[y][x + word.size()] != '+') return false;
    
    return true;
}

bool fitV(vector<string> &crossword, string &word, int x, int y){
    int qt = 0;
    while(y + qt < crossword.size() && qt < word.size() && 
         (crossword[y + qt][x] == '-' || crossword[y + qt][x] == word[qt])){
        qt++;
    }
    
    if(qt != word.size()) return false;
    if(y > 0 && crossword[y - 1][x] != '+') return false;
    if(y + word.size() < crossword.size() && crossword[y + word.size()][x] != '+') return false;
    
    return true;
}

vector<bool> placeWordH(vector<string> &crossword, string &word, int x, int y){
    vector<bool> placed(word.size(), false);
    for(int it = 0; it < word.size(); it++){
        if(crossword[y][x + it] == '-'){
            //Place a word and leave a modification history
            crossword[y][x + it] = word[it];
            placed[it] = true;
        }
    }
    return placed;
}

vector<bool> placeWordV(vector<string> &crossword, string &word, int x, int y){
    vector<bool> placed(word.size(), false);
    for(int it = 0; it < word.size(); it++){
        if(crossword[y + it][x] == '-'){
            crossword[y + it][x] = word[it];
            placed[it] = true;
        }
    }
    return placed;
}

void cleanWordH(vector<string> &crossword, string &word, int x, int y, vector<bool> &placed){
    for(int it = 0; it < word.size(); it++){
        //It only returns '-' if there was a previous modification in that space.
        if(placed[it]){ 
            crossword[y][x + it] = '-';
        }
    }
}

void cleanWordV(vector<string> &crossword, string &word, int x, int y, vector<bool> &placed){
    for(int it = 0; it < word.size(); it++){
        if(placed[it]){
            crossword[y + it][x] = '-';
        }
    }
}

bool solve(vector<string> &crossword, vector<string> &words, int currentIndex){

    //The last word was successfully placed
    if(currentIndex == words.size()){
        crosswordComplete = crossword;
        return true;
    }

    string word = words[currentIndex];


    for(int i = 0; i < crossword.size(); i++){
        for(int j = 0; j < crossword.size(); j++){
            
            //try horizontally
            if(fitH(crossword, word, j, i)){
                vector<bool> placed = placeWordH(crossword, word, j, i);
                

                if(solve(crossword, words, currentIndex + 1)){
                    return true;
                }
                
                //Clean the last try
                cleanWordH(crossword, word, j, i, placed);
            }
            
            //try vertically
            if(fitV(crossword, word, j, i)){
                vector<bool> placed = placeWordV(crossword, word, j, i);
                
                if(solve(crossword, words, currentIndex + 1)){
                    return true;
                }
                
                cleanWordV(crossword, word, j, i, placed);
            }
        }
    }
    
    return false;
}

vector<string> crosswordPuzzle(vector<string> crossword, string words) {

    //
    vector<string> places;
    std::stringstream ss(words);
    std::string token;
    while (std::getline(ss, token, ';')) {
        places.push_back(token);
    }
    //

    if(solve(crossword, places, 0)){
        return crosswordComplete;
    } else {
        return {}; 
    }

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    vector<string> crossword(10);

    for (int i = 0; i < 10; i++) {
        string crossword_item;
        getline(cin, crossword_item);

        crossword[i] = crossword_item;
    }

    string words;
    getline(cin, words);

    vector<string> result = crosswordPuzzle(crossword, words);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
