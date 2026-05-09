/* -*- mode: c++ -*- */
#ifndef odbFieldBulkData_h
#define odbFieldBulkData_h

// Begin local includes
#include <odbEnum.h>
#include <odbSectionPoint.h>
#include <rgnCResEnum.h>
#include <ddbFieldDescription.h>
#include <cowArrayCOW.h>
#include <cowCOW.h>
// End local includes

//
// Forward declarations
//
class odbFieldValueList;
class odbInstance;
COWCOW_DECL(odbInstance);



class odbFieldBulkData
{

public:

    // documented and supported

    odbEnum::odbResultPositionEnum position() const { return Position;} ;
    odbEnum::odbDataTypeEnum type() const { return DataType; };
    odbEnum::odbPrecisionEnum precision() const { return outputPrecision; }
    const odbInstance& instance() const { return Instance.ConstGet();};
    const odbSectionPoint& sectionPoint() const { return SectionPoint; };

    int* elementLabels() const;
    int* nodeLabels() const { return nodeLabel; };
    int* integrationPoints() const;
    QString baseElementType() const {return elementType; };
    odbEnum::odbElementFaceEnum* faces() const;
    int valuesPerElement() const { return _valuesPerElement;};
    int numberOfElements() const;
    int numberOfNodes() const { return _numberOfNodes; }
    odbSequenceString componentLabels() const {return compLabels;}

    // data
    float* data() const { return dataPtr; };
    float* conjugateData() const { return conjugateDataPtr; };
    float* localCoordSystem() const { return orientation; };
    double* dataDouble() const { return dataDoublePtr; };
    double* conjugateDataDouble() const { return conjugateDataDoublePtr; };
    double* localCoordSystemDouble() const { return orientationDouble; };
    float* mises() const;
    int orientationWidth() const { return OrientationWidth; };
    int width() const { return dataWidth; };
    int length() const { return dataLength; };

    // undocumented and unsupported

    odbFieldBulkData();
    odbFieldBulkData& operator=(const odbFieldBulkData & rhs);
    odbFieldBulkData(const odbFieldValueList& fieldValueList, ddbFieldDescription fd);
    odbFieldBulkData(const odbFieldBulkData& );
    ~odbFieldBulkData();
    const ddbFieldDescription & fieldDescription() const { return _fd; }

private:
    float* dataPtr; // 0
    float* conjugateDataPtr; // 8, 1
    float* orientation; // 16, 2
    double* dataDoublePtr; // 24, 3
    double* conjugateDataDoublePtr; // 32, 4
    double* orientationDouble; // 40, 5
    float* misesPtr; // 48, 6
    int* nodeLabel; // 56, 7
    int* elementLabel; // 64, 8
    int* integrationPoint; // 72, 9
    odbEnum::odbElementFaceEnum * faceId; // 80, 10
    int dataLength; // 88, 22
    int dataWidth; // 92, 23
    int OrientationWidth; // 96, 24
    odbEnum::odbResultPositionEnum Position; // 100, 25
    odbEnum::odbDataTypeEnum DataType; // 104, 26
    odbEnum::odbPrecisionEnum outputPrecision; // 108, 27
    odbInstanceCOW Instance; // 112, 28
    QString elementType; // 128, 31
    odbSectionPoint SectionPoint; // 144
    odbSequenceString compLabels; // 168
    odbSequenceInt entities; // 200
    odbSequenceInt integpts; // 232
    bool engineeringTensor; // 264
    resSetTypeEnm setType; // 268, 67
    int* _elementLabel; // 272, 34
    int _valuesPerElement; // 280, 70
    int _numberOfNodes; // 284, 71
    odbEnum::odbElementFaceEnum * _faceId; // 288, 36
    ddbFieldDescription _fd; // 296

    void Copy(const odbFieldBulkData& rhs);
    void Construct(const odbFieldValueList& fieldValueList);
    void clear();
};

COWARRAYCOW_DECL(odbFieldBulkData)

#endif // #ifndef odbFieldBulkData_h