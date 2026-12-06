#ifndef POSITION_HPP
#define POSITION_HPP

struct Position_t { 
    int x; 
    int y; 

    bool operator==(const Position_t& other) const {
        return (x == other.x && y == other.y);
    }
    bool operator!=(const Position_t& other) const {
        return !(*this == other);
    }

    Position_t operator+(const Position_t& right) const{
        return (Position_t) {x+right.x, y+right.y};
    }

    Position_t operator-(const Position_t& right) const{
        return (Position_t) {x-right.x, y-right.y};
    }

    bool InArea(Position_t left_bottom, Position_t right_top){
        return (left_bottom.x <= x && left_bottom.y <= y && right_top.x >= x && right_top.y >= y);
    }

    Position_t operator+(const int& right) const{
        return (Position_t) {x+right, y+right};
    }

    Position_t operator-(const int& right) const{
        return *this + -right;
    }
};

#endif