#ifndef kfdCMappedField_h
#define kfdCMappedField_h

#include <kfdCAnalyticalField.h>
#include <kfdCOdbMeshRegionData.h>
#include <kfdCCGNSMeshRegionData.h>
#include <kfdCH5MeshRegionData.h>

#include <clsxp2DArrayDouble.h>
#include <clsxpMapString2ArrayDouble.h>
#include <omuPrimEnum.h>

enum kfdCMappingAlgorithmEnum
{
    SURFACE,
    VOLUMETRIC
};

class kfdCMappedField : public kfdCAnalyticalField
{
public:
    enum searchTolTypeEnum
    {
        ABSOLUTE,
        RELATIVE
    };

    enum regionTypeEnum
    {
        MESH,
        POINT,
        CGNS,
        H5
    };

    enum pointDataFormatEnum
    {
        XYZ,
        GRID
    };

    enum gridPointPlaneEnum
    {
        PLANE12,
        PLANE23,
        PLANE13,
        PLANE21,
        PLANE32,
        PLANE31,
    };

    enum fieldDataTypeEnum
    {
        SCALAR,
        VECTOR
    };

	kfdCMappedField();
	virtual kfdCAnalyticalField* Copy() const;

	virtual void AssertValid() const;     // Consistency check

    regionTypeEnum regionType; // 128, 32
    fieldDataTypeEnum fieldType; // 132, 33
    bool isPartLevelData; // 136, 34
    pointDataFormatEnum pointDataFormat; // 140, 35
    gridPointPlaneEnum gridPointPlane; // 144, 36
    clsxp2DArrayDouble xyzPointData; // 152
    clsxp2DArrayDoubleMap gridPointData; // 184
    double defMappedVal;
    kfdCMappingAlgorithmEnum mappingAlgorithm; // 224, 56
    searchTolTypeEnum searchTolType; // 228, 57
    double boundarySearchTol;  // 232, 29
    double neighborSearchTol; // 240, 30
    double negNormalSearchTol; // 248, 31
    double posNormalSearchTol; // 256, 32
    double coordScale1; // 264, 33;
    double coordScale2; // 272, 34;
    double coordScale3; // 280, 35;
    bool scaleCoordinates; // 288
    kfdCOdbMeshRegionDataCOW odbMeshRegion;
    kfdCCGNSMeshRegionDataCOW cgnsMeshRegion;
    kfdCH5MeshRegionDataCOW h5MeshRegion;
    bool isZeroPressureHeight;

    // Default methods
    static inline double boundarySearchTolDef();
    static inline double defaultMappedValueDef();
    static inline fieldDataTypeEnum fieldDataTypeDef();
    static inline gridPointPlaneEnum gridPointPlaneDef();
    static inline kfdCMappingAlgorithmEnum mappingAlgorithmDef();
    static inline double negativeNormalSearchTolDef();
    static inline bool partLevelDataDef();
    static inline pointDataFormatEnum pointDataFormatDef();
    static inline double positiveNormalSearchTolDef();
    static inline regionTypeEnum regionTypeDef();
    static inline searchTolTypeEnum searchTolTypeDef();

    // command string methods
    static const char* constructorCmd();
    static const char* addGridPointDataCmd();
    static const char* boundarySearchTolCmd();
    static const char* coordinateScalingFactorsCmd();
    static const char* defaultMappedValueCmd();
    static const char* fieldDataTypeCmd();
    static const char* gridPointDataCmd();
    static const char* gridPointPlaneCmd();
    static const char* mappingAlgorithmCmd();
    static const char* negativeNormalSearchTolCmd();
    static const char* odbMeshRegionDataCmd();

    static const char* cgnsMeshRegionDataCmd();
    static const char* h5MeshRegionDataCmd();
    static const char* isZeroPressureHeightCmd();

    static const char* partLevelDataCmd();
    static const char* pointDataFormatCmd();
    static const char* positiveNormalSearchTolCmd();
    static const char* regionTypeCmd();
    static const char* removeGridPointDataCmd();
    static const char* scaleCoordinatesCmd();
    static const char* searchTolTypeCmd();
    static const char* xyzPointDataCmd();
	static const char* neighborhoodSearchTolCmd();

    
        // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kfdCMappedField(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

typedef omuPrimEnum<kfdCMappingAlgorithmEnum, 1> kfdCMappingAlgorithmConst;
typedef omuPrimEnum<kfdCMappedField::searchTolTypeEnum, 1> kfdCMappedFieldSearchTolTypeConst;
typedef omuPrimEnum<kfdCMappedField::regionTypeEnum, 1> kfdCMappedFieldRegionTypeConst;
typedef omuPrimEnum<kfdCMappedField::pointDataFormatEnum, 1> kfdCMappedFieldPointDataFormatConst;
typedef omuPrimEnum<kfdCMappedField::gridPointPlaneEnum, 1> kfdCMappedFieldGridPointPlaneEnumConst;
typedef omuPrimEnum<kfdCMappedField::fieldDataTypeEnum, 1> kfdCMappedFieldFieldDataTypeConst;


inline kfdCAnalyticalField* kfdCMappedField::Copy() const
{
	return new kfdCMappedField(*this);
}

inline double kfdCMappedField::boundarySearchTolDef()
{
	return 0.0;
}
inline double kfdCMappedField::defaultMappedValueDef()
{
	return 0.0;
}

inline kfdCMappedField::fieldDataTypeEnum kfdCMappedField::fieldDataTypeDef()
{
	return kfdCMappedField::SCALAR;
}

inline kfdCMappedField::gridPointPlaneEnum kfdCMappedField::gridPointPlaneDef()
{
	return kfdCMappedField::PLANE12;
}

inline kfdCMappingAlgorithmEnum kfdCMappedField::mappingAlgorithmDef()
{
	return kfdCMappingAlgorithmEnum::SURFACE;
}
inline double kfdCMappedField::negativeNormalSearchTolDef()
{
	return 0.0;
}
inline bool kfdCMappedField::partLevelDataDef()
{
	return false;
}
inline kfdCMappedField::pointDataFormatEnum kfdCMappedField::pointDataFormatDef()
{
	return pointDataFormatEnum::XYZ;
}
inline double kfdCMappedField::positiveNormalSearchTolDef()
{
	return 0.0;
}
inline kfdCMappedField::regionTypeEnum kfdCMappedField::regionTypeDef()
{
	return regionTypeEnum::POINT;
}
inline kfdCMappedField::searchTolTypeEnum kfdCMappedField::searchTolTypeDef()
{
	return searchTolTypeEnum::ABSOLUTE;
}


#endif