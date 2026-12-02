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

    int ids_least_common[3] = {0};
    for(int i = 0; i < id_max; i += 1)
    {
        if(id_occurences[i] == 0)
        {
            continue;
        }

        int index_to_replace = 0; // most common id among the most_common_ids array
        for(int j = 0; j < 3; j += 1)
        {
            if(id_occurences[ids_least_common[j]] == 0)
            {
                index_to_replace = j;
                break;
            }
            else if(id_occurences[ids_least_common[j]] >= id_occurences[ids_least_common[index_to_replace]])
            {
                index_to_replace = j;
            }
        }

        int id_to_replace = ids_least_common[index_to_replace];
        if(id_occurences[id_to_replace] == 0 ||
           id_occurences[i] <= id_occurences[id_to_replace])
        {
            ids_least_common[index_to_replace] = i;
        }

    }

    int product = 1;
    for(int i = 0; i < ARRAY_COUNT(ids_least_common); i += 1)
    {
        product *= ids_least_common[i];
    }
    printf("answer is %d\n", product);
}
