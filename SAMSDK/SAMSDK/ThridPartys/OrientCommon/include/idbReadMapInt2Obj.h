#ifndef idbReadMapInt2Obj_h
#define idbReadMapInt2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsReadMapInt2Obj.h>
#include <cowMap.h>
// End local includes

class bioIfilter;
class idbMementoRead;
class clsClassRegistrar;

typedef idbMementoRead* idbMementoReadP;
COWMAP_ITER_DECL(int, idbMementoReadP, int2MementoReadMap);

class idbReadMapInt2Obj : public clsReadMapInt2Obj
{
public:

    idbReadMapInt2Obj(bioIfilter&, const clsClassRegistrar&);
    virtual ~idbReadMapInt2Obj();

    virtual int Size(void);
    virtual int Next(void);
    virtual int ReadKey(void);

    virtual void* ReadObjPtr(typTypeTag cid);
    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    bool first; // 8, 1
    bioIfilter& ifilt; // 16, 2
    int m_size; // 24, 6
    int m_Key; // 28, 7
    int2MementoReadMap mementoMap; // 32,
    int2MementoReadMapIT* iter; // 56, 7
    const clsClassRegistrar& reg; // 64, 8

    clsIntCOW* m_CowRet; // 72, 9
    typTypeTag m_CowType; // 80, 20

private:
    // Disabled.
    idbReadMapInt2Obj& operator= (const idbReadMapInt2Obj&);
    idbReadMapInt2Obj(const idbReadMapInt2Obj&);
};

#endif