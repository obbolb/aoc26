#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_COUNT(arr) (sizeof((arr)) / sizeof((arr)[0]))

int
main()
{
    FILE* input_file = fopen("input.txt", "rb");

    char line_buffer[256];
    int id_count = 0;

    while(fgets(line_buffer, 256, input_file) != NULL)
    {
        id_count += 1;
    }

    int* ids = (int*)calloc(sizeof(int), id_count);

    rewind(input_file);
    int i = 0;
    int id_max = 0;
    while(fgets(line_buffer, 256, input_file) != NULL)
    {
        ids[i] = strtol(line_buffer, NULL, 10);
        if(ids[i] > id_max)
        {
            id_max = ids[i];
        }
        i += 1;
    }

    int* id_occurences = (int*)calloc(sizeof(int), (id_max + 1));

    for(int i = 0; i < id_count; i += 1)
    {
        id_occurences[ids[i]] += 1;
    }

    int ids_most_common[3] = {0};
    for(int i = 0; i < id_max; i += 1)
    {
        int least_common_index = 0; // least common index among the most_common_indexes array
        for(int j = 0; j < 3; j += 1)
        {
            if(id_occurences[ids_most_common[j]] <= id_occurences[ids_most_common[least_common_index]])
            {
                least_common_index = j;
            }
        }

        if(id_occurences[i] >= id_occurences[ids_most_common[least_common_index]])
        {
            ids_most_common[least_common_index] = i;
        }

    }

    int product = 1;
    for(int i = 0; i < ARRAY_COUNT(ids_most_common); i += 1)
    {
        product *= ids_most_common[i];
    }
    printf("answer is %d\n", product);
}
