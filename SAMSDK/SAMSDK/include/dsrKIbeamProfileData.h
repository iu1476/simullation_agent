/* -*- mode: c++ -*- */
#ifndef dsrKIbeamProfileData_h
#define dsrKIbeamProfileData_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dsrK_IbeamProfileData.h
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

class kbpCBeamProfile;
//
// Class definition
//

class dsrKIbeamProfileData : public dsrKProfileData
{
public:

    dsrKIbeamProfileData(const kbpCBeamProfile& p);
    ~dsrKIbeamProfileData();

    virtual gruProfileData* Copy() const;

protected:

};

#endif  // #ifdef dsrKIbeamProfileData_h