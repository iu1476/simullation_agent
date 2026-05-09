#ifndef resMatrix_h
#define resMatrix_h

// Begin local includes
#include <resField.h> 
#include <resHolder.h>

// Forward declarations
template <class T> class resVector;

template <class T>
class resMatrix : public resField
{
    //todo

public:
    // resMatrix(const resFieldDescriptionShortcut& description);
    // resMatrix(const resFieldDescriptionShortcut& description,
    //     int rows, int cols, resMatrixTypeEnm type = res_MATRIX_GENERIC);
    // resMatrix(const resFieldDescriptionShortcut& description,
    //     resHolder<T> data);
    // resMatrix(const resFieldDescriptionShortcut& description,
    //     resHolder<T> data,
    //     int rows, int cols, resMatrixTypeEnm type = res_MATRIX_GENERIC);

    // resMatrix(resFieldDescription* description);
    // resMatrix(resFieldDescription* description,
    //     int rows, int cols, resMatrixTypeEnm type = res_MATRIX_GENERIC);
    // resMatrix(resFieldDescription* description,
    //     resHolder<T> data);
    // resMatrix(resFieldDescription* description,
    //     resHolder<T> data,
    //     int rows, int cols, resMatrixTypeEnm type = res_MATRIX_GENERIC);

    // resMatrix();
    // resMatrix(const resMatrix<T>& copy);
    // resMatrix(const resVector<T>& vector,
    //     int rows, int cols, resMatrixTypeEnm type = res_MATRIX_GENERIC);

    // ~resMatrix();

    // resMatrix<T>& operator=(const resMatrix<T>& rhs);

    void Allocate() { ConstFieldDescription().Allocate(fieldData); }
    void SetData(resHolder<T> data) { fieldData = data; };
    // void SetDimensions(int rows, int cols,
    //     resMatrixTypeEnm type = res_MATRIX_GENERIC);

    // virtual resField* Copy() const;

    // Accessors
    int Width()    const { return ConstFieldDescription().Width(); }
    int Length()   const { return ConstFieldDescription().Length(); }
    int Rows()     const { return rows; }
    int Cols()     const { return cols; }
    resMatrixTypeEnm Type() const { return type; }

    const resHolder<T>& ConstData() const { return fieldData; }

    //T ConstGet(int i, int r, int c) const;
    T ConstGet(int i, int k)        const { return fieldData.ConstGet(i, k); }
    const T* ConstGet(int i)        const { return fieldData.ConstGet(i); }

    // Unary operations - pure virtual in the base class 
    // resField* UnaryNegative() const;
    // resField* opAbs()         const;
    // resField* opAmplitude()   const;
    // resField* opPhase()       const;
    // resField* opReal()        const;
    // resField* opImag()        const;

    // resField* Transpose()     const;

    // Mutators
    //T& Get(int i, int r, int c);
    T& Get(int i, int k) { return fieldData.Get(i, k); }
    T* Get(int i) { return fieldData.Get(i); }

    // Math operators
    // void ScalarAdd(const resMatrix<T>& lhs, const T rhs);
    // void ScalarSub(const resMatrix<T>& lhs, const T rhs);
    // void ScalarMult(const resMatrix<T>& lhs, const T rhs);
    // void ScalarDiv(const resMatrix<T>& lhs, const T rhs);

    // resMatrix<T>* operator+(const resMatrix<T>& rhs) const;
    // resMatrix<T>* operator-(const resMatrix<T>& rhs) const;

    // resMatrix<T>* MatrixMult(const resMatrix<T>& rhs) const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    // static void* Ctor(clsReadVisitor& rv);
    // resMatrix(const clsReadVisitor& rv);
    // virtual void DBWrite(const clsWriteVisitor& wv) const;
    // static void InitializeMetadata(clsClassRegistrar& reg);

private:
    resHolder<T> Matrix() { return fieldData; }
    // void HaveDimensions() const;
    // void CheckDimensions() const;
    // void CheckSizes(const resMatrix<T>& m) const;

    resHolder<T> fieldData;
    int rows;
    int cols;
    resMatrixTypeEnm type;

    clsUid m_ClsUid;
};


#define RESMATRIX_DECL(TYPE, NAME)\
typedef resMatrix<TYPE> NAME;

#endif // #ifndef resMatrix_h