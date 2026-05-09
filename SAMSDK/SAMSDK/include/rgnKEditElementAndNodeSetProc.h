/* -*- mode: c++ -*- */
#ifndef rgnKEditElementAndNodeSetProc_h
#define rgnKEditElementAndNodeSetProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>
#include <gdyCompositeHitSet.h>

//
// Constants
//
class pslPickStep;
class rgnKPickDialogStep;
class modCErrorStep;
class modCYesNoStep;
class rgnKRegion;

//
// Class definition
//

class rgnKEditElementAndNodeSetProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor

    rgnKEditElementAndNodeSetProc();
    virtual ~rgnKEditElementAndNodeSetProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
	void StartSelectionStep();
	void CancelHook(const  modCStep&);
	void BackupHook(const  modCStep&);
	void HighlightHits(gdyCompositeHitSet hits);

private:

    // Steps
    pslPickStep* _pslPickStep; // 1928, 241
	rgnKPickDialogStep* _rgnkPickStep;
    modCErrorStep* _errorStep; // 1936, 242
    modCYesNoStep* _typeStep; // 1944, 243
	QString value;
	gdyCompositeHitSet hitset;
	gdyCompositeHitSet excludeHits;
	rgnKRegion *rgn;

};


#endif  // #ifdef rgnKEditElementAndNodeSetProc_h