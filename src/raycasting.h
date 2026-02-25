#pragma once

#include <cmath>

#include "player.h"
#include "map.h"


class RayCasting {
private:
    Map map;
    Player player;

public:
    RayCasting(Map& m, xPlayer& p) {
        map = m;
        player = p;
    }
    void wall_collision() {

    };

};