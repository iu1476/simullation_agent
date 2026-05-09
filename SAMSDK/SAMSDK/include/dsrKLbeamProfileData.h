/* -*- mode: c++ -*- */
#ifndef dsrKLbeamProfileData_h
#define dsrKLbeamProfileData_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dsrKLbeamProfileData.h
//
//


//
// Includes
//

// Begin local includes
#include <dsrKProfileData.h>


//
// Forward declarations
//

class g3dPoint;
class g3dVector;
class kbpCBeamProfile;

//
// Class definition
//

class dsrKLbeamProfileData: public dsrKProfileData
{
public:

    dsrKLbeamProfileData(const kbpCBeamProfile& p);
    ~dsrKLbeamProfileData();

    virtual dsrKProfileData* Copy() const;

protected:

};

#endif  // #ifdef dsrKLbeamProfileData_h

