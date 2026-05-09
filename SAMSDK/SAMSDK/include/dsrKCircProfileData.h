/* -*- mode: c++ -*- */
#ifndef dsrKCircProfileData_h
#define dsrKCircProfileData_h

// Begin local includes
#include <dsrKProfileData.h>
//
// Forward declarations
//

class kbpCBeamProfile;

//
// Class definition
//

class dsrKCircProfileData : public dsrKProfileData
{
public:

    dsrKCircProfileData(const kbpCBeamProfile& p);
    ~dsrKCircProfileData();

    dsrKCircProfileData(double area);

    virtual gruProfileData* Copy() const;


private:
    float radius; // 232, 58
    int nArcs; // 236, 59

    double area; // 256, 32
    double I11; // 264, 33
    double I22; // 272, 34
    double J; // 280, 35

    void ComputePoints();

};

#endif  // #ifdef dsrKCircProfileData_h