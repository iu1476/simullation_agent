#ifndef gdyVArrayZId_h
#define gdyVArrayZId_h

// Begin local includes
#include <omuVarray.h>

class gdyZId
{
public:
    gdyZId() : id(0), zval(0.0), x(0), y(0), z(0) {};

    gdyZId(int i, float depth = 0.0, float _x = 0, float _y = 0, float _z = 0)
        : id(i), zval(depth), x(_x), y(_y), z(_z) {};

    gdyZId(const gdyZId& zid) {
        id = zid.id;
        zval = zid.zval;
        x = zid.x;
        y = zid.y;
        z = zid.z;
    }

    ~gdyZId() {};

    bool operator==(const gdyZId& zid) const { return zid.id == id && zid.zval == zval; }

    int id;
    float zval;

    float x;
    float y;
    float z;

};

typedef omuVarray<gdyZId> gdyVArrayZId;

#endif