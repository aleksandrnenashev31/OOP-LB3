#ifndef SNAPSHOT_CONFIG_HPP
#define SNAPSHOT_CONFIG_HPP

#include "position.hpp"

struct SnapshotConfig{
    int window_height = 41;
    int window_width = 21;
    Position_t window_center = {10, 20};
};

#endif