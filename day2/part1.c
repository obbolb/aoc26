#include <assert.h>
#include <stdio.h>
typedef enum Waypoint Waypoint;
enum Waypoint
{
   R = 0, O, Y, G, B, V
};

Waypoint 
waypoint_char_to_enum(char waypoint_char)
{
    Waypoint waypoint;
    switch(waypoint_char)
    {
        case 'r':
            waypoint = R;
            break;
        case 'o':
            waypoint = O;
            break;
        case 'y':
            waypoint = Y;
            break;
        case 'g':
            waypoint = G;
            break;
        case 'b':
            waypoint = B;
            break;
        case 'v':
            waypoint = V;
            break;
            
    }
    return waypoint;
}

int 
main()
{
    // distance from waypoint to waypoint
    // distances[from][to]
    float distances[6][6] = {0};

    for(Waypoint start = R; start <= V; start += 1)
    {
        for(Waypoint end = R; end <= V; end += 1)
        {
            if(start == end) 
            {
                distances[start][end] = 6;
            }
            else if(start < end)
            {
                distances[start][end] = end - start;
            }
            else if (start > end)
            {
                distances[start][end] = 6 - (start - end);
            }
        }
    }

    FILE* input_file = fopen("input.txt", "rb");
    if(input_file == NULL)
    {
        perror("error file");
        return -1;
    }

    int total_distance = 0;
    Waypoint start = R;
    Waypoint end = 0;
    char end_char;
    while((end_char = fgetc(input_file)) != EOF && end_char != '\n')
    {
        end = waypoint_char_to_enum(end_char);
        total_distance += distances[start][end];
        start = end;
    }
    printf("total distanced: %d", total_distance);
}