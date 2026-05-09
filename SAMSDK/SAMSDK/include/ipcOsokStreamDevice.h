/* -*- mode: c++ -*- */
#ifndef ipcOsokStreamDevice_h
#define ipcOsokStreamDevice_h

// Begin local includes
#include <bioOdevice.h>
#include <ipcSocket.h>

class ipcOsokStreamDevice : public bioOdevice
{

public:
    ~ipcOsokStreamDevice();
    ipcOsokStreamDevice(const ipcSocket&);

private:
    ipcOsokStreamDevice(const ipcOsokStreamDevice&); // not implemented!
    ipcOsokStreamDevice& operator =(const ipcOsokStreamDevice&); // not implemented!

public:
    bioBuffer& pullEmpty();
    void pushFull();
    void flush();

protected:
    virtual uint write(const char*, uint);

private:

    ipcSocket outputSocket;
    static const uint len_off;
    void setOff();
};
#endif  /*ipc_OsokStreamDevice_h*/
