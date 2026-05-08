#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 300

// Cấu trúc lưu từ và số lần xuất hiện
typedef struct Word {

    char word[100];
    int count;

} Word;

// Hàm chuyển chuỗi thành chữ thường
void toLowerCase(char str[]) {

    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// Hàm kiểm tra từ đã tồn tại chưa
int findWord(Word words[], int size, char str[]) {

    for (int i = 0; i < size; i++) {

        if (strcmp(words[i].word, str) == 0) {
            return i;
        }
    }

    return -1;
}

// Hàm sort alphabet
void sortWords(Word words[], int size) {

    for (int i = 0; i < size - 1; i++) {

        for (int j = i + 1; j < size; j++) {

            if (strcmp(words[i].word, words[j].word) > 0) {

                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

// Hàm main
int main() {

    Word words[MAX_WORDS];

    int size = 0;

    char line[1000];

    // Đọc nhiều dòng tới EOF
    while (fgets(line, sizeof(line), stdin) != NULL) {

        char currentWord[100];
        int index = 0;

        for (int i = 0; ; i++) {

            // Nếu là chữ cái
            if (isalpha(line[i])) {

                currentWord[index++] = tolower(line[i]);
            }

            // Kết thúc 1 từ
            else {

                if (index > 0) {

                    currentWord[index] = '\0';

                    int pos = findWord(words, size, currentWord);

                    // Nếu chưa tồn tại
                    if (pos == -1) {

                        strcpy(words[size].word, currentWord);

                        words[size].count = 1;

                        size++;
                    }

                    // Nếu đã tồn tại
                    else {

                        words[pos].count++;
                    }

                    index = 0;
                }

                // Kết thúc dòng
                if (line[i] == '\0') {
                    break;
                }
            }
        }
    }

    // Sort alphabet
    sortWords(words, size);

    // In kết quả
    for (int i = 0; i < size; i++) {

        printf("%s %d\n", words[i].word, words[i].count);
    }

    return 0;
}