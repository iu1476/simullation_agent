/* -*- mode: c++ -*- */
#ifndef qryGSeqIntProxy_h
#define qryGSeqIntProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGProxy.h>


//
// Forward declarations
//


//
// Class definition
//

class qryGSeqIntProxy : public qryGProxy
{

public:

    // destructor:

    virtual ~qryGSeqIntProxy();

    // test to see if sym query returns valid sequence
    virtual bool IsValid();

    int Length();

    cow2DArrayString Summary() const { return summary; }

    virtual void QryHandler(const omuQueryPathMsg*);

protected:

    // Constructor

    qryGSeqIntProxy();

    // Utility methods to extract data from proxy's dictionary
    // will get an int, real bool, char *,omu_PrimTuple *,omu_PrimDictionary *
    void Get(int index, double& retVal);
    void Get(int index, int& retVal);
    void Get(int index, bool& retVal);
    void Get(int index, const char*& retVal);
    void Get(int index, omuPrimEnumBase& retVal);
    void Get(int index, omuPrimTuple& retVal);
    void Get(int index, omuPrimDictionary<int>& retVal);
    void Get(int index, omuPrimDictionary<QString>& retVal);
    omuPrimitive& Get(int index);

    virtual void SynchRegister();

    virtual void SynchUnRegister();

    void CheckSeq();
    omuPrimList* sequence; // 360, 45
    cow2DArrayString  summary;

    void ProcessSeq(omuPrimitive*);
    void ProcessSummaryRow(int r, cow2DArrayString& sum, omuPrimTuple row);



private:

    // Copy constructor and operators with no definitions:
    qryGSeqIntProxy(const qryGSeqIntProxy&);
    qryGSeqIntProxy& operator=(const qryGSeqIntProxy&);
    int operator==(const qryGSeqIntProxy&) const;
    int operator!=(const qryGSeqIntProxy&) const;

};


#endif  // #ifdef qryGSeqIntProxy_h