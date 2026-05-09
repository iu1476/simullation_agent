/* -*- mode: c++ -*- */
#ifndef dsrKPipeProfileData_h
#define dsrKPipeProfileData_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dsrK_PipeProfileData.h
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

class dsrKPipeProfileData: public dsrKProfileData
{
public:

    dsrKPipeProfileData(const kbpCBeamProfile& p);
    ~dsrKPipeProfileData();

    virtual gruProfileData* Copy() const;

    virtual int NumLoops() const;


protected:

    int nArcs;

};

#endif  // #ifdef dsrK_PipeProfileData_h

