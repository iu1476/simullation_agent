#ifndef odbFieldOutput_h
#define odbFieldOutput_h

// Begin local includes
#include <odbEnum.h>
#include <odbSequenceFieldValue.h>
#include <odbSequenceFieldBulkData.h>
#include <odbSequenceFieldLocation.h>
#include <utfResEnum.h>
// End local includes

// Forward declarations
template < class A, class B>
class cowMap;
typedef cowMap<int, int> cowMapInt2Int;
class odiKBaseInstance;
template <class T>
class ddrShortcut;
typedef ddrShortcut<odiKBaseInstance> odiKBaseInstanceShortcut;

class odbSectionPoint;
class ddbField;
class ddbSubset;
class ddbFieldStep;
class ddbFieldContainer;
class ddbAssembly;
COWARRAYCOW_DECL(ddbAssembly);
class odbDatumCsys;
COWCOW_DECL(ddbFieldStep);
class ddbFieldFrame;
COWCOW_DECL(ddbFieldFrame);
class ddbFieldDescription;
class resFieldDescription;
class ddbModel;

class odbFrame;
COWARRAYCOW_DECL(odbFrame);

template <class Type> class resHolder;
typedef resHolder<float> resFieldDataFloat;

class QElapsedTimer;

class odbFieldOutput
{
    friend class odbFrame;
    friend class odbMathUtil;

public:   // documented and supported
    // member access
    QString name() const { return m_name; }
    QString description() const { return m_description; }
    odbEnum::odbDataTypeEnum type() const { return m_dataType; }
    odbEnum::odbDataSubtypeEnum subtype() const { return m_dataSubtype; }
    bool isComplex() const { return m_isComplex; }
    odbEnum::odbResultPositionEnum position() const { return m_position; }
    odbSequenceInvariant validInvariants() const { return m_validInvar; }
    odbSequenceString componentLabels() const { return m_componentLabels; }
    odbSequenceString baseElementTypes() const;

    // 
    odbFieldOutput getSubset(const odbEnum::odbResultPositionEnum p,
        bool odbReadOnly = false,
        bool extrapOrientation = true) const;
    odbFieldOutput getSubset(const odbSet& region) const;
    odbFieldOutput getSubset(const odbSequenceSequenceFloat& locCoord) const;
    odbFieldOutput getSubset(const odbSectionPoint&) const;
    odbFieldOutput getSubset(const odbFieldLocation&) const;
    odbFieldOutput getSubset(const odbElement&) const;
    odbFieldOutput getSubset(const odbNode&) const;
    odbFieldOutput getSubset(const odbInstance&) const;
    odbFieldOutput getSubset(const QString&) const;
    odbFieldOutput getScalarField(odbEnum::odbInvariantEnum i) const;
    odbFieldOutput getScalarField(const QString& componentLabel) const;


    void addData(odbEnum::odbResultPositionEnum position,
        const odbInstance& instance,
        const odbSequenceInt& labels,
        const odbSequenceSequenceFloat& data,
        const odbSectionPoint& sectionPoint
        = odbSectionPoint(),
        const odbSequenceSequenceFloat& coordinateSystem
        = odbSequenceSequenceFloat(),
        const odbSequenceSequenceFloat& conjugateData
        = odbSequenceSequenceFloat());
    void addData(odbEnum::odbResultPositionEnum position,
        const odbInstance& instance,
        const odbSequenceInt& labels,
        const odbSequenceSequenceFloat& data,
        const odbSectionPoint& sectionPoint,
        const odbSequenceSequenceSequenceFloat& coordSystem,
        const odbSequenceSequenceFloat& conjugateData
        = odbSequenceSequenceFloat());

    void addData(odbEnum::odbResultPositionEnum position,
        const odbSet& set,// instance level set
        const odbSequenceSequenceFloat& data,
        const odbSectionPoint& sectionPoint
        = odbSectionPoint(),
        // const odbSequenceSequenceSequenceFloat& coordinateSystem
        //= odbSequenceSequenceSequenceFloat(),
        const odbSequenceSequenceFloat& conjugateData
        = odbSequenceSequenceFloat()
    );


    void addData(odbFieldOutput& field);

    // value
    odbFieldValue values(int i) const;
    const odbSequenceFieldValue& values() const;
    const odbSequenceFieldBulkData& bulkDataBlocks() const;

