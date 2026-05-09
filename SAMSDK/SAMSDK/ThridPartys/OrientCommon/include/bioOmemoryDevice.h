/* -*- mode: c++ -*- */
#ifndef bioOmemoryDevice_h
#define bioOmemoryDevice_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/


//
// Forward Declarations
//

class bioOmemoryDevice;


//
// Included files
//

// Begin local includes

#include <bioOdevice.h>


//
// Class definition - bioOmemoryDevice
//

class bioOmemoryDevice : public bioOdevice
{
public:
    ~bioOmemoryDevice();
    bioOmemoryDevice(bioBuffer&);

private:
    bioOmemoryDevice(const bioOmemoryDevice&); // not implemented!

    bioOmemoryDevice& operator=(const bioOmemoryDevice&); // not implemented!

public:
    bioBuffer& pullEmpty();

    void pushFull();
};


#endif  /*bioOmemoryDevice_h*/