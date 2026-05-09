/* -*- mode: c++ -*- */
#ifndef bmeElementClass_h
#define bmeElementClass_h

// Begin Local includes
#include <QString>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <cow2DArrayInt.h>
#include <bmeElemCtrlParams.h>
#include <clsxpListString.h>
#include <cowListInt.h>
#include <bmeElementClassList.h>
#include <omuPrimEnum.h>
#include <omiBlkBitVect.h>
#include <utiCoordCont3D.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsxp2DArrayInt.h>

//
// SECTION: Forward Declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class bmeFEMElemList;
class shpShape;

// Indicates the frequency of the orientations
enum bmeOrientationFreqEnm 
{
    bme_NONE = 0,
    bme_CONSTANT,
    bme_CHANGING
};

typedef omuPrimEnum<bmeOrientationFreqEnm, 1> bmeOrientationFreqEnmPE;

//
// SECTION: Class definition
//

class bmeElementClass
{
public:
    // Constructor
    static bmeElementClass* ConstructObject(const int  numElements,
        const QString& elTypLabel,
        int* connectivity);

    // Constructor needed by odi_ElementClass.
    static bmeElementClass* ConstructObject(const int  numElements,
        const QString& elTypLabel,
        const int  meshIndex,
        const int  regionIndex,
        const int  classIndex,
        const QString& catLabel,
        const int  numLocation,
        const bmeOrientationFreqEnm  orientFreq);

    // Copy constructor
    static bmeElementClass* ConstructObject(const bmeElementClass& elemClassObj);

    virtual bmeElementClass* Copy() const;
    // Default constructor needed for object materialization
    bmeElementClass();

    // Destructor
    virtual ~bmeElementClass();


    // Manipulation methods and queries
    void Split(const cowListInt&,
        bmeElementClassList&,
        bmeElementClassList&,
        bmeElementClassList&);
    bmeElementClass* Separate(const cowListInt&);

    // Access methods
    uint  NumElements() const { return  numElements; }
    uint  FirstElementIndex() const { return  firstElementIndex; }
    int  RegionIndex() const { return  regionIndex; }
    uint  ClassIndex() const { return  classIndex; }
    uint  MeshIndex() const { return meshIndex; }

    // Needed to zero out internal surface element classes
    void SetFirstElementIndex(uint fei) { firstElementIndex = fei; }

    void SetLocationLabels(const cowListString& lLabels) { locationLabel = lLabels; }

    int NumNodesPerElem() const;

    // This is the index in the list of all classes in a region.
    uint RegionClassIndex() const { return  regionClassIndex; }
    void SetRegionClassIndex(const uint  index) { regionClassIndex = index; }

    void SetClassIndex(const uint index) { classIndex = index; }
    void SetRegionIndex(int index) { regionIndex = index; }

    // Shape Information
    const shpShape* Shape() const { return shape; }
    const QString& ElemTypeLabel() const { return elemTypeLabel; }

    const bmeElemCtrlParams& GetElemControlParams() const;
    bmeElemCtrlParams& ElemControlParams();

    // Set element type
    void SetElemType(const QString& newType);

    void SetElemControlParams(const bmeElemCtrlParams&);

    // This is true if the element type is unsupported.
    bool  UnsupportedShape() const { return  unsupportedShape; }
    void SetUnsupportedShape(bool unsupported) { unsupportedShape = unsupported; }

    // Orientation frequency
    bmeOrientationFreqEnm  OrientationFreq() const { return  orientationFreq; }
    void SetOrientationFreq(bmeOrientationFreqEnm freq) { orientationFreq = freq; }

    // Get the entire connectivity array
    const int* const Connectivity() const { return connectivity; }

    int GetStackDirection(int elemId) const { return stackDirection ? stackDirection[elemId] : 3; }
    void SetStackDirection(int elemId, int stack_dir)
    {
        if (stackDirection)
            stackDirection[elemId] = stack_dir;
    }
    void CopyStackDirection(int*& stackDir) const;

    // Get connectivity for individual element
    const int* Connectivity(int elemIndex) const { return connectivity + elemIndex * nodesPerElem; }

    void SetNodeInConnectivity(int elemIndex, int connect_index, int new_node_id)
    {
        *(connectivity + elemIndex * nodesPerElem + connect_index) = new_node_id;
    }

    // Grow or truncate the array size. You need to be careful
    // if you are truncating!
    void ResetConnectArraySz(int new_num_nodes_per_elem);

    // Add Labels
    void SetUserElementLabel(int* l) { userElementLabel = l; }

    void SetMeshIndex(const int index)
    {
        meshIndex = index;
    }

    // Return labels
    const int* UserElementLabel() const { return  userElementLabel; }
    int         UserElementLabel(const int  index) const { return  userElementLabel[index]; }

