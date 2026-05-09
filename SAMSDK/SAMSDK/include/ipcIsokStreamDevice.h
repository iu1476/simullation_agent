/* -*- mode: c++ -*- */
#ifndef ipcIsokStreamDevice_h
#define ipcIsokStreamDevice_h

//
// Forward Declarations
//

//
// Included files
//

// Begin local includes

#include <bioIdevice.h>
#include <ipcSocket.h>


//
// Class definition - ipcIsokStreamDevice
//

class ipcIsokStreamDevice : public bioIdevice
{
public:
    ~ipcIsokStreamDevice();
    ipcIsokStreamDevice(const ipcSocket&);

private:
    ipcIsokStreamDevice(const ipcIsokStreamDevice&); // not implemented!

    ipcIsokStreamDevice& operator=(const ipcIsokStreamDevice&); // not implemented!

public:
    void pushEmpty();

    bioBuffer& pullFull();

    void donePulling();

protected:
    virtual uint read(char*, uint);

private:
    ipcSocket con; // 16, 2
    bioBuffer* buffer; // 24, 3
};


#endif  /*ipc_IsokStreamDevice_h*/
