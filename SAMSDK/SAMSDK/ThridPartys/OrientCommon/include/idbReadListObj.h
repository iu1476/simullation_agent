#ifndef idbReadListObj_h
#define idbReadListObj_h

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
#include <clsReadListObj.h>
#include <cowList.h>
// End local includes

class bioIfilter;
class idbMementoRead;
class clsClassRegistrar;

typedef idbMementoRead* idbMementoReadP;
COWLIST_DECL(idbMementoReadP, objectReadMementoList);

class idbReadListObj : public clsReadListObj
{
public:

    idbReadListObj(bioIfilter&, const clsClassRegistrar&);
    virtual ~idbReadListObj();

    virtual int Size(void);
    virtual int Columns(void);
    virtual int Next(void);

    virtual void* ReadObjPtr(typTypeTag cid);
    virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
    virtual clsMementoRead* MakeReadObj(void);

private:

    // Data members
    int m_Columns; // 8, 2
    bioIfilter& ifilt; // 16, 2
    int m_size; // 24, 6
    int m_index; // 28, 7
    objectReadMementoList mementoList; // 32
    const clsClassRegistrar& reg; // 64, 8

    clsIntCOW* m_CowRet; // 72, 9
    typTypeTag m_CowType; // 80, 20

private:
    // Disabled.
    idbReadListObj& operator= (const idbReadListObj&);
    idbReadListObj(const idbReadListObj&);
};

#endif