#include "functions.h"

int calculateDistance(Position p1, Position p2) {
    int xDistance = p2.x - p1.x;
    int yDistance = p2.y -  p1.y;

    if (xDistance < 0) {
        xDistance = -xDistance;
    }

    if (yDistance < 0) {
        yDistance = -yDistance;
    }

    return xDistance + yDistance;
}