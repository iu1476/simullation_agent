#ifndef idbReadMapString2Obj_h
#define idbReadMapString2Obj_h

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
// End local includes

class bioIfilter;
class idbMementoRead;
class clsClassRegistrar;

typedef idbMementoRead* idbMementoReadP;
COWMAP_ITER_DECL(QString, idbMementoReadP, string2MementoReadMap);

class idbReadMapString2Obj : public clsReadMapString2Obj
{
public:

    idbReadMapString2Obj(bioIfilter&, const clsClassRegistrar&, clsCollectionType = cls_ColNotACollectionT);
    virtual ~idbReadMapString2Obj();

    virtual int Size(void);
    virtual int Next(void);
    virtual QString ReadKey(void);

    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    bool first; // 8, 1
    bioIfilter& ifilt; // 16, 2
    int m_size; // 24, 6
    QString m_Key; // 32, 4; 40, 5
    string2MementoReadMap mementoMap; // 48, 
    string2MementoReadMapIT* iter; // 72, 9
    const clsClassRegistrar& reg; // 80, 10

    clsIntCOW* m_CowRet; // 88, 11
    typTypeTag m_CowType; // 96, 24

private:
    // Disabled.
    idbReadMapString2Obj& operator= (const idbReadMapString2Obj&);
    idbReadMapString2Obj(const idbReadMapString2Obj&);
};

#endif