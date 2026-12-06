#ifndef FIELD_AND_MOVEMENT_INTERFACE_HPP
#define FIELD_AND_MOVEMENT_INTERFACE_HPP

#include "fundamental/world/interfaces/allowing_movement_world.hpp"
#include "fundamental/world/interfaces/field_accesible_world.hpp"

class fieldAndMovementInterface : public allowingMovementWorld, public fieldAccessibleWorld{};

#endif