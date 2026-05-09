#ifndef odbElement_h
#define odbElement_h

// Begin local includes
#include <odbTypes.h>
#include <odbEnum.h>
#include <odbSectionCategory.h>
#include <cowArrayCOW.h>

// Forward declarations
class ddbScopedNodeData;
class ddbMesh;
COWCOW_DECL(ddbMesh);
// End local includes

class odbElement
{
    friend class odbSequenceElement;
public:
    // documented and supported user interfaces
    // member access
    int label() const { return _userLabel; };
    QString type() const { return _elementType; };
    const int* connectivity(int& numNodes) const { numNodes = _numNodes; return _connectivity; };
    odbSequenceInt connectivity() const { return odbSequenceInt(_connectivity, _numNodes); };
    odbSequenceString instanceNames() const;
    const odbSectionCategory& sectionCategory() const { return _sectionCategory; };
    int numberOfIntegrationPoints() const { return _numIntegrationPointsPerElement; };
    //comparison operator
    bool operator==(const odbElement& rhs) const { return !notEqual(rhs); };
    bool operator!=(const odbElement& rhs) const { return notEqual(rhs); };

    // undocumented and unsupported

    odbElement();
    odbElement(const odbElement&); // copy constructor
    odbElement& operator=(const odbElement& that); // assignment
    ~odbElement();

    odbElement(int index,
        int userLabel,
        const int* connectivity,
        int meshIndex,
        int numNodes,
        const QString& elementType,
        const odbSectionCategory& sectionCategory,
        odbEnum::odbElementGeometryClass geometry,
        int numIntegrationPointsPerElement,
        int classIndex,
        const cowListInt& userNodeLabels,
        const ddbScopedNodeData& nodeDataScoped,
        const ddbMesh& ddbMesh);
    odbElement(int index,
        int userLabel,
        const int* connectivity,
        int meshIndex,
        int numNodes,
        const QString& elementType,
        const odbSectionCategory& sectionCategory,
        odbEnum::odbElementGeometryClass geometry,
        int numIntegrationPointsPerElement,
        int classIndex,
        const cowListInt& userNodeLabels,
        const ddbMesh& ddbMesh);

    int meshIndex() const { return _meshIndex; };
    int index() const { return _index; };

    odbEnum::odbElementGeometryClass geometry() const { return _geometry; };

private:

    int _index; // 0
    int _userLabel; // 4, 1
    int* _connectivity; // 8, 1
    odbSequenceString _instanceNames; // 16
    int _meshIndex; // 48, 12
    int _numNodes; // 52, 13
    QString _elementType; // 56
    odbSectionCategory _sectionCategory; // 72
    odbEnum::odbElementGeometryClass _geometry; // 136, 34
    int _numIntegrationPointsPerElement; // 140, 35
    int _classIndex; // 144, 36
    ddbMeshCOW _mesh; // 152
    bool notEqual(const odbElement& rhs) const;
};

#endif // odbElement_h