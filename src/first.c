#include "../include/first.h"

int FIRSTLAB() { 
    const char *filename = "test.txt";
    FILE *myfile = fopen(filename, "rt");
    
    if (myfile == NULL) {
        printf("Не удалось открыть файл: %s\nПроверьте правильность пути.\n", filename);
        return 1;
    }

    char text[MAXLINE];
    int in_mc = 0; 
    int in_dq = 0; 
    int in_sq = 0; 

    while (fgets(text, sizeof(text), myfile) != NULL) {
        int in_sc = 0;
        
        for (int i = 0; text[i] != '\0' && text[i] != '\n'; i++) {
            
            if (!in_mc && !in_sc && !in_dq && !in_sq && text[i] == '/' && text[i+1] == '*') {
                in_mc = 1;
                printf("%c%c", text[i], text[i+1]);
                i++; 
                continue;
            }
            if (in_mc && text[i] == '*' && text[i+1] == '/') {
                in_mc = 0;
                printf("%c%c", text[i], text[i+1]);
                i++; 
                continue;
            }
            if (!in_mc && !in_sc && !in_dq && !in_sq && text[i] == '/' && text[i+1] == '/') {
                in_sc = 1;
            }
            if (in_mc || in_sc) {
                printf("%c", text[i]);
                continue;
            }
            if (!in_dq && !in_sq) {
                if (text[i] == '"') {
                    in_dq = 1;
                } else if (text[i] == '\'') {
                    in_sq = 1;
                }
            } 
            else if (in_dq && text[i] == '"' && (i == 0 || text[i-1] != '\\')) {
                in_dq = 0;
            } else if (in_sq && text[i] == '\'' && (i == 0 || text[i-1] != '\\')) {
                in_sq = 0;
            }

            if (!in_mc && !in_sc && !in_dq && !in_sq) {
                if (text[i] == '?') {
                    printf("\033[94m?\033[0m"); 
                    continue;
                }

                else if (text[i] == ':' && (text[i+1] != ':' && (i==0 || text[i-1] != ':'))) {
                    printf("\033[94m:\033[0m");
                    continue;
                }
            }
            printf("%c", text[i]);
        }
        printf("\n");
    }
    
    fclose(myfile);
    return 0;
}