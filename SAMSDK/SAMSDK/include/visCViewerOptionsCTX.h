#ifndef visCViewerOptionsCTX_h
#define visCViewerOptionsCTX_h

//
// Begin local includes
//
#include <QString>

class visCViewerOptionsCTX
{
public:
    // Constructors/destructor
    visCViewerOptionsCTX();
    visCViewerOptionsCTX(bool defVar, bool primVar, bool cutVar,
        bool statChk, int statChkInt);
    visCViewerOptionsCTX(const visCViewerOptionsCTX&);
    ~visCViewerOptionsCTX();

    // Operators
    bool operator==(const visCViewerOptionsCTX&) const;
    bool operator!=(const visCViewerOptionsCTX&) const;
    const visCViewerOptionsCTX& operator=(const visCViewerOptionsCTX&);

    QString BuildCmd(const visCViewerOptionsCTX& newCTX) const;

    bool GetDeformedVarCachingUse() const { return cacheDeformedVar; }
    bool GetPrimaryVarCachingUse() const { return cachePrimaryVar; }
    bool GetCutVarCachingUse() const { return cacheCutVar; }
    bool GetOdbUpdateCheckFlag() const { return odbUpdateCheckFlag; }
    int  GetOdbUpdateCheckInterval() const { return odbUpdateCheckInterval; }

    void SetDeformedVarCachingUse(bool b) { cacheDeformedVar = b; }
    void SetPrimaryVarCachingUse(bool b) { cachePrimaryVar = b; }
    void SetCutVarCachingUse(bool b) { cacheCutVar = b; }
    void SetOdbUpdateCheckFlag(bool b) { odbUpdateCheckFlag = b; }
    void SetOdbUpdateCheckInterval(int i) { odbUpdateCheckInterval = i; }

private:
    bool cacheDeformedVar; // 0
    bool cachePrimaryVar; // 1
    bool cacheCutVar; // 2 
    bool odbUpdateCheckFlag; // 3
    int  odbUpdateCheckInterval; // 4, 1
};

#endif