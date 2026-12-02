#include <fcntl.h>
#include <stdio.h>
#include <errno.h>

#include "../../get_next_line.h"

int main(){
    // open the input file
    int fd = open("day_01/input", O_RDONLY);
    if (fd == -1){
        printf("error: %d\n", errno);
        exit(1);
    }

    char* str;
    long result = 1;
    int tbl[1000] = {0};
    
    // fills up a table with how many times each ID appear (the index is used as the ID)
    while ((str = get_next_line(fd))){
        tbl[atoi(str)] += 1;
    }

    // will do this 3 times as we want the three most common IDs
    for (int count = 0 ; count < 3 ; count++){
        int most_common_ID = 0;
        int most_common_count = 0;
        // check which ID came the most often
        for (int i = 0 ; i < 1000 ; i++){
            if (tbl[i] > most_common_count){
                most_common_count = tbl[i];
                most_common_ID = i;
            }
        }
        // clear this ID from the table
        for (int i = 0 ; i < 1000 ; i++){
            if (i == most_common_ID){
                tbl[i] = 0;
            }
        }
        result *= most_common_ID;
    }
    // final result
    printf("result: %ld\n", result);
}