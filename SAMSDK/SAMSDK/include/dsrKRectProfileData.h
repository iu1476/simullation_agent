/* -*- mode: c++ -*- */
#ifndef dsrKRectProfileData_h
#define dsrKRectProfileData_h

//
// Includes
//

// Begin local includes
#include <dsrKProfileData.h>


//
// Forward declarations
//

class kbpCBeamProfile;
//
// Class definition
//

class dsrKRectProfileData : public dsrKProfileData
{
public:

    dsrKRectProfileData(const kbpCBeamProfile& p);
    ~dsrKRectProfileData();

    virtual gruProfileData* Copy() const;

protected:

private:
    double a; // 1136, 142
    double b; // 1144, 143
};

#endif  // #ifdef dsrKRectProfileData_h