    // locations
    odbFieldLocation locations(int i) const;
    const odbSequenceFieldLocation& locations() const;

    // math operators
    odbFieldOutput operator += (odbFieldOutput&);
    odbFieldOutput operator -= (odbFieldOutput&);
    odbFieldOutput operator *= (float);
    odbFieldOutput operator /= (float);

    odbFieldOutput getTransformedField(const odbDatumCsys&,
        odbEnum::odbAxisEnum shell2axis = odbEnum::AXIS_2,
        double projectionTol = 0.52359878) const;
    odbFieldOutput getTransformedField(const odbDatumCsys&,
        odbFieldOutput& deformation,
        odbEnum::odbAxisEnum shell2axis = odbEnum::AXIS_2,
        double projectionTol = 0.52359878) const;
    odbFieldOutput getTransformedField(const odbDatumCsys&,
        odbFieldOutput& deformation,
        odbFieldOutput& rotation,
        odbEnum::odbAxisEnum shell2axis = odbEnum::AXIS_2,
        double projectionTol = 0.52359878) const;

    // undocumented and unsupported
    odbFieldOutput();
    odbFieldOutput(const QString& name,
        const QString& descrip,
        const odbEnum::odbDataTypeEnum datType,
        const odbSequenceString& componentLabels,
        const odbSequenceInvariant& validInvar,
        const ddbAssemblyCOW assy,
        const int& frameIndex);
    odbFieldOutput(const odbFieldOutput& fieldobj,
        const ddbFieldFrameCOW dff,
        const ddbFieldStepCOW dfs,
        const int& frameIndex);

    odbFieldOutput getScalarField(odbEnum::odbInvariantEnum i,
        bool mayUseAlternate) const;
    odbFieldOutput getScalarField(const QString& componentLabel,
        bool mayUseAlternate) const;

    int frameIndex() const { return m_frameIndex; }
    // persistence constructors and members
    bool IsOrphan() const;
    odbFieldOutput(const QString& name,
        const ddbAssemblyCOW assy,
        const ddbFieldFrameCOW dff,
        const ddbFieldStepCOW dfs,
        const int& frameIndex);
    odbFieldOutput(const QString name,
        const QString descrip,
        const odbEnum::odbDataTypeEnum datType,
        const odbSequenceString componentLabels,
        const odbSequenceInvariant& validInvar,
        const ddbAssemblyCOW assy,
        const ddbFieldFrameCOW dff,
        const ddbFieldStepCOW dfs,
        const int& frameIndex,
        int dim = 0, int dim2 = 1,      // for vector & matrix
        const odbEnum::odbDataSubtypeEnum subtype = odbEnum::UNDEFINED_DATASUBTYPE);

    bool update(const odbSequenceInt& subNames);

    void addData(odbEnum::odbResultPositionEnum position,
        const ddbPartInstance& instance,
        const odbSequenceInt& labels,
        const odbSequenceSequenceFloat& data,
        const odbSectionPoint& sectionPoint,
        const odbSequenceSequenceSequenceFloat& coordSystem =
        odbSequenceSequenceSequenceFloat(),
        const odbSequenceSequenceFloat& conjugateData =
        odbSequenceSequenceFloat());


    // members
    odbSequenceInt SubFieldNames() const { return m_subFieldNames; }
    bool hasOrientation() const { return m_hasOrientation; }
    int dim() const { return m_dim; }
    int dim2() const { return m_dim2; }

    const odbSequenceSubField& SubField() const;

    // mutators
    void setDescription(const QString& descrip);
    void setName(const QString& descrip);
    void setOrphan(bool isOrphan);
    void readLocations();
    void adjustType();

    // utility
    static void CheckFieldInvariants(
        const odbEnum::odbDataTypeEnum& fieldType,
        const odbSequenceInvariant& invar);

