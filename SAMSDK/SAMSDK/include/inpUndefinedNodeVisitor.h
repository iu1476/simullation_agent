/*   -*- mode: c++ -*-   */
#ifndef inpUndefinedNodeVisitor_h
#define inpUndefinedNodeVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpUndefinedNodeVisitor
//
// Description: Collect ids of nodes that are refereneced on data lines or 
//              given as parameters. If these nodes are not defined they
//              are placed at the origin and added to the coord map
//

// Includes

// Forward declarations
class inpModelParameters;

// Begin local includes

#include <inpCoord.h>
#include <inpSetFixupVisitor.h>

// Class definition

class inpUndefinedNodeVisitor : public inpSetFixupVisitor
{
public:

    inpUndefinedNodeVisitor(const inpCoordMap& coordMap,
        const inpMSetMap& nsets,
        const inpModelParameters& modelParams,
        bool processCoordinates = true);
    const cowListInt& ConstGetNodeIds() const { return nodeIds; }
    const cowListString& ConstGetSetsWithUndefinedNodes() const 
    {
        return setsWithUndefinedNodes;
    }
    const inpCoordMap& ConstGetCoordMap() const { return coordMap; }
    void AddUndefinedSetNodes(const inpMSetMap& sets);
    virtual ~inpUndefinedNodeVisitor();
    virtual void VisitSlideLine(inpKeyword& keyword);

protected:

    virtual void ReplaceElementOrElsetData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1);
    virtual void ReplaceElementOrElsetAllData(inpKeyword&);
    virtual void ReplaceElementOrElsetParameter(
        inpKeyword&,
        const QString& parameterName);
    virtual QString ReplaceElementOrElset(const inpKeyword&, const QString&);

    virtual QString FixupIdOrSet(const inpKeyword&,
        const QString& data,
        const inpMSetMap& nsets,
        const inpMIdMap&,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName,
        inpSetType = NONE);

    bool AddPartInstanceSetNodes(const inpMBaseSet& set, inpCoordMap&);
    bool AddAssemblySetNodes(const inpMBaseSet& set, inpCoordMap&);

    // Members

    inpCoordMap coordMap; // 368
    cowListInt nodeIds; // 560
    cowListString setsWithUndefinedNodes; // 592
    bool processCoordinates;
};

#endif /* inpUndefinedNodeVisitor_h */