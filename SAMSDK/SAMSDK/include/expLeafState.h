/* -*- mode: c++ -*- */
#ifndef expLeafState_h
#define expLeafState_h

//
// SECTION: System includes
//

//
// Begin local includes
//

#include <expEnums.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//
class expKnot;
class gdyCompositeHitSet;

//
// SECTION: Class definition
//

class expLeafState
{
public:
    virtual ~expLeafState();

    void ProcessKnot(expKnot* knot);

    virtual void InitLeafNode(bool);
    virtual void InitLeafElement(bool);
    virtual void InitLeafSurface(bool, expActionEnm);

    virtual void InitLeafVert(bool);
    virtual void InitLeafEdge(bool);
    virtual void InitLeafFace(bool);
    virtual void InitLeafCell(bool);
    virtual void InitLeafRefPt(bool);
    virtual void InitLeafDatum(bool);
    virtual void InitLeafConstraint(bool, expLeafEnm);

    // The following are used in the expression tree to determine
    // whether nodes/element should be processed. For example,
    // if the tree contains a leaf that specifies that nodes
    // should be processed (e.g. added/removed), then the
    // "specifiedNode" flag is set and used in subsequent leaves
    // to determine whether the nodes of processed element should
    // also be processed.
    void  SetSpecifiedNode(const bool set) { specifiedNode = set; }
    void  SetSpecifiedElement(const bool set) { specifiedElement = set; }
    void  SetSpecifiedSurface(const bool set) { specifiedSurface = set; }

    bool SpecifiedNode() const { return specifiedNode; }
    bool SpecifiedElement() const { return specifiedElement; }
    bool SpecifiedSurface() const { return specifiedSurface; }

    virtual void ProcessDisplayGroupLeaf(const cowListString&) = 0;
    virtual void DetermineActiveEntities() = 0;
    virtual void PopulateHitSet(gdyCompositeHitSet&) const;

protected:
    // Constructor is protected, so that it can only be called from
    // derived classes.
    expLeafState();
    expLeafState(const expLeafState&);

    virtual void DetermineActiveNodes() = 0;

    virtual void IntegrateVertsResults(expActionEnm action);
    virtual void IntegrateEdgesResults(expActionEnm action);
    virtual void IntegrateFacesResults(expActionEnm action);
    virtual void IntegrateCellsResults(expActionEnm action);
    virtual void IntegrateRefPtsResults(expActionEnm action);
    virtual void IntegrateNodeResults(expActionEnm action);
    virtual void IntegrateElementResults(expActionEnm action);
    virtual void IntegrateSurfaceResults(expActionEnm action);
    virtual void IntegrateDatumsResults(expActionEnm action);
    virtual void IntegrateConstraintResults(expActionEnm action);
    
    virtual void ResetProcessResults() = 0;

    bool specifiedNode; // 8
    bool specifiedElement; // 9
    bool specifiedSurface; // 10

private:
};

#endif // #ifndef expLeafState_h
