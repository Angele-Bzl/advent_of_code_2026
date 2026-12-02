#include <fcntl.h>
#include <stdio.h>
#include <errno.h>

#include "../../get_next_line.h"

#define PATTERN "roygbv"
#define PATTERN_LENGTH 6

int main(){
    // open the input file
    int fd = open("day_02/input", O_RDONLY);
    if (fd == -1){
        printf("error: %d\n", errno);
        exit(1);
    }

    long result = 0;
    char* str = get_next_line(fd);
    int step = 0;
    // char previous_color = 'r';
    size_t previous_color_i = 0;
    char next_color = '\0';
    size_t next_color_i = 0;
    int distance = 0;
    while (str[step]){
        // find the letter
        next_color = str[step];
        printf("next_color = %c\n", str[step]);
        // compare it to the letter in the pattern
        for (next_color_i = 0 ; next_color_i < PATTERN_LENGTH ; next_color_i++){
            if (PATTERN[next_color_i] == next_color){
                break ;
            }
        }
        printf("next color i = %zu | previous color i = %zu\n", next_color_i, previous_color_i);
        // count the distance between the previous and the new letter
        distance = next_color_i - previous_color_i;
        if (distance <= 0){
            distance = distance + PATTERN_LENGTH;
        }
        printf("distance = %d\n", distance);
        result += distance;
        // update the step
        previous_color_i = next_color_i;
        step++;
    }

    // go through the string input to find the biggest next color
    // move every color-step after the previous step from +1
    // move the biggest step to previous step +1
    // update de step
    
    // final result
    printf("result: %ld\n", result);
}