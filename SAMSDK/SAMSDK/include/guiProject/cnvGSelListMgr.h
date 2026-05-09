/* -*- mode: c++ -*- */
#ifndef cnvGSelListMgr_h
#define cnvGSelListMgr_h

//
// Forward Declarations
//

class cnvGSelListMgr;
class cnvGCanvasRole;
class cmdGCommandDoneCB;
class cnvGMoList;
class cnvGViewport;

//
// Includes
//

// Begin local includes 
#include <cowListString.h>


class cnvGSelListMgr
{

public:
    //  constructor/destructor
    cnvGSelListMgr(cnvGCanvasRole*);
    ~cnvGSelListMgr();

    // methods applied to all mos in list.  This is called by the canvas
    // role when the corresponding button is activated in toolbox.
    void RaiseMOs(cmdGCommandDoneCB*);
    void LowerMOs(cmdGCommandDoneCB*);
    bool DeleteMOs(cmdGCommandDoneCB*);

    //  modify contents of selected mo list
    void InsertMO(cnvGViewport& mo);
    void ReplaceMO(cnvGViewport& mo);
    void RemoveMO(cnvGViewport& mo, int deselect = 1);
    void RemoveMOs();

    // methods that retrieves state information about list

    // checks to see if given mo is in list
    bool IsSelected(const cnvGViewport& mo)const;

    //checks if mo with given id is in list
    bool IsSelected(int)const;

    // Loads array with ids of selected vps.
    void GetSelectedViewports(int*&) const;
    // DNOTE: Caller owns the memory.

    //returns number of mo's in list
    int Depth()const;

    // checks to see if list is empty
    bool IsEmpty()const;

    //returns number of viewport mo's in list
    int NumVp()const;

    const cnvGMoList* MoList() const { return moList; }

private:

    // explicitly not provided
    cnvGSelListMgr(const cnvGSelListMgr&);

    // explicitly not provided
    cnvGSelListMgr& operator=(const cnvGSelListMgr&);

    cnvGMoList* moList; // 0
    cnvGCanvasRole* cnvRole; // 8, 1

};

#endif /*cnvGSelListMgr_h*/