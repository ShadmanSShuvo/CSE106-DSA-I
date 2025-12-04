#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int match_score, mismatch_penalty, gap_penalty;


void global_alignment(string str1, string str2){
    int rows = str1.length() + 1;
    int cols = str2.length() + 1;
    vector<vector<int>> matrix(rows, vector<int>(cols, 0));
    for(int i = 0; i < rows; i++)
        matrix[i][0] = i * gap_penalty;
    for(int j = 0; j < cols; j++)
        matrix[0][j] = j * gap_penalty;

    for(int i = 1; i < rows; i++){
        for(int j = 1; j < cols; j++){
            int match = matrix[i-1][j-1] + (str1[i-1] == str2[j-1] ? match_score : mismatch_penalty);
            int delete_gap = matrix[i-1][j] + gap_penalty;
            int insert_gap = matrix[i][j-1] + gap_penalty;
            matrix[i][j] = max({match, delete_gap, insert_gap});
        }
    }

    string aligned1 = "", aligned2 = "";
    int i = str1.length(), j = str2.length();
    while (i > 0 || j > 0){
        if(i > 0 && j > 0 && matrix[i][j] == matrix[i-1][j-1] + (str1[i-1] == str2[j-1] ? match_score : mismatch_penalty)){
            aligned1 = str1[i-1] + aligned1;
            aligned2 = str2[j-1] + aligned2;
            i--; j--;
        }
        else if(i > 0 && matrix[i][j] == matrix[i-1][j] + gap_penalty){
            aligned1 = str1[i-1] + aligned1;
            aligned2 = "-" + aligned2;
            i--;
        }
        else{
            aligned1 = "-" + aligned1;
            aligned2 = str2[j-1] + aligned2;
            j--;
        }
    }
    
    cout << "Global Alignment: \n";
    cout << aligned1 << '\n' << aligned2 << "\n\n";
    cout << "Maximum Score: " << matrix[str1.length()][str2.length()] << "\n\n\n";
}


void local_alignment(string str1, string str2){
    int rows = str1.length() + 1;
    int cols = str2.length() + 1;
    vector<vector<int>> matrix(rows, vector<int>(cols, 0));

    int max_score = 0;
    int max_i = 0, max_j = 0;

    for(int i = 1; i < rows; i++){
        for(int j = 1; j < cols; j++){
            int match = matrix[i-1][j-1] + (str1[i-1] == str2[j-1] ? match_score : mismatch_penalty);
            int delete_gap = matrix[i-1][j] + gap_penalty;
            int insert_gap = matrix[i][j-1] + gap_penalty;
            matrix[i][j] = max({0, match, delete_gap, insert_gap});
            if(matrix[i][j] > max_score){
                max_score = matrix[i][j];
                max_i = i;
                max_j = j;
            }
        }
    }


    string aligned1 = "", aligned2 = "";
    int i = max_i, j = max_j;
    while (i > 0 && j > 0 && matrix[i][j] > 0){
        if(matrix[i][j] == matrix[i-1][j-1] + (str1[i-1] == str2[j-1] ? match_score : mismatch_penalty)){
            aligned1 = str1[i-1] + aligned1;
            aligned2 = str2[j-1] + aligned2;
            i--; j--;
        }
        else if(matrix[i][j] == matrix[i-1][j] + gap_penalty){
            aligned1 = str1[i-1] + aligned1;
            aligned2 = "-" + aligned2;
            i--;
        }
        else{
            aligned1 = "-" + aligned1;
            aligned2 = str2[j-1] + aligned2;
            j--;
        }
    }
    
    cout << "Local Alignment: \n";
    cout << aligned1 << '\n' << aligned2 << "\n\n";
    cout << "Maximum Score: " << max_score << '\n';
}

int main(){
    string str1, str2;
    cout << "Enter first sequence: ";
    cin >> str1;
    cout << "Enter second sequence: ";
    cin >> str2;
    cout << "Enter match score: ";
    cin >> match_score;
    cout << "Enter mismatch penalty: ";
    cin >> mismatch_penalty;
    cout << "Enter gap penalty: ";
    cin >> gap_penalty;

    global_alignment(str1, str2);
    
    local_alignment(str1, str2);

    return 0;
}