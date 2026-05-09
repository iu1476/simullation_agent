/*   -*- mode: c++ -*-   */
#ifndef inpNodeVisitor_h
#define inpNodeVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpNodeVisitor
//
// Description:  Keyword visitor class used to accumulate node labels and 
//               coordinates.  May be called for any keyword in the input file.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpSetVisitor.h>
#include <inpCoord.h>
#include <inpMInstancePartNameMap.h>
#include <inpTransformationMap.h>
#include <gslMatrix.h>
#include <gslPlane.h>
#include <gslStLine.h>
#include <inpElements.h>
#include <inpElement.h>

// Define a map cow_String(element name) to corresponding inpElementInfo
COWMAP_ITER_DECL(QString, inpElementInfo, inpValidElementInfoMap);



// Class definition

class inpNodeVisitor : public inpSetVisitor
{
public:

    inpNodeVisitor(bool processCoordinates = true);
    inpNodeVisitor(const inpElementMap& elementMap,
        const inpMSetMap& elsetMap,
        bool processCoordinates = true);
    inpNodeVisitor(const inpElementMap& elementMap,
        const inpMSetMap& elsetMap,
        const inpMSetMap& inheritedNsets,
        bool processCoordinates = true);
    virtual ~inpNodeVisitor();

    virtual QString KeywordName() const;
    const inpCoordMap& ConstGetCoordMap() const { return coordMap; }
    const inpTransformationMap& ConstGetTransformationMap() const {
        return transformations;
    }
    const inpMInstancePartNameMap& InstancePartNameMap() const {
        return instancePartNames;
    }
    static gslPoint ReadPointFromKeywordData(const inpKeyword& keyword,
        int row, int startCol);
    gslPoint ReadNodeFromKeywordData(const inpKeyword& keyword,
        const QString& partName, int row, int startCol);

    void setInstancePartNames(const inpMInstancePartNameMap& names) {
        instancePartNames = names;
    }

    void setCAECompatible(bool CAECompatible) { m_CAECompatible = CAECompatible; }

protected:

    bool CircleData(const inpKeyword& keyword,
        const inpCoord& a, const inpCoord& b, const inpCoord& c,
        const inpCoord& n, double& r, double& alfa, inpCoord& y1,
        inpCoord& y2, inpCoord& y3, inpCoord& yt);

    virtual bool IsValidInstanceName(const QString& name) const;

    // Same for both assembly and part visitors
    virtual void VisitNcopy(inpKeyword&);
    virtual void VisitNfill(inpKeyword&);
    virtual void VisitNgen(inpKeyword&);
    virtual void VisitNmap(inpKeyword&);
    virtual void VisitNode(inpKeyword&);
    virtual void VisitNset(inpKeyword&);
    virtual void VisitSystem(inpKeyword&);

    // Members
    inpCoordMap            coordMap;
    gslMatrix              coordInstance;
    gslMatrix              coordSystem;
    inpTransformationMap   transformations;
    inpMInstancePartNameMap instancePartNames;

    inpValidElementInfoMap ValidElements;
    const inpElementMap    ElementMap;
    const inpMSetMap        ElsetMap;
    bool isRestartJob;
    bool processCoordinates;
    bool m_CAECompatible;


private:
    static gslVector ReflectVectorAboutLine(const gslVector&, const gslStLine&);
    static gslVector ReflectVectorAboutPlane(const gslVector&, const gslPlane&);
    static void MatrixVectorMultiply3x3(double a[3][3], double b[3], double c[3]);
    bool CheckExistenceOfOldSet(const QString& oldSet, QString& instanceContainingOldSet);
    inpCoord UndoInstanceTransform(const inpCoord&) const;
    inpCoord ApplyInstanceTransform(const inpCoord&) const;
};

#endif /* inpVisitor_h */