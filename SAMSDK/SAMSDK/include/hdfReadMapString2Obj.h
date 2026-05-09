#ifndef hdfReadMapString2Obj_h
#define hdfReadMapString2Obj_h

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
#include <clsReadMapString2Obj.h>
#include <clsCollectionType.h>
#include <cowMap.h>
#include <QString>
#include <hdf5.h>
// End local includes
class hdfMementoRead;
class clsClassRegistrar;

typedef hdfMementoRead* hdfMementoReadP;
COWMAP_ITER_DECL(QString, hdfMementoReadP, string2MementoReadMap);

class hdfReadMapString2Obj : public clsReadMapString2Obj
{
public:

    hdfReadMapString2Obj(const hid_t&, const clsClassRegistrar&, clsCollectionType = cls_ColNotACollectionT);
    virtual ~hdfReadMapString2Obj();

    virtual int Size(void);
    virtual int Next(void);
    virtual QString ReadKey(void);

    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    bool first; // 8, 1
    int m_size; // 24, 6
    QString m_Key; // 32, 4; 40, 5
    string2MementoReadMap mementoMap; // 48, 
    string2MementoReadMapIT* iter; // 72, 9
    const clsClassRegistrar& reg; // 80, 10

    clsIntCOW* m_CowRet; // 88, 11
    typTypeTag m_CowType; // 96, 24

private:
    // Disabled.
    hdfReadMapString2Obj& operator= (const hdfReadMapString2Obj&);
    hdfReadMapString2Obj(const hdfReadMapString2Obj&);
};

#endif