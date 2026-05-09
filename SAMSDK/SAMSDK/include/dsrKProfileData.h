/* -*- mode: c++ -*- */
#ifndef dsrKProfileData_h
#define dsrKProfileData_h

//
// Includes
//

// Begin local includes
#include <gruProfileData.h>


//
// Forward declarations
//
class dsrKScene;

//
// Class definition
//

class dsrKProfileData : public gruProfileData
{
public:

    dsrKProfileData();
    virtual ~dsrKProfileData();

    virtual gruProfileData* Copy() const = 0;
    virtual void Draw(gdrRenderer& renderer, dsrKScene& scene);

protected:

};

#endif  // #ifdef dsrKProfileData_h