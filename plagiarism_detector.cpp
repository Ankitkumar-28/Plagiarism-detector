#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cctype>
using namespace std;

// Reads the ENTIRE content of a text file into a single string.
// This is the core file input operation
string readFile(const string &path) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "ERROR: Could not open file: " << path << endl;
        exit(1);
    }
    stringstream buffer;
    buffer << file.rdbuf();   // read whole file at once
    return buffer.str();
}

// Removes all whitespace (spaces, tabs, newlines) from a string.
// This ensures that two submissions which are logically identical but
// differently indented/formatted still get compared fairly.

string normalize(const string &text) {
    string result;
    result.reserve(text.size());
    for (char c : text) {
        if (!isspace(static_cast<unsigned char>(c))) {
            result.push_back(c);
        }
    }
    return result;
}

// Core Dynamic Programming function: computes the length of the
// Longest Common Subsequence between two strings.

int lcsLength(const string &text1, const string &text2) {
    int n = text1.size();
    int m = text2.size();

    // 2D DP table, size (n+1) x (m+1), initialized to 0
    vector<vector<int>> dp(n+1,vector<int>(m+1,0));

    for (int i=1;i<=n;i++) {
        for (int j=1;j<=m;j++) {
            if (text1[i-1]==text2[j-1]) {
                dp[i][j] = dp[i-1][j-1]+1;
            } else {
                dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }
    }
    return dp[n][m];
}

// Computes similarity percentage between two texts using LCS.

double similarityPercent(const string &text1,const string &text2) {
    if (text1.empty()&&text2.empty()) return 100.0;
    if (text1.empty()||text2.empty()) return 0.0;

    int lcsLen = lcsLength(text1, text2);
    double sim = (2.0*lcsLen)/(text1.size()+text2.size())* 100.0;
    return sim;
}

int main(int argc,char *argv[]) {
    string file1, file2;
    double threshold = 50.0; 

    string choice ="";
    while(choice!="exit"){
        
        cout << "\n=========================================================\n";
        cout << "      PLAGIARISM & SIMILARITY DETECTOR   \n";
        cout << "=========================================================\n";

        // Get the two file paths (and optional threshold) either
        // from command-line arguments or by asking the user directly
        if (argc>=3) {
            file1 = argv[1];
            file2 = argv[2];
            if (argc >= 4) threshold = stod(argv[3]);
            argc=0;
        } else {
            cout << "Enter path of first submission file : ";
            getline(cin,file1);
            cout << "Enter path of second submission file: ";
            getline(cin,file2);
            cout << "Enter similarity threshold % (press Enter for default 50): ";
            string t;
            getline(cin, t);
            if (!t.empty()) threshold = stod(t);
        }
        // Read both files
        string content1 = readFile(file1);
        string content2 = readFile(file2);
    
        
        // Normalize (strip whitespace) so formatting differences
        // don't distort the comparison.
        string norm1 = normalize(content1);
        string norm2 = normalize(content2);
    
        
        //Compute LCS length and similarity percentage.
        
        int lcsLen = lcsLength(norm1,norm2);
        double sim = similarityPercent(norm1,norm2);
    
        
        // Display the result.
        cout << "\n=========================================================\n";
        cout << "      PLAGIARISM & SIMILARITY DETECTOR   \n";
        cout << "=========================================================\n";
        cout << "File 1              : " << file1 << "  (" << content1.size() << " chars)\n";
        cout << "File 2               : " << file2 << "  (" << content2.size() << " chars)\n";
        cout << "LCS length            : " << lcsLen << "\n";
        cout << "Similarity            : " << fixed << setprecision(2) << sim << "%\n";
        cout << "Threshold             : " << threshold << "%\n";
        cout << "---------------------------------------------------------\n";
    
        if (sim>=threshold) {
            cout << "RESULT: !! FLAGGED !! -> Potential plagiarism detected.\n";
        } else {
            cout << "RESULT: OK -> No significant similarity detected.\n";
        }
        cout<<"Type \"exit\" to exit or Press anything to conitnue: ";
        getline(cin,choice);
        for(char &c: choice){
            c=tolower(c);
        }
        if(choice=="exit"){
            cout<<" \tTHANK YOU!!\t \n";
        }
        cout << "=========================================================\n";
    }

    return 0;
}
