/* -*- mode: c++ -*- */
#ifndef caxElemGeomSense_h
#define caxElemGeomSense_h

// List of other headers included start
// Begin local includes
#include <caxStruct.h>
#include <caxEnum.h>
#include <caxConstants.h>


// End local includes

// List of other headers included end

class caxElemGeomSense
{

private:

    bool consistentSense;

public:

    caxElemGeomSense();

    caxElemGeomSense(bool flag);

    ~caxElemGeomSense();

    bool ConsistentSense() const { return consistentSense; }
    void SetConsistentSense(bool flag) { consistentSense = flag; }

    // Operators 
    caxElemGeomSense& operator=(const caxElemGeomSense&);
    bool operator==(const caxElemGeomSense&) const;
    bool operator!=(const caxElemGeomSense&) const;


};

//---------------------------------------------------------------------------------------
#endif //caxElemGeomSense_h