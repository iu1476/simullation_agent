/*   -*- mode: c++ -*-   */
#ifndef inpNodeGenerationVisitor_h
#define inpNodeGenerationVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpNodeGenerationVisitor
//
// Description:  visitor class used to generate nodes that do not appear
//               in the topology (SAXA and CAXA elements)
//

// Includes

// Forward declarations

// Begin local includes

#include <inpVisitor.h>
#include <inpCoord.h>
#include <inpElements.h>
#include <inpElement.h>
#include <inpMSetMap.h>


// Define a map cow_String(element name) to corresponding inpElementInfo
COWMAP_ITER_DECL(QString, inpElementInfo, inpValidElementInfoMap);



// Class definition

class inpNodeGenerationVisitor : public inpVisitor
{
public:

    inpNodeGenerationVisitor(const inpCoordMap& coordMap,
        const inpElementMap& elementMap,
        const inpMSetMap& elsetMap,
        bool processCoordinates = true,
        bool isRestartJob = false,
        bool partVisitor = true,
        QString fakePartName = "");

    virtual ~inpNodeGenerationVisitor();

    virtual void DefaultAction(inpKeyword&);
    virtual void Visit(inpKeyword&);
    const inpCoordMap& ConstGetCoordMap() const { return coordMap; }
    void setCAECompatible(bool CAECompatible) { m_CAECompatible = CAECompatible; }

protected:

    virtual bool IsValidInstanceName(const QString& name) const;

    // Same for both assembly and part visitors
    virtual void VisitElcopy(inpKeyword&);
    virtual void VisitElement(inpKeyword&);
    virtual void VisitElgen(inpKeyword&);

    bool CheckExistenceOfSet(const QString& oldSet,
        QString& instanceContainingOldSet,
        const inpMSetMap& setMap);
    // Members
    inpCoordMap            coordMap;
    inpValidElementInfoMap ValidElements;
    const inpElementMap    ElementMap;
    const inpMSetMap        ElsetMap;

    bool isRestartJob;
    bool processCoordinates;
    bool partVisitor;
    bool m_CAECompatible;

    QString fakePartName; // 480
};

#endif /* inpVisitor_h */