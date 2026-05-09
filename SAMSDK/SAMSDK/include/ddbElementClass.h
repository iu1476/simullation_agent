#ifndef ddbElementClass_h
#define ddbElementClass_h

// Begin local includes
#include <odiKElementClassShortcut.h>
#include <cowCOW.h>
#include <cow2DArrayInt.h>
#include <cowListInt.h>
#include <cowListString.h>

// Forward declarations
class shpShape;
class ddbElemCtrlParams;

class ddbElementClass
{
public:
    ddbElementClass(const odiKElementClassShortcut& shortcut);
    ddbElementClass();

    int numElements() const;

    int numNodesPerElement() const;
    QString elementTypeLabel() const;
    QString caeElementTypeLabel() const;
    bool unsupportedShape() const;
    int regionIndex() const;
    int meshIndex() const;
    void SetRegionIndex(int index);

    ddbElemCtrlParams elementControlParams() const;

    int numIntegrationPointsPerElement() const;
    int numFacesPerElement() const;
    int maxIntegrationPointsPerFace() const;
    int numIntegrationPointsPerFace(int face) const;

    const int* const elementConnectivity() const;

    int numLocation() const;
    QString sectionPointLabel(int locationIndex) const;
    void SetLocationLabels(const cowListString& labels);

    QString categoryLabel() const;
    void SetCategoryLabel(const QString& label);

    int GetElementIndexFromLabel(uint userElemLabel, int startIndex = 0) const;

    //SLOW:
    cowListInt userElementLabels() const;
    //FAST:
    const int* userElementLabelsAsFlatArray() const;

    int classIndex() const;

    const shpShape* shape() const;

    odiKElementClassShortcut Shortcut() const { return shortcut; }
    // HACK: Test speedup for safe
    const int* getSingleElementConnectivity(int index) const;

    void RemoveElement(unsigned int elementIndexInElementClass);
    int FirstElementIndex() const;

private:
    odiKElementClassShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbElementClass);

#endif