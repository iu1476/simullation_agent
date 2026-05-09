#ifndef hdfReadListObj_h
#define hdfReadListObj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsReadListObj.h>
#include <cowList.h>
#include <hdf5.h>
// End local includes

class hdfMementoRead;
class clsClassRegistrar;

typedef hdfMementoRead* hdfMementoReadP;
COWLIST_DECL(hdfMementoReadP, objectReadMementoList);

class hdfReadListObj : public clsReadListObj
{
public:

    hdfReadListObj(const hid_t&, const clsClassRegistrar&);
    virtual ~hdfReadListObj();

    virtual int Size(void);
    virtual int Columns(void);
    virtual int Next(void);

    virtual void* ReadObjPtr(typTypeTag cid);
    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    int m_Columns; // 8, 2
    hid_t group_id; // 16, 2
    int m_size; // 24, 6
    int m_index; // 28, 7
    objectReadMementoList mementoList; // 32
    const clsClassRegistrar& reg; // 64, 8

    clsIntCOW* m_CowRet; // 72, 9
    typTypeTag m_CowType; // 80, 20

private:
    // Disabled.
    hdfReadListObj& operator= (const hdfReadListObj&);
    hdfReadListObj(const hdfReadListObj&);
};

#endif