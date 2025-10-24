#include "wordle.h"
#define WORD_LEN 5
#define BUFFER_SIZE 6
// check if input words are valid 
int valid_input(char word[]) {
    if (word == NULL) return 0; // not null
    // must be five letters
    if (strlen(word) != WORD_LEN) return 0; 
    for (int i = 0; i < WORD_LEN; i++) {
        if (!isalpha((unsigned char)word[i])) {
            return 0;
        }
    }
    return 1;
}
// convert all input words to uppercase
void become_uppercase(char word[]) {
    for (int i = 0; i < WORD_LEN; i++) {
        word[i] = toupper(word[i]);
    }
}

int num_greens(char answer[], char guess[]){
    // check for valid input
    if (valid_input(answer) == 0 || valid_input(guess) == 0) {
        return -1;// indicate error
    }
    // copy and convert to uppercase
    char answer_copy[BUFFER_SIZE];
    char guess_copy[BUFFER_SIZE];
    //to avoid overflow
    strncpy(answer_copy, answer, WORD_LEN);
    strncpy(guess_copy, guess, WORD_LEN);
    answer_copy[WORD_LEN] = '\0';
    guess_copy[WORD_LEN] = '\0';
    become_uppercase(answer_copy);
    become_uppercase(guess_copy);

    int greens = 0;//initialise variable
    for (int i = 0; i < WORD_LEN; i++){
        if (guess_copy[i] == answer_copy[i]) greens++;
    }
    return greens;
}

int num_yellows(char answer[], char guess[]){
    // check for valid input
    if (valid_input(answer) == 0 || valid_input(guess) == 0) {
        return -1;// indicate error
    }
    //copy arrays and convert to uppercase
    char answer_copy[BUFFER_SIZE];
    char guess_copy[BUFFER_SIZE];
    strcpy(answer_copy, answer);
    strcpy(guess_copy, guess);
    become_uppercase(answer_copy);
    become_uppercase(guess_copy);

    int yellows = 0;//initialise variable
    for (int i = 0; i < WORD_LEN; i++){
        if (guess_copy[i] == answer_copy[i])
            {guess_copy[i] = '*';
            answer_copy[i] = '*';}//change two copy arrys
    }
    for (int i = 0; i < WORD_LEN; i++){
        if (guess_copy[i] != '*'){
            for (int j = 0; j < WORD_LEN; j++){
                if (answer_copy[j] != '*' && guess_copy[i] == answer_copy[j]){
                    yellows++;
                    answer_copy[j] = '*';
                    break;
                }
            }
        }
    }
    return yellows;
}
// helper function for testing
void check_result(char answer[], char guess[], int expected_greens, int expected_yellows) {
    int g = num_greens(answer, guess);
    int y = num_yellows(answer, guess);
    assert(g == expected_greens);
    assert(y == expected_yellows);
}

void test(void){
    // 1.ALL GREEN(NO YELLOW)
    check_result("APPLE", "APPLE", 5, 0);
    //2.ALL YELLOW(NO GREEN)
    check_result("APPLE", "PLEAP", 0, 5);
    //3.NOT MATCH AT ALL(UNMARKED)
    check_result("APPLE", "ZOOZY", 0, 0);
    //4.MIXED-GREEN-YELLOW-UNMARKED
    check_result("HELLO", "WORLD", 1, 1);
    //4.1 SPECIAL SITUATIONS- SWAPPED
    check_result("ALLEY", "APPLE", 1, 2);
    //4.1.1 Should give same result
    check_result("APPLE", "ALLEY", 1, 2);
    //4.2  REPEATED LETTERS
    check_result("PLANT", "HELLO", 0, 1);
    //4.3 SAME IN DIFFERENT PLACE
    check_result("LEVEL", "LLAMA", 1, 1);
    //4.4 MULTIPLE REPEATED LETTERS
    check_result("BANAL", "CANAL", 4, 0);
    check_result("BANAL", "ANANA", 0, 3);
    //5.Capitalization
    check_result("APPLE", "apple", 5, 0);
    //6.Invalid Input
    check_result("APPLE","AB12C",-1,-1);
    check_result("APPLE","TOOLONG",-1,-1);//MORE THAN FIVE
    check_result("APPLE","TO1234567",-1,-1);
    check_result("APPLE","TOO",-1,-1);//LESS THAN FIVE
    check_result("APPLE","",-1,-1);//NULL
    check_result("APPLE","A!C5.",-1,-1);
    check_result("APPLE","A C-1E",-1,-1);
}
