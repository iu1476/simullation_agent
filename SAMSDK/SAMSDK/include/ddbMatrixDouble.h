#ifndef ddbMatrixDouble_h
#define ddbMatrixDouble_h

// Begin local includes
#include <ddbField.h>

class ddbMatrixDouble : public ddbField
{
    friend ddbMatrixDouble operator+(double lhs, const ddbMatrixDouble& rhs);
    friend ddbMatrixDouble operator+(const ddbMatrixDouble& lhs, double rhs);
    friend ddbMatrixDouble operator-(const ddbMatrixDouble& lhs, double rhs);
    friend ddbMatrixDouble operator-(double lhs, const ddbMatrixDouble& rhs);
    friend ddbMatrixDouble operator*(double lhs, const ddbMatrixDouble& rhs);

    friend ddbMatrixDouble operator+(const ddbMatrixDouble& lhs, const ddbMatrixDouble& rhs);
    friend ddbMatrixDouble operator-(const ddbMatrixDouble& lhs, const ddbMatrixDouble& rhs);

    friend ddbMatrixDouble operator*(const ddbMatrixDouble& lhs, const ddbMatrixDouble& rhs);

public:
    ddbMatrixDouble(const resFieldShortcut& shortcut);
    ddbMatrixDouble(const resField& field);
    ddbMatrixDouble(resField* field);
    ddbMatrixDouble(const resFieldCOW& obj);
    ddbMatrixDouble();

    int rows() const;
    int cols() const;
    resMatrixTypeEnm type() const;
    double constGet(int dataIndex, int row, int col) const;
    double constGet(int dataIndex, int compIndex) const;
    const double* constGet(int dataIndex) const;

    void setDimensions(int rows, int cols);
    double& get(int dataIndex, int row, int col);
    double& get(int dataIndex, int compIndex);
    double* get(int dataIndex);

private:
};

#endif // ddbMatrixDouble_h