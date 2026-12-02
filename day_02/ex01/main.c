#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "../../get_next_line.h"

#define PATTERN "roygbv"
#define PATTERN_LENGTH 6

int count_path(char* str){
    long result = 0;
    int step = 0;
    size_t previous_color_i = 0;
    char next_color = '\0';
    size_t next_color_i = 0;
    int distance = 0;
    while (str[step]){
        // find the letter
        next_color = str[step];
        // compare it to the letter in the pattern
        for (next_color_i = 0 ; next_color_i < PATTERN_LENGTH ; next_color_i++){
            if (PATTERN[next_color_i] == next_color){
                break ;
            }
        }
        // count the distance between the previous and the new letter
        distance = next_color_i - previous_color_i;
        if (distance <= 0){
            distance = distance + PATTERN_LENGTH;
        }
        result += distance;
        // update the step
        previous_color_i = next_color_i;
        step++;
    }

    // final result
    return (result);
}

int main(){
    // open the input file
    int fd = open("day_02/input", O_RDONLY);
    if (fd == -1){
        printf("error: %d\n", errno);
        exit(1);
    }

    // Prepare variables
    long result = 0;
    char* str = get_next_line(fd);
    char* new_path = NULL;
    new_path = malloc(sizeof(char)*1);
    new_path[0] = '\0';
    size_t step = 0;
    size_t count = 0;

    // Manage the first letter
    while (str[step]){
        if (str[step] == PATTERN[0]){
            count++;
        }
        step++;
    }
    char* new_path_block = NULL;
    new_path_block = malloc(sizeof(char) * count);
    memset(new_path_block, PATTERN[0], count);
    new_path_block[count] = '\0';
    new_path = ft_strjoin(new_path, new_path_block);
    free(new_path_block);

    // Go through each letter from the furthest to the nearest
    for (int i = PATTERN_LENGTH ; i > 0 ; i--){
        step = 0;
        count = 0;
        while (str[step]){
            if (str[step] == PATTERN[i]){
                count++;
            }
            step++;
        }
        new_path_block = malloc(sizeof(char) * count);
        memset(new_path_block, PATTERN[i], count);
        new_path_block[count] = '\0';
        new_path = ft_strjoin(new_path, new_path_block);
        free(new_path_block);
    }
    result = count_path(new_path);
    free(new_path);
    
    // final result
    printf("result: %ld\n", result);
}