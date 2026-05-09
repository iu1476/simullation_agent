/* -*- mode: c++ -*- */
#ifndef   bioOdevice_h
#define   bioOdevice_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/


//
// Forward Declarations
//

class bioOdevice;
class bioBuffer;


//
// Included files
//

// Begin local includes
#include <qglobal.h>


//
// Class definition - bioOdevice
//

class bioOdevice
{
public:
    virtual ~bioOdevice();

    virtual void donePushing();

protected:
    bioOdevice(bioBuffer* = 0);

private:
    bioOdevice(const bioOdevice&); // not implemented!

    bioOdevice& operator=(const bioOdevice&); // not implemented!

public:
    uint oRemnant(char*&);

    void oConsume(uint);

    virtual void pushFull() = 0;

    virtual bioBuffer& pullEmpty() = 0;

protected:
    bioBuffer* ocurrent; // 8, 1
};


#endif  /*bio_Odevice_h*/