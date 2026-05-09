#ifndef ddbMatrixFloat_h
#define ddbMatrixFloat_h

// Begin local includes
#include <ddbField.h>

class ddbMatrixFloat : public ddbField
{
    friend ddbMatrixFloat operator+(float lhs, const ddbMatrixFloat& rhs);
    friend ddbMatrixFloat operator+(const ddbMatrixFloat& lhs, float rhs);
    friend ddbMatrixFloat operator-(float lhs, const ddbMatrixFloat& rhs);
    friend ddbMatrixFloat operator-(const ddbMatrixFloat& lhs, float rhs);
    friend ddbMatrixFloat operator*(float lhs, const ddbMatrixFloat& rhs);
    friend ddbMatrixFloat operator*(const ddbMatrixFloat& lhs, float rhs);
    friend ddbMatrixFloat operator/(float lhs, const ddbMatrixFloat& rhs);
    friend ddbMatrixFloat operator/(const ddbMatrixFloat& lhs, float rhs);

    friend ddbMatrixFloat operator+(const ddbMatrixFloat& lhs, const ddbMatrixFloat& rhs);
    friend ddbMatrixFloat operator-(const ddbMatrixFloat& lhs, const ddbMatrixFloat& rhs);

    friend ddbMatrixFloat operator*(const ddbMatrixFloat& lhs, const ddbMatrixFloat& rhs);

public:
    ddbMatrixFloat(const resFieldShortcut& shortcut);
    ddbMatrixFloat(const resField& field);
    ddbMatrixFloat(resField* field);
    ddbMatrixFloat(const resFieldCOW& obj);
    ddbMatrixFloat();

    int rows() const;
    int cols() const;
    resMatrixTypeEnm type() const;
    float constGet(int dataIndex, int row, int col) const;
    float constGet(int dataIndex, int compIndex) const;
    const float* constGet(int dataIndex) const;

    void setDimensions(int rows, int cols);
    float& get(int dataIndex, int row, int col);
    float& get(int dataIndex, int compIndex);
    float* get(int dataIndex);

    ddbField transpose() const;

private:
};

#endif // ddbMatrixFloat_h