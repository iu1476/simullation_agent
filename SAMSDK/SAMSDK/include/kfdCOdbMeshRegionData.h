#ifndef kfdCOdbMeshRegionData_h
#define kfdCOdbMeshRegionData_h

#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayInt.h>
#include <clsxpListString.h>
#include <utfResEnum.h>
#include <odiCEnums.h>
#include <odiCOdmEnum.h>
#include <odpCEnums.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

class kfdCOdbMeshRegionData
{
public:
	kfdCOdbMeshRegionData();
	virtual ~kfdCOdbMeshRegionData();

	kfdCOdbMeshRegionData* Copy();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* constructorCmd();
    static const char* odbFileNameCmd();


    // DDB persistence
    kfdCOdbMeshRegionData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    // To allow this to inherit from kfdCField and
    // still be the object held by the container instead of the base class.
    static void CowDtor(clsIntCOW* cow);

    // Data members

//private:
    int stepIdx; // 8, 2
    int frameIdx; // 12, 3
    QString odbFileName; // 16, 2; 24, 3
    QString variable; // 32, 4; 40, 5
    odpCQuantityToPlotEnm quantityToPlot; // 48, 12
    bool average; // 52
    bool useRegions; // 53
    odmAveragingRegionsEnm regionBoundaries; // 56, 14
    bool includeFeatureBounds;// 60
    bool averageDisplayedOnly;// 61
    odmComputationMethodEnm computeAlgorithm; // 64, 16
    double averageCriteria; // 72, 9
    odiCTransformTypeEnm xformType; // 80, 20
    QString datumName;  // 88, 11; 96, 12;
    resComplexDisplayEnm numericForm; // 104, 26
    double complexAngle;    // 112, 14
    double featureAngle;    // 120, 15
    resCoordSystemEnm coordSystem; // 128, 32
    resDataTypeEnm dataType; // 132, 33
    resDataTypeEnm displayDataType; // 136, 34
    resOutputPositionEnm outputPosition; // 140, 35
    resOutputPositionEnm displayOutputPosition; // 144, 36
    resStorageTypeEnm storageType; // 148, 37
    calCVariableRefinementTypeEnm refinementType;   // 152, 38
    QString refinementLabel; // 160, 20; 168, 21
    int refinementIndex; // 176, 44
    int numCatSpecs; // 180, 45

    clsxp1DArrayInt diffLocs; // 184
    clsxp1DArrayInt catId; // 224
    clsxp1DArrayInt topId; // 264
    clsxp1DArrayInt botId; // 304
    clsxpListString catLabel; // 344
    clsxpListString topLabel; // 384
    clsxpListString botLabel; // 424

    clsUid m_ClsUid;

};

COWCOW2_DECL(kfdCOdbMeshRegionData, cowDirect);


#endif // !kfdCOdbMeshRegionData_h
