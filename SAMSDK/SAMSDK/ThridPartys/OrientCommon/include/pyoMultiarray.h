/* -*- mode: c++ -*- */
#ifndef pyoMultiarray_h
#define pyoMultiarray_h

//
// Begin Local Includes
//
#include <omuPrimArray.h>
#include <cowCountedHld.h>
//

//
// class declarations
//
typedef struct _object PyObject;

#ifndef NPY_NDARRAYOBJECT_H
struct PyArrayObject;
#endif

//
// class definition
//
class pyoMultiarray 
{
public:
    pyoMultiarray(const PyArrayObject *ar);

    ~pyoMultiarray();

    static const char *TypeName();
    
    //
    // pyoMultiarray interface
    //
    omuPrimArray *AsPrimArray() const;

    // return a new PyArrayObject from an omuPrimArray object
    // Used by VisitPrimArray methods
    static PyObject *NewPyArrayObject(const omuPrimArray &pa);

private:
    // The reason for having this is so that the
    // data can be borrowed by an omuPrimArray
    // which would avoid the copying expense
    omuPrimArrayDataHolder dataOwner; // 0, 0; 8, 1

    // pointer to the Python array object
    omuPrimNumber::DataTypeEnm typeCode; // 16, 4
    int pyType; // 20, 5
    int itemSize; // 24, 6
    int numDims; // 28, 7
    cowListInt dims; // 32, 8
    cowListInt strides;// 64, 16

    void SetPrimNumberType(const PyArrayObject* arr);
};

struct pyoMultiarrayData : public omuPrimArrayData
{    
    const PyArrayObject* marray; // 24, 3
    pyoMultiarrayData(const PyArrayObject *m);
    ~pyoMultiarrayData();
};


#endif // #ifdef pyoMultiarray_h