    const QString& CategoryLabel() const { return  categoryLabel; }
    void SetCategoryLabel(const QString& label) { categoryLabel = label; }

    const QString& SectionPointLabel(const int  locationIndex) const;
    const cowListString& SectionPointLabels() const { return locationLabel; }
    uint  NumLocation() const { return  locationLabel.Length(); }

    // Invert the connectivities of the elements. Make the last node
    // first and the first last
    void InvertElementsConnectivities();

    // Invert connectivity for a single element
    void InvertElementConnectivity(int elemIndex);

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();



    bmeElementClass* DeepCopy() const {
        return (bmeElementClass*)DDBDeepCopyPtr(this, DynTypeId());
    }

    void RemoveElement(const int class_elem_number);
    void RemoveElements(int nelem_to_remove, int* class_elem_numbers_to_remove);

    void Volume(const utiCoordCont3D& coords,
        double& volume,
        double& volumeTimesX,
        double& volumeTimesY,
        double& volumeTimesZ,
        bool calculateInertiaAlso,
        double& Ixx, double& Iyy, double& Izz,
        double& Ixy, double& Iyz, double& Izx,
        const bmeFEMElemList* meshElemIds) const;
    void Area(const utiCoordCont3D& coords,
        uint ecidx,
        uint elemFace,
        double& area,
        double& areaTimesX,
        double& areaTimesY,
        double& areaTimesZ,
        double& Ixx, double& Iyy, double& Izz,
        double& Ixy, double& Iyz, double& Izx) const;
    void Length(const utiCoordCont3D& coords,
        uint ecidx,
        uint elemFace,
        uint faceEdge,
        double& length,
        double& lengthTimesX,
        double& lengthTimesY,
        double& lengthTimesZ,
        double& Ixx, double& Iyy, double& Izz,
        double& Ixy, double& Iyz, double& Izx,
        double offsetX = 0.0, double offsetY = 0.0,
        double offsetZ = 0.0) const;

public: // Database interface
    bmeElementClass(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    friend class bmeElementData;

    // Constructor
    bmeElementClass(const int numElements,
        const QString& elTypLabel,
        int* connectivity);
    bmeElementClass(const int  numElements,
        const QString& elTypLabel,
        const cow2DArrayInt connectivity,
        int meshIndex,
        int regionIndex,
        int classIndex,
        const QString& catLabel,
        const bmeOrientationFreqEnm orientFreq);
    bmeElementClass(const int  numElements,
        const QString& elTypLabel,
        const int  meshIndex,
        const int  regionIndex,
        const int  classIndex,
        const QString& catLabel,
        const int numPostion,
        const bmeOrientationFreqEnm  orientFreq);

protected:

    // Copy constructor
    bmeElementClass(const bmeElementClass& elemClassObj);

    // Add Elements
    void  AddElements(const cowListInt& connect,
        const cowListInt& userLabels);

    // Get minimal user label
    int GetMinimalUserLabel() const;
    // Get maximal user label
    int GetMaximalUserLabel() const;


    //
    // Data members.
    //
    const shpShape* shape; // 8, 1

    int numElements; // 16, 4
    int nodesPerElem; // 20, 5

    int* connectivity; // 24, 3
    int* stackDirection; // 32, 4

    // Set by bme_Mesh.
    int  firstElementIndex; // 40, 10

    // This is the Analysis element type
    QString  elemTypeLabel; // 48, 6; 56, 7

    // The Element Control Parameters for the Element.
    bmeElemCtrlParams elemCtrlParams; // 64


    // Must be signed int, as Analysis may give internal numbers as negative.
    int* userElementLabel; // 232, 29

    // These items are used in the odi_ElementClass and are here
    // only to clean up the interface.
    uint meshIndex; // 240, 60

    uint classIndex; // 244, 61
    uint regionClassIndex; // 248, 62
    int regionIndex; // 252, 63

    QString categoryLabel; // 256, 32; 264, 33

    bmeOrientationFreqEnm  orientationFreq; // 272, 68

    clsxpListString locationLabel; // 280

    // This indicates if the element type is unsupported.
    // It will be true if the type is unsupported.
    bool unsupportedShape; // 320

    // Lookup the shape object using the element type label
    static void FindShape(bmeElementClass* ptr);
private:
    clsUid m_ClsUid;
    clsUid m_LabelClsUid;
    clsUid m_ConnectivityClsUid;

private:
    //////////////////
    // Hidden
    bmeElementClass& operator=(const bmeElementClass&);
    int operator==(const bmeElementClass&) const;
    int operator!=(const bmeElementClass&) const;

    //
    void Cleanup();
};

//
// SECTION: Instantiators for class bmeElementClass
//

#endif
