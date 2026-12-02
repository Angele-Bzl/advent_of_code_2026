#include <fcntl.h>
#include <stdio.h>
#include <errno.h>

#include "../../get_next_line.h"

#define MOST_COMMON_COUNT 7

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

    // will do this 3 times as we want the three least common IDs
    for (int count = 0 ; count < 3 ; count++){
        int least_common_ID = 0;
        int least_common_count = MOST_COMMON_COUNT;
        // check which ID came the least often
        for (int i = 0 ; i < 1000 ; i++){
            if (tbl[i] < least_common_count && tbl[i] > 0){
                least_common_count = tbl[i];
                least_common_ID = i;
            }
        }
        // clear this ID from the table
        for (int i = 0 ; i < 1000 ; i++){
            if (i == least_common_ID){
                tbl[i] = 0;
            }
        }
        result *= least_common_ID;
    }
    // final result
    printf("%ld\n", result);
}