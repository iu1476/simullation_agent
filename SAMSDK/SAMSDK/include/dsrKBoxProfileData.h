/* -*- mode: c++ -*- */
#ifndef dsrKBoxProfileData_h
#define dsrKBoxProfileData_h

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

class dsrKBoxProfileData : public dsrKProfileData
{
public:

    dsrKBoxProfileData(const kbpCBeamProfile& p);
    ~dsrKBoxProfileData();

    virtual gruProfileData* Copy() const;

    virtual int NumLoops() const;

protected:

};

#endif  // #ifdef dsrKBoxProfileData_h