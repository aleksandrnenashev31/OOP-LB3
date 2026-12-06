#include <stdexcept>
#include "cursor.hpp"

#define INVALID_CURSOR "Invalid cursor coordinate value."

Cursor::Cursor(Position_t position, int window_size) {
    if (position.x < 0 || position.x >= window_size || position.y < 0 || position.y >= window_size) 
        throw std::invalid_argument(INVALID_CURSOR);
    this->position_ = position; 
    this->window_size_ = window_size;
}

void Cursor::MoveCursorUp() {
    if (position_.y >= window_size_-1) return;
    position_ = {position_.x, position_.y+1};
}
void Cursor::MoveCursorDown() {
    if (position_.y <= 0) return;
    position_ = {position_.x, position_.y-1};
}
void Cursor::MoveCursorRight() {
    if (position_.x >= window_size_-1) return;
    position_ = {position_.x+1, position_.y};
}
void Cursor::MoveCursorLeft() {
    if (position_.x <= 0) return;
    position_ = {position_.x-1, position_.y};
}