    ddbAssemblyCOW Assembly() { return m_rootAssy; }
    ddbFieldFrameCOW fieldFrame() const { return m_ddbFieldFrame; };
    ddbFieldStepCOW fieldStep() const { return m_ddbFieldStep; };

private:
    QString                      m_name; // 0
    QString                      m_description;  // 16
    odbEnum::odbDataTypeEnum      m_dataType;  //32
    odbEnum::odbDataSubtypeEnum   m_dataSubtype;  //36
    bool                            m_isComplex; //40
    bool                            m_hasOrientation;  //41
    int                             m_dim, m_dim2; // for vector & matrix //44,48
    odbSequenceInvariant           m_validInvar; //56
    odbSequenceString              m_componentLabels; // 88
    mutable odbSequenceFieldBulkData m_bulkDataBlocks; // 120
    odbSequenceFieldValue          m_fieldValueCont;  //256
    odbSequenceFieldLocation       m_fieldLocationCont;  //360
    odbEnum::odbResultPositionEnum m_position;
    // persistence members
    bool m_Orphan;  //392
    ddbAssemblyCOW m_rootAssy;  //408
    ddbFieldFrameCOW m_ddbFieldFrame;//416
    ddbFieldStepCOW m_ddbFieldStep;//432
    odbSequenceInt m_subFieldNames; //448
    int  m_frameIndex; // 480
    bool m_isEngineeringTensor; // 484

    // internal persistence utility functions
    void CheckComponentNames();
    ddbField GetDDBField(const ddbFieldContainer& fieldCont, int subFieldKey);
    void SetInternalData(const ddbField& ddbField);
    void CheckForCastToFullTensor(const resFieldDescription& fieldDescript);

    void GetClassSubData(
        odbEnum::odbResultPositionEnum position,
        const odbSequenceInt& Labels,
        const cowMapInt2Int& positionMap,
        const cowMapInt2Int& classMap,
        const ddbSubset& subSet,
        const ddbElementClass& elClass,
        const odbSequenceSequenceFloat& data,
        const odbSequenceSequenceFloat& conjugateData,
        odbSequenceSequenceFloat& requestData,  // out
        const odbSequenceSequenceSequenceFloat& coordSystem,
        odbSequenceSequenceSequenceFloat& requestCoordSystem  // out
    ) const;

    bool IsCompatibleField(odbFieldOutput& field);
    void AddDdbFieldsFromApiField(odbFieldOutput& field, const ddbAssembly& assembly);

    ddbField WriteData(ddbFieldDescription& fieldD,
        const odbSequenceSequenceFloat& data,
        const odbSequenceSequenceSequenceFloat& coordSystem);
    ddbField WriteOrientation(const ddbFieldDescription& fieldD,
        int numData,
        const odbSequenceSequenceSequenceFloat& coordSystem);
    ddbField WriteScalarData(const ddbFieldDescription& fieldD,
        const odbSequenceSequenceFloat& data);
    ddbField WriteVectorData(const ddbFieldDescription& fieldD,
        const odbSequenceSequenceFloat& data,
        const odbSequenceSequenceSequenceFloat& coordSystem);
    ddbField WriteMatrixData(const ddbFieldDescription& fieldD,
        const odbSequenceSequenceFloat& data);
    ddbField WriteTensorData(const ddbFieldDescription& fieldD,
        const odbSequenceSequenceFloat& data,
        const odbSequenceSequenceSequenceFloat& coordSystem);

    ddbField getPartDispField(const odiKBaseInstanceShortcut&,
        const odbSequenceSubField&) const;

    void extrapolateField(odbEnum::odbResultPositionEnum position,
        const odbSequenceFieldValue& extrapCont,
        bool odbReadOnly = false,
        bool orphaned = false,
        bool extrapOrient = true);

    void extrapolateSingleField(resOutputPositionEnm resPosition,
        odbEnum::odbResultPositionEnum position,
        ddbField sourceField,
        bool odbReadOnly,
        bool extrapOrient,
        const ddbModel& model,
        odbSequenceInt& newSubFieldNames,
        odbSequenceFieldValue& newFieldValueCont,
        odbSequenceFieldLocation& newFieldLocationCont,
        ddbFieldContainer& fc,
        bool timing,
        QElapsedTimer& timer1,
        QElapsedTimer& timer2);

    void updateFieldDescription(
        const ddbModel& model,
        const ddbFieldDescription&,
        const resFieldDescription&,
        const ddbField&,
        ddbFieldDescription&,
        odbEnum::odbResultPositionEnum position,
        resFieldDataFloat& orientData,
        bool odbReadOnly = false,
        bool extrapOrient = true
    );

};

COWCOW_DECL(odbFieldOutput);

#endif // odbFieldOutput_h
