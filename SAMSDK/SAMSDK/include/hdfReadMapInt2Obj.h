#ifndef hdfReadMapInt2Obj_h
#define hdfReadMapInt2Obj_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
// Modification history:
//
// Class that reads a list of objects off the ipc soket filter by constructing
// mementos for each object in the list.
////////////////////////////////////////////////////////////////////////// */

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsReadMapInt2Obj.h>
#include <clsCollectionType.h>
#include <cowMap.h>
#include <hdf5.h>
// End local includes
class hdfMementoRead;
class clsClassRegistrar;

typedef hdfMementoRead* hdfMementoReadP;
COWMAP_ITER_DECL(int, hdfMementoReadP, int2MementoReadMap);

class hdfReadMapInt2Obj : public clsReadMapInt2Obj
{
public:

    hdfReadMapInt2Obj(const hid_t&, const clsClassRegistrar&, clsCollectionType = cls_ColNotACollectionT);
    virtual ~hdfReadMapInt2Obj();

    virtual int Size(void);
    virtual int Next(void);
    virtual int ReadKey(void);

    virtual void* ReadObjPtr(typTypeTag cid);
    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    bool first; // 8, 1
    int m_size; // 24, 6
    int m_Key; // 32, 4; 40, 5
    int2MementoReadMap mementoMap; // 48, 
    int2MementoReadMapIT* iter; // 72, 9
    const clsClassRegistrar& reg; // 80, 10

    clsIntCOW* m_CowRet; // 88, 11
    typTypeTag m_CowType; // 96, 24

private:
    // Disabled.
    hdfReadMapInt2Obj& operator= (const hdfReadMapInt2Obj&);
    hdfReadMapInt2Obj(const hdfReadMapInt2Obj&);
};

#endif