#ifndef odbFieldValueData_h
#define odbFieldValueData_h

#include <assert.h>
// Begin local includes
#include <odbTypes.h>
#include <odbEnum.h>
// End local includes

//
// Forward declarations
//

class odbFieldValueData
{
    friend odbFieldValueData operator + (const odbFieldValueData&,
        float);
    friend odbFieldValueData operator - (const odbFieldValueData&,
        float);
    friend odbFieldValueData operator / (const odbFieldValueData&,
        float);
    friend odbFieldValueData operator * (const odbFieldValueData&,
        float);
    friend odbFieldValueData operator + (float,
        const odbFieldValueData&);
    friend odbFieldValueData operator - (float,
        const odbFieldValueData&);
    friend odbFieldValueData operator / (float,
        const odbFieldValueData&);
    friend odbFieldValueData operator * (float,
        const odbFieldValueData&);
    friend odbFieldValueData operator + (const odbFieldValueData&,
        const odbFieldValueData&);
    friend odbFieldValueData operator - (const odbFieldValueData&,
        const odbFieldValueData&);
    friend odbFieldValueData operator / (const odbFieldValueData&,
        const odbFieldValueData&);
    friend odbFieldValueData operator * (const odbFieldValueData&,
        const odbFieldValueData&);

public:
    odbFieldValueData();
    odbFieldValueData(int width, odbEnum::odbPrecisionEnum precision);
    odbFieldValueData(const float* data,
        int width);
    odbFieldValueData(const double* data,
        int width);
    odbFieldValueData(const odbSequenceFloat& sf);
    odbFieldValueData(const odbSequenceDouble& sd);

    odbFieldValueData(const odbFieldValueData& copy);
    odbFieldValueData& operator=(const odbFieldValueData& copy);
    ~odbFieldValueData();

    //
    bool operator == (const odbFieldValueData& rhs) const;
    bool operator != (const odbFieldValueData& rhs) const;

    odbEnum::odbPrecisionEnum precision() const { return (Data ? odbEnum::SINGLE_PRECISION : odbEnum::DOUBLE_PRECISION); }

    // 
    void SetData(const odbSequenceFloat& data);
    void SetData(const odbSequenceDouble& data);
    void SetData(const float* data);
    void SetData(const double* data);
    void SetData(const float* data, const int& width);
    void SetData(const double* data, const int& width);
    void SetConjugateData(const float* data);
    void SetConjugateData(const float& data);
    void SetConjugateData(const double* data);
    void SetConjugateData(const double& data);
    void SetData(const float& data);
    void SetData(const double& data);
    void BorrowData(const float* data, const int& width);
    void BorrowData(const double* data, const int& width);
    void BorrowData(const float* data);
    void BorrowData(const double* data);
    void BorrowConjugateData(const float* data);
    void BorrowConjugateData(const double* data);

    // data
    odbSequenceFloat data() const { return odbSequenceFloat(ConstGet(), DataWidth); };
    odbSequenceFloat conjugateData() const {
        return ConjugateData ? odbSequenceFloat(ConstGet2(), DataWidth) : odbSequenceFloat();
    };
    odbSequenceDouble dataDouble() const { return odbSequenceDouble(ConstGetDouble(), DataWidth); };
    odbSequenceDouble conjugateDataDouble() const {
        return ConjugateDataDouble ? odbSequenceDouble(ConstGetDouble2(), DataWidth) : odbSequenceDouble();
    };
    float* Get() { return Data; };
    float* Get2() { return ConjugateData; };
    const float* ConstGet() const { return Data; };
    const float* ConstGet2() const { return ConjugateData; };
    double* GetDouble() { return DataDouble; };
    double* GetDouble2() { return ConjugateDataDouble; };
    const double* ConstGetDouble() const { return DataDouble; };
    const double* ConstGetDouble2() const { return ConjugateDataDouble; };
    float* Get(const int& column) { assert(column < DataWidth); assert(Data); return &Data[column]; };
    float ConstGet(const int& column) const { assert(column < DataWidth); assert(Data); return Data[column]; };
    double* GetDouble(const int& column) { assert(column < DataWidth); assert(DataDouble); return &DataDouble[column]; };
    double ConstGetDouble(const int& column) const { assert(column < DataWidth); assert(DataDouble); return DataDouble[column]; };

    int width() const { return DataWidth; };

    // math 
    odbFieldValueData opPower(float pow) const;
    odbFieldValueData opPower(const odbFieldValueData& pow) const;

private:
    float* Data; // 0
    float* ConjugateData; // 8, 1
    double* DataDouble; // 16, 2
    double* ConjugateDataDouble; // 24, 3
    int DataWidth; // 32, 8
    bool Borrowed; // 36

    void ClearMem();
    void AllocMem(const uint width, odbEnum::odbPrecisionEnum prec);
};

#endif // odbFieldValueData_h