/*   -*- mode: c++ -*-   */
#ifndef inpElementVisitor_h
#define inpElementVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpElementVisitor.h
//
// Description:  Accumulate element labels and connectivity.
//

// Includes

// Forward declarations

// Begin local includes
#include <cowMap.h>
#include <QString>

#include <inpSetVisitor.h>

#include <inpElements.h>
#include <inpElement.h>
#include <inpMInstancePartNameMap.h>
#include <cowListInt.h>
#include <cowMapString2Int.h>
#include <cowMapString2ListInt.h>


// Class definition

// Define a map QString(element name) to corresponding inpElementInfo
COWMAP_ITER_DECL(QString, inpElementInfo, inpValidElementInfoMap);


class inpElementVisitor : public inpSetVisitor
{
public:

    inpElementVisitor(bool processConnectivities = true);
    inpElementVisitor(const inpMSetMap& inheritedElsets, bool processConnectivities = true);
    virtual ~inpElementVisitor();
    virtual QString KeywordName() const;

    const inpElementMap& ConstGetElementMap() const { return elementMap; }
    inpKeywordList unresolvedElsetKeywords;

    void setInstancePartNames(const inpMInstancePartNameMap& names) { instancePartNames = names; }
    void setCAECompatible(bool CAECompatible) { m_CAECompatible = CAECompatible; }

protected:

    void VisitElcopy(inpKeyword&);
    void VisitElgen(inpKeyword&);
    void VisitElement(inpKeyword&);
    void VisitElset(inpKeyword&);
    void VisitUserElement(inpKeyword&);
    void VisitFastener(inpKeyword&);
    inpMBaseSetCOW ReadAssyElsetIdsAndSetNames(
        const inpMSetMap&,
        const inpKeyword&,
        bool pickedSet = false,
        bool unsortedSet = false);
    virtual bool IsValidInstanceName(const QString& name) const;

    // Members

    inpElementMap          elementMap; // 368
    inpMInstancePartNameMap instancePartNames; // 400

    inpValidElementInfoMap validElements, obsoleteElements;
    // cowMapString2Int validElements; // TEMPORARY - Use eqc when available
    cowMapString2ListInt elcopyInfo;  // for *ELCOPY, REFLECT
    bool isRestartJob;
    bool processConnectivities;
    cowMapString2Int userElemTypeNodeMap;
    bool m_CAECompatible;

private:

    void RenumberTopologyDueToReflection(const QString& elemType,
        cowListInt& topology);
    bool CheckExistenceOfOldSet(const QString& oldSet,
        QString& instanceContainingOldSet);
};

#endif /* inpVisitor_h */
