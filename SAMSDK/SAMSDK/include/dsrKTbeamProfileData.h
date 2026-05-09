/* -*- mode: c++ -*- */
#ifndef dsrKTbeamProfileData_h
#define dsrKTbeamProfileData_h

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

class dsrKTbeamProfileData : public dsrKProfileData
{
public:

    dsrKTbeamProfileData(const kbpCBeamProfile& p);
    virtual ~dsrKTbeamProfileData();

    virtual gruProfileData* Copy() const;

protected:

};

#endif  // #ifdef dsrKTbeamProfileData_h