#include <iostream>
#include <vector>


struct position
{
    int x;
    int y;
};

struct plateau
{
    int width;
    int height;
};

enum class directions 
{
    top,
    down,
    right,
    left,
};


struct snake
{
    std::vector<position> body {{.x = 1, .y = 1},{.x = 2, .y = 1}};
    directions direction {directions::right};
    int score {0};
    position tete {
        .x = 3,
        .y = 1,
    };
}; 

const int offset_x = 1;
const int offset_y = 1;