#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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

    char c;
    int waypoint_count = 0;
    Waypoint* waypoints = NULL;

    while((c = fgetc(input_file)) != EOF && c != '\n')
    {
        waypoint_count += 1;
    }
    rewind(input_file);

    waypoints = (Waypoint*)calloc(sizeof(Waypoint), waypoint_count);

    for(int i = 0; i < waypoint_count; i++)
    {
        waypoints[i] = waypoint_char_to_enum(fgetc(input_file));
    }

    // arrange waypoints
    Waypoint start = R;
    for(int i = 0; i < (waypoint_count - 1); i += 1)
    {
        // the most optimal point would be the same point as start and the next would be waypoint - 1 and so on
        Waypoint optimal_waypoint = start; 
        int optimal_waypoint_index = -1;

        // find optimal waypoint to swap with
        do 
        {
            bool found = false;
            for(int j = i; j < waypoint_count; j += 1)
            {
                if(waypoints[j] == optimal_waypoint) 
                {
                    optimal_waypoint_index = j;
                    found = true;
                    break;
                }
            }
            if(found) break;
            optimal_waypoint = optimal_waypoint == R ? V : optimal_waypoint - 1; // decrement with wraparound
        } while(optimal_waypoint != start); // shouldnt really reach here too lazy to do this properly

        // swap with optimal index
        Waypoint temp = waypoints[i];
        waypoints[i] = waypoints[optimal_waypoint_index];
        waypoints[optimal_waypoint_index] = temp;

        start = waypoints[i];
    }

    // now find total distance travelled :)
    int total_distance = 0;
    start = R;
    for(int i = 0; i < waypoint_count; i++)
    {
        Waypoint end = waypoints[i];
        total_distance += distances[start][end];
        start = end;
    }
    printf("total distance = %d\n", total_distance);
}