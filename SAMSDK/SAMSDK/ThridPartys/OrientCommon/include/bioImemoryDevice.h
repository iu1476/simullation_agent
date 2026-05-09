/* -*- mode: c++ -*- */

#ifndef bioImemoryDevice_h
#define bioImemoryDevice_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/


//
// Forward Declarations
//

class bioImemoryDevice;


//
// Included files
//

// Begin local includes

#include <bioIdevice.h>


//
// Class definition - bioImemoryDevice
//

class bioImemoryDevice : public bioIdevice
{
public:
    ~bioImemoryDevice();
    bioImemoryDevice(bioBuffer&);

private:
    bioImemoryDevice(const bioImemoryDevice&); // not implemented!

    bioImemoryDevice& operator=(const bioImemoryDevice&); // not implemented!

public:
    void pushEmpty();

    bioBuffer& pullFull();
};


#endif  /*bioImemoryDevice_h*/