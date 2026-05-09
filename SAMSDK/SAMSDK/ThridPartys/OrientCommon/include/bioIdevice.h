/* -*- mode: c++ -*- */
#ifndef   bioIdevice_h
#define   bioIdevice_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/

class bioBuffer;

// Begin local includes
#include <qglobal.h>


class bioIdevice
{
public:
    virtual ~bioIdevice ();
    virtual void donePulling ();

protected:
    bioIdevice (bioBuffer * = 0);

private:
    bioIdevice (const bioIdevice &); // not implemented!

    bioIdevice& operator=(const bioIdevice &); // not implemented!

public:
    uint iRemnant (char *&);
    void iConsume (uint);

protected:
    virtual void pushEmpty () = 0;
    virtual bioBuffer &pullFull  () = 0;
    bioBuffer *icurrent; // 8, 1
};
#endif  /*bio_Idevice_h*/
