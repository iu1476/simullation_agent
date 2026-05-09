/* -*- mode: c++ -*- */
#ifndef dgtGHighlightMode_h
#define dgtGHighlightMode_h

// Begin local includes
#include <omuPrimTuple.h>
#include <omuPrimType.h>

// Forward Declarations

class mmgGRemoteModeInstaller;

class dgtGHighlightMode
{
public:
    /// Constructor.
    dgtGHighlightMode();

    /// Destructor.
    ~dgtGHighlightMode();

    omuPrimTuple& GetHighlightTuple() { return highlightItems; }
    void DrawHighlights();
    void ClearHighlights();

    void endHighlight();

protected:
    virtual void endProcCall();

private:
    omuPrimTuple highlightItems;
    static void HighlightCB(void* clientData, void*, omuPrimitive*& value);
    static void HighlightEndCB(void*, void*);
    mmgGRemoteModeInstaller* odbHLInstaller;
    mmgGRemoteModeInstaller* prtHLInstaller;
};

#endif  // #ifdef dgtGHighlightMode_h