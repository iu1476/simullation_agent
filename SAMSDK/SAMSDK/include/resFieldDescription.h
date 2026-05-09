#ifndef resFieldDescription_h
#define resFieldDescription_h

//
// Begin local includes
#include <clsIntCOW.h>
//
#include <cowListString.h>
#include <resInvariant.h>
#include <utfResEnum.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKElementClassShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <cowArrayCOW.h>
#include <resTypes.h>
#include <resComponentMap.h>

#include <typTypeTag.h>
#include <resFieldDescriptionShortcut.h>

#include <clsUid.h>
#include <clsxp1DArrayListString.h>

//
// Forward declarations
//
class resFieldDescription;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

COWARRAYCOW2_DECL(resFieldDescription, cowVirtual);

//
//
//

class resFieldDescription
{
public:
    resFieldDescription(
        int key,
        resDataTypeEnm type,
        resOutputPositionEnm position,
        int locationIndex,
        const odiKBaseInstanceShortcut partInstance,
        const odiKElementClassShortcut elemClass,
        const rgnCSetDataShortcut set,
        const QString& varLabel,
        const QString& varDescription,
        const cowListString& compLabels,
        const resComponentMap& compMap,
        const resFieldDescriptionShortcut orient,
        int numInvariants,
        resInvariant invariant,
        int partDim,
        int length = -1
    );

    resFieldDescription(
        int key,
        resDataTypeEnm type,
        resOutputPositionEnm position,
        int locationIndex,
        const odiKAssemblyShortcut assembly,
        const odiKElementClassShortcut elemClass,
        const rgnCSetDataShortcut set,
        const QString& varLabel,
        const QString& varDescription,
        const cowListString& compLabels,
        const resComponentMap& compMap,
        const resFieldDescriptionShortcut orient,
        int numInvariants,
        resInvariant invariant,
        int partDim,
        int length = -1
    );

    resFieldDescription(const resFieldDescription& rhs, const resFieldDescription& lhs);

    resFieldDescription();

    ~resFieldDescription();

    // These will call the ComputeLengthAndWidth method.
    void SetType(resDataTypeEnm dataType);
    void SetPosition(resOutputPositionEnm outputPosition);

    void SetLocationIndex(int lIndex) { locationIndex = lIndex; }

    void SetVariableLabel(const QString& label) { varLabel = label; }
    void SetVariableDescription(const QString& description) { varDescription = description; }
    void SetComponentLabels(const cowListString& clabels) { compLabels = clabels; }

    // Component access
    void MapComponent(const QString& compLabel, resComponentEnm comp);
    void SetVariableMap(const resComponentMap& map) { compMap = map; }
    void SetDefaultComponentMap();

    resComponentEnm GetComponent(const QString& compLabel) const { return compMap.ConstGet(compLabel); }
    const QString& GetComponent(resComponentEnm comp) const;

    bool IsCompValid(const QString& compLabel) const { return compMap.IsMember(compLabel); }

    inline const resComponentMap& VariableMap() const { return  compMap; }
    inline const cowListString& ComponentLabels() const { return compLabels; };

    // Invariant access
    void SetInvariants(resInvariant invt) { invariant = invt; }

    void SetNumInvariants(int numInv) { numInvariants = numInv; }

    inline int NumInvariants() const { return numInvariants; }
    inline const resInvariant& Invariant() const { return invariant; }

    // Misc.
    void SetPair(resPairEnm p) { isPair = p; }

    inline int Key() const { return key; }
    inline const QString& Variable() const { return varLabel; }
    inline int LocationIndex() const { return locationIndex; }
    inline const QString& Description() const { return varDescription; }
    inline const resFieldDescriptionShortcut& Orientation() const { return orientation; }
    inline const resFieldDescriptionCOW& OrientationObject() const { return orientationCOW; }
    // above only for orphaned orientations (tranformations of fields)
    inline const resFieldDescriptionShortcut& Association() const { return association; }
    void SetOrientation(const resFieldDescriptionShortcut orient);
    void SetOrientation(resFieldDescription* orient);
    void SetAssociation(const resFieldDescriptionShortcut assoc);
    inline resDataTypeEnm DataType() const { return type; }

    inline resOutputPositionEnm Position() const { return position; }

    inline const odiKBaseInstanceShortcut& PartInstance() const { return partInstance; }
    inline const rgnCSetDataShortcut& Set() const { return set; }
    const rgnCSetData& setObject() const;
    inline const odiKAssemblyShortcut& Assembly() const { return assembly; }

    inline const odiKElementClassShortcut& ElementClass() const { return elemClass; };
    const odiKElementClass& elementClass() const;

    void SetMaxClamp(float maxClampValue);
    void SetMinClamp(float minClampValue);
    void UnsetClamps();

    inline resClampTypeEnm ClampType() const { return clampType; }

    int NumClamps() const { return numClamps; }

    float MaxClampValue() const { return maxClamp; }
    float MinClampValue() const { return minClamp; }

