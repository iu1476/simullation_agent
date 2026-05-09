#ifndef bmeElementData_h
#define bmeElementData_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <BasicConstants.h>

#include <QString>
#include <cowIntTableInt.h>
#include <cowListInt.h>
#include <omuVarrayPtr.h>
#include <bmeTypes.h>

#include <bmeElementClassList.h>

#include <clsIntCOW.h>

#include <idbUtils.h>
#include <clsUid.h>
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class bmeFEMElemList;
class bmeElementClass;
//
// Class definition
//

class bmeElementData
{
public:
    bmeElementData(bmeElementClass** c, uint numClasses);
    bmeElementData(const bmeElementData&);

    bmeElementData();

    virtual ~bmeElementData();

    // Number of Elements/classes
    uint NumElements() const { return numElem; }
    uint NumClasses() const { return classes.Size(); }

    // Append class
    void AppendClass(bmeElementClass*); // Client should set FirstElemNum()
    void AppendClasses(const bmeElementData& narr);

    // Needed for shortcuts
    bmeElementClassList& GetClassList() { return classes; }
    const bmeElementClassList& ConstGetClassList() const { return classes; }
    // HACK: Take out varray
    bmeElementClassList& GetClasses() { return classes; }
    const bmeElementClassList& ConstGetClasses() const { return classes; }



    // called by constructor and ReadData
    void Init();

    virtual bmeElementData* Copy() const;

    /////////////////////////////////////////////////////////////////////
    // Query functions 
    //

    // Get Class
    const bmeElementClass& GetClass(uint classIndex) const;
    const bmeElementClass& GetElemClass(uint meshElemIndex) const;
    const bmeElementClass& GetFaceClass(const bmeFace&) const;
    const bmeElementClass& GetEdgeClass(const bmeEdge&) const;
    bmeElementClass& GetClassToModify(uint classIndex);

    // Get Mesh element indices
    int GetMeshElemIndexFromLabel(uint userElemLabel) const;
    int GetMeshElemIndexFromClass(uint classElemIndex,
        uint classIndex) const;

    // Reverse lookup. Given global element index get the class index and
    // element index within the class
    void GetClassAndElemIndex(uint  meshElemIndex,
        uint& classIndex,
        uint& classElemIndex) const;

    // Get element class index.
    uint GetClassIndex(uint meshElemIndex) const;

    // Get element index within the class
    uint GetClassElemIndex(uint meshElemIndex) const;

    // invert the connectivities of the elements. Make the last node
    // first and the first last
    void InvertElementsConnectivities();

    // Class Manipulation
    bool SetElementType(uint elemClassIndex, const QString& newType);

    bool AddElements(uint elemClassIndex, const cowListInt& conn);
    bool AddElements(uint elemClassIndex, const cowListInt& conn,
        const cowListInt& elemLabels);

    bool AddElementClass(bmeElementClass* cl);

    bool RemoveElements(const bmeFEMElemList& elemList);

    void ReplaceElemClasses(const bmeElementClassList&);
    bool RemoveElementClass(uint elemClassIndex);

    // Postpone initialization
    bool RemoveElementClassNoInit(uint elemClassIndex);

    void UpdateConnectivity(const int* node_map);

    int GetUserElementLabel(uint meshElemIndex) const;
    bool SetUserElementLabel(uint meshElemIndex, int label);
    bool SetUserElementLabels(const cowListInt& newLabels);

    // Get min and max user element label 
    int GetMinUserElementLabel() const;
    int GetMaxUserElementLabel() const;
    int CheckUserElementLabels(const cowListInt& labels) const;

    // The next available label is a highwater mark used so new elements are
    // assigned IDs distinct from any previously used IDs.  Only modify
    // if you have a good reason to do so.
    int GetNextAvailableLabel() const;
    void ResetNextLabel(int next = 0);   // Zero == current max label + 1

    // Get next available negative element label(for internal elements..ARS*,..)
    int GetNextAvailableInternalLabel() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();



    bmeElementData* DeepCopy() const {
        return (bmeElementData*)DDBDeepCopyPtr(this, DynTypeId());
    }


public: // Database interface
    bmeElementData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    void  GenerateLabel2IdMap();
    void  GenerateMeshElemIndexToClassIndexMap();

protected:

    bmeElementClassList classes; // 8, 1

    // Inverse mapping for elem-labels.
    bool mapUpdated; // 64 is map up-to-date?
    cowIntTableInt label2IdMap; // 72
    void UpdateMap() const;

    // Map from mesh element index to class index
    uint* meshElemIndexToClassIndexMap; // 88, 11

    uint numElem; // 96, 24
    int _nextAvailableLabel; // 100, 25

private:
    clsUid m_ClsUid;

private:
    // Operators -- hidden
    bmeElementData& operator=(const bmeElementData&);
    bool operator==(const bmeElementData&) const;
    bool operator!=(const bmeElementData&) const;
};

COWCOW2_DECL(bmeElementData, cowVirtual);

#endif  // #ifdef bme_ElementData_h
