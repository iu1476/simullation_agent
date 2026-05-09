/*   -*- mode: c++ -*-   */
#ifndef inpFakePartSetAssignVisitor_h
#define inpFakePartSetAssignVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartSetAssignVisitor
//
// Description: Assign nsets and elsets to part or assembly sets.
//              A set is assigned to a part set if it's referenced within
//              the part. Otherwise it is an assembly set 
//

// Includes

// Forward declarations
class inpModelParameters;

// Begin local includes

#include <inpCoord.h>
#include <inpElement.h>
#include <cowBtreeStringStringUint.h>
#include <inpSetFixupVisitor.h>

// Class definition

class inpFakePartSetAssignVisitor : public inpSetFixupVisitor
{
public:
    inpFakePartSetAssignVisitor(const inpElementMap& theElementMap,
        const inpCoordMap& theCoordMap,
        const inpMIdMap& elemMap,
        const inpMIdMap& nodeMap,
        const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpModelParameters& modelParams);
    virtual ~inpFakePartSetAssignVisitor();

    const inpMSetMap& ConstGetElsetMap() const { return newElsets; }
    const inpMSetMap& ConstGetNsetMap() const { return newNsets; }
    virtual void Keywords(inpKeywordList& keywords);

protected:

    void AddNsets(const QString& partName, const QString& setName);
    void AddElsets(const QString& partName, const QString& setName);
    void AddSets(const inpSetType sType,
        const inpMSetMap& oldSets,
        inpMSetMap& newSets);
    void AddSets(const QString& partName,
        const QString& setName,
        const inpMSetMap& oldSets,
        inpMSetMap& newSets);
    void RearrangeNsetKeywords(inpKeywordList& keywords) const;
    QString PartName(const inpSetType sType,
        const QString& setName) const;
    bool IsMemberPartSet(const inpSetType sType,
        const QString& setName) const;
    QString GetInstanceName(const inpSetType sType,
        const int id) const;
    cowListString GetInstanceNames(const inpSetType sType,
        const int id) const;
    int GetKeywordPosition(const inpKeywordList& keywords,
        const inpKeywordEnm& keywordName,
        const int start = 0) const;
    int GetInsertPosition(const inpKeywordList& keywords,
        const QString& partName) const;
    cowListString PartsSpannedBySet(const  inpSetType sType,
        const QString& setName) const;
    cowListString PartsSpannedByIds(const inpSetType sType,
        const cowListInt& ids) const;
    inpKeywordList InsertPartNsets(const inpKeywordList& keywords,
        const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList InsertPartElsets(const inpKeywordList& keywords,
        const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList InsertPartSets(const inpSetType sType,
        const inpKeywordList& keywords,
        const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList InsertAssemblyNsets(
        const inpKeywordList& keywords) const;
    inpKeywordList InsertAssemblyElsets(
        const inpKeywordList& keywords) const;
    inpKeywordList InsertAssemblySets(const inpSetType sType,
        const inpKeywordList& keywords) const;
    inpKeyword CreateSetKeyword(const inpSetType sType,
        const QString& level,
        const QString& setName,
        const inpMBaseSet& set,
        bool unsortedSet = false) const;
    void GenerateUnsortedSetKeyword(inpSetType sType,
        bool isPart,
        const cowListInt& ids,
        inpKeyword& set) const;
    inpKeywordList CreatePartNsets(const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList CreatePartElsets(const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList CreatePartSets(const inpSetType sType,
        const inpMSetMap& sets,
        const QString& partName,
        const cowBtreeStringUint& psetList) const;
    inpKeywordList CreateAssemblyNsets() const;
    inpKeywordList CreateAssemblyElsets() const;
    inpKeywordList CreateAssemblySets(const inpSetType sType,
        const inpMSetMap& sets) const;
    virtual QString FixupIdOrSet(const inpKeyword&,
        const QString& data,
        const inpMSetMap&,
        const inpMIdMap&,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName,
        inpSetType = NONE);

    virtual void VisitRigidSurface(inpKeyword& keyword);
    virtual void ReplaceNodeOrNsetData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1);
    virtual void ReplaceNodeOrNsetAllData(inpKeyword&);
    virtual void ReplaceElementOrElsetData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1);
    virtual void ReplaceElementOrElsetAllData(inpKeyword&);
    virtual void ReplaceNodeOrNsetParameter(
        inpKeyword&,
        const QString& parameterName);
    virtual void ReplaceElementOrElsetParameter(
        inpKeyword&,
        const QString& parameterName);

    virtual QString ReplaceNodeOrNset(const inpKeyword&, const QString&);
    virtual QString ReplaceElementOrElset(const inpKeyword&, const QString&);

    // tolerate undefined elsets in the following section definitions
    virtual void VisitBeamGeneralSection(inpKeyword&);
    virtual void VisitBeamSection(inpKeyword&);
    virtual void VisitCohesiveSection(inpKeyword&);
    virtual void VisitConnectorSection(inpKeyword&);
    virtual void VisitEulerianSection(inpKeyword&);
    virtual void VisitFastener(inpKeyword&);
    virtual void VisitFrameSection(inpKeyword&);
    virtual void VisitGasketSection(inpKeyword&);
    virtual void VisitMembraneSection(inpKeyword&);
    virtual void VisitShellGeneralSection(inpKeyword&);
    virtual void VisitShellSection(inpKeyword&);
    virtual void VisitSolidSection(inpKeyword&);

    // Members
    inpElementMap elementMap; // 368
    inpCoordMap coordMap; // 400
    cowBtreeStringStringUint partNsetsList; // 592
    cowBtreeStringStringUint partElsetsList; //624, 78
    inpMSetMap newNsets;  // 656, 82
    inpMSetMap newElsets; // 704
    inpSetType setType;
    inpMIdMap elemMap;// 760
    inpMIdMap nodeMap;// 800
    bool insideSectionDefinitions; // 840
};

#endif /* inpFakePartSetAssignVisitor_h */