    bool  ExpandSet() const { return  expandSet; }

    resCoordSystemEnm LoadCoordSystem() const { return loadCoordSystem; }

    void SetLoadCoordSystem(resCoordSystemEnm loadCoord);

    void Allocate(resFieldDataFloat& fieldData) const;
    void Allocate(resFieldDataFloat& fieldData, resFieldDataFloat& quatData) const;
    void Allocate(resFieldDataDouble& fieldData) const;
    void Allocate(resFieldDataDouble& fieldData, resFieldDataDouble& quatData) const;
    void Allocate(resFieldDataInt& fieldData) const;
    void Allocate(resFieldDataBool& fieldData) const;
    void Allocate(resFieldDataEnm& fieldData) const;
    // "internal" - allocate only principal values, ignore quartenions if any
    void AllocatePrin(resFieldDataFloat& fieldData) const;
    void AllocatePrin(resFieldDataDouble& fieldData) const;
    void AllocatePrin(resFieldDataInt& fieldData) const;

    resFieldCompletenessEnm FieldCompleteness() const { return fieldCompleteness; }

    void SetFieldCompleteness(resFieldCompletenessEnm fieldComplete) { fieldCompleteness = fieldComplete; }

    void SetExpandSet() { expandSet = true; }

    void SetHasOrientation() { hasOrientation = true; }
    void SetHasOrientation(bool orient) { hasOrientation = orient; }

    void SetEngineeringTensor() { engineeringTensor = true; }
    void SetEngineeringTensor(bool et) { engineeringTensor = et; }
    void SetAsComponents();
    void SetAsPrincipalValues();
    inline bool IsEngineeringTensor() const { return engineeringTensor; }

    inline bool HasOrientation() const { return hasOrientation; }

    inline bool HasAssociation() const { return hasAssociation; }

    inline resPairEnm IsPair() const { return isPair; }

    inline bool  IsInternal() const { return  isInternal; }
    void  SetInternal() { isInternal = true; }

    const rgnCSetDataShortcut Surface() const { return surface; }
    void SetSurface(const rgnCSetDataShortcut& surf) { surface = surf; }

    int Size() const;

    int QuaternionSize() const;

    virtual resFieldDescription* Copy() const;
    void SetWidth(int w) { width = w; }
    inline int Width() const { return width; }
    inline int QuatWidth() const { return quatwidth; }
    inline int Length() const { return length; }
    inline int DataLength() const { return isPair ? 2 * length : length; }
    inline bool AsPrincipal() const { return asPrincipal; }
    inline int PartDim() const { return partDim; }


    // Note: Now only COPEN can be partial variable. Consult with Downs or Woods on this
    bool CanBePartialVariable() const { return varLabel.contains("COPEN"); }

    static bool VerifyOperands(const resFieldDescription& lhs,
        const resFieldDescription& rhs);

    static resOutputPositionEnm ChoosePosition(const resFieldDescription& lhs,
        const resFieldDescription& rhs);

    // for dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    bool operator==(const resFieldDescription& rhs) const;

    resFieldDescription& operator=(const resFieldDescription& rhs);
    resFieldDescription(const resFieldDescription& copy);

public: // Database interface
    resFieldDescription(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
    int key; // 8, 2
    resDataTypeEnm type; // 12, 3
    resOutputPositionEnm position; // 16, 4
    QString varLabel; // 24, 3; 32, 4
    QString varDescription; // 40, 5; 48, 6
    int locationIndex; // 56, 14 

    resCoordSystemEnm loadCoordSystem; // 60, 15

    odiKBaseInstanceShortcut partInstance; // 64
    rgnCSetDataShortcut set; // 96
    odiKElementClassShortcut elemClass; // 128, 16
    odiKAssemblyShortcut assembly; // 160 Used for root assembly level elements and nodes (root assembly not instanced)

    resFieldDescriptionShortcut orientation; // 192
    resFieldDescriptionCOW orientationCOW; // 224
    resFieldDescriptionShortcut association; // 240
    resInvariant invariant; // 272
    int numInvariants; // 328, 82

    clsxp1DArrayListString compLabels; // 336, 84

    int numClamps; // 384, 96
    float maxClamp; // 388, 97
    float minClamp; // 392, 98
    resClampTypeEnm clampType; // 396, 99
    int length; // 400, 100
    int width; // 404, 101
    int quatwidth; // 408, 102
    bool asPrincipal; // 412

    bool expandSet; // 413
    int partDim; // 416, 104

    resFieldCompletenessEnm fieldCompleteness; // 420, 105

    bool hasOrientation; // 424
    bool engineeringTensor; // 425
    bool hasAssociation; // 426
    bool isInternal; //  427
    rgnCSetDataShortcut surface; // 432

    resComponentMap compMap; // 464

    void ComputeLengthAndWidth();

    resPairEnm isPair; // 512, 128
    clsUid m_ClsUid; // 520
};

#endif // #ifndef resFieldDescription_h