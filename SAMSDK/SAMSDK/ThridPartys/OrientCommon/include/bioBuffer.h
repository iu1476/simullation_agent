/* -*- mode: c++ -*- */
#ifndef   bioBuffer_h
#define   bioBuffer_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/

// Begin local includes
#include <qglobal.h>


class bioBuffer
{
public:
   ~bioBuffer ();
    bioBuffer (uint = 0);

private:
    bioBuffer (const bioBuffer &); // not implemented!
    bioBuffer &operator = (const bioBuffer &); // not implemented!

private:
    static const uint default_size;

public:
    uint buffLen();

    uint wr_off; // 0, 0
    uint rd_off; // 4, 1
    const uint buflen; // 8, 2
    char* const bufptr; // 16, 2

private:
    char* prvptr;
};
#endif  /*bio_Buffer_h*/
