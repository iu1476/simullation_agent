/* -*- mode: c++ -*- */
#ifndef odbFieldValueList_h
#define odbFieldValueList_h

// Begin local includes
#include <odbFieldValue.h>
#include <cowList.h>
#include <rgnCResEnum.h>
// End local includes

// Forwar declaration
class ddbField;
class ddbFieldDescription;
class ddbScalarFloat;
class ddbScalarDouble;
class ddbVectorFloat;
class ddbVectorDouble;
class ddbMatrixFloat;
class ddbMatrixDouble;
class ddbTensorFloat;
class ddbTensorDouble;
class ddbQuaternionFloat;
class ddbQuaternionDouble;
class odbFieldBulkData;

class odbFieldValueList 
{
  friend class odbFieldBulkData;

public:    // undocumented and unsupported
    odbFieldValueList();
    odbFieldValueList(const odbFieldValueList&);
    ~odbFieldValueList();

    odbFieldValueList& operator=(const odbFieldValueList & rhs);

    void Construct(
        const ddbField& DdbField,
        const ddbFieldDescription& FieldDescript,
        const odbEnum::odbDataTypeEnum& MasterDataType,
        const cowListInt SubsetIndices
    );

    const odbFieldValue ConstGet(const int& index) const;
    odbFieldValue Get(const int& index);
    inline int Size() const { return dataLength; };
    void ClearAll();
    inline void clear() { ClearAll(); };
    const float* ConstGetData() const { return data; };
    inline int Width() const { return dataWidth; };


private:
    float* data;   // 0   
    float* conjugateData; // 8 1
    float* orientation; //16 2
    double* dataDbl;// 24 3
    double* conjugateDataDbl; // 32 4
    double* orientationDbl; //40 5
    int* nodeLabel; //48 6
    int* elementLabel; //56 7
    odbEnum::odbElementFaceEnum * faceId; // 64 8
    int dataSize;  //72 18
    int dataLength;  //76 19
    int dataWidth;  //80  20
    int numEntities; //84  21
    int orientationWidth; //88  22
    int ElementClassIndex; //92  23
    int MeshIndex; //96  24
    odbEnum::odbResultPositionEnum position; //100 25
    odbEnum::odbPrecisionEnum precision; //104 26 
    int valuesPerElement;   //108 27 
    int numberOfNodes; //112 28
    resSetTypeEnm setType;   //116 29
    bool dataBorrowed; //120 
    bool isPair; //121
    cowListInt subsetIndices;   // 128, 32
    int numSubsetIndices;    //160
    odbInstanceCOW instanceCow; // 168
    odbEnum::odbDataTypeEnum masterDataType;  // 184
    bool engineeringTensor; //188
    QString elementType; //192
    odbSectionPoint SectionPoint;//208
    cowListString compLabels; //232
    cowListInt entities;    // 264 used when number of integ. points
    cowListInt integpts;    // 296 per face varies within element

    void Copy(const odbFieldValueList& src);

    void SetFieldLabels(const ddbFieldDescription& fieldDescript);

    void GetValuesByDataType(const ddbField& field,
			     const int& width,
			     const int& widthDest,
			     const odbEnum::odbDataTypeEnum& dataType);

    void GetScalarValues(const ddbField& f);
    void GetFloatScalarValues(const ddbScalarFloat& f);
    void GetDoubleScalarValues(const ddbScalarDouble& f);

    void GetVectorValues(const ddbField& f);
    void GetFloatVectorValues(const ddbVectorFloat& f);
    void GetDoubleVectorValues(const ddbVectorDouble& f);

    void GetMatrixValues(const ddbField& f);
    void GetFloatMatrixValues(const ddbMatrixFloat& f);
    void GetDoubleMatrixValues(const ddbMatrixDouble& f);

    void GetTensorValues(const ddbField& f, const int& width,
			 const int& widthDest, const odbEnum::odbDataTypeEnum& dataType);
    void GetFloatTensorValues(const ddbTensorFloat& f,
			      const int& width, const int& widthDest,
			      const odbEnum::odbDataTypeEnum& dataType);
    void GetDoubleTensorValues(const ddbTensorDouble& f,
			       const int& width, const int& widthDest,
			       const odbEnum::odbDataTypeEnum& dataType);

    void GetQuaternionValues( const ddbField& f);
    void GetFloatQuaternionValues( const ddbQuaternionFloat& f);
    void GetDoubleQuaternionValues( const ddbQuaternionDouble& f );

    odbSectionPoint sectionPoint(const ddbFieldDescription& fieldDescript);

    void SetFloatLCS( const ddbQuaternionFloat& q );
    void SetDoubleLCS( const ddbQuaternionDouble& q );
};

#endif // #ifndef odbFieldValueList_h
