#ifndef CURSOR_HPP
#define CURSOR_HPP

#include "position.hpp"

class Cursor { 
private:
    Position_t position_;
    int window_size_;
public:
    Cursor(Position_t position, int window_size);
    void MoveCursorUp();
    void MoveCursorDown();
    void MoveCursorLeft();
    void MoveCursorRight();
    Position_t GetPosition() {return position_;};
};

#endif