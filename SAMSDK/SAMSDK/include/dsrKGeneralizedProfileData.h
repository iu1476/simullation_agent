/* -*- mode: c++ -*- */
#ifndef dsrKGeneralizedProfileData_h
#define dsrKGeneralizedProfileData_h

// Begin local includes
#include <gruProfileData.h>

//
// Forward declarations
//

class kbpCBeamProfile;
class kseCSection;

//
// Class definition
//

class dsrKGeneralizedProfileData : public gruProfileData
{
public:

    dsrKGeneralizedProfileData(
        const kbpCBeamProfile& p,
        const kseCSection& s
    );
    ~dsrKGeneralizedProfileData();

    dsrKGeneralizedProfileData(double area);

    virtual gruProfileData* Copy() const;

private:
    int nArcs;

    void ComputePoints();

};

#endif  // #ifdef dsrKGeneralizedProfileData_h