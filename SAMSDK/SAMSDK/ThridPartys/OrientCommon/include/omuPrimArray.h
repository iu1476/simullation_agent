/* -*- mode: c++ -*- */
#ifndef omuPrimArray_h
#define omuPrimArray_h

//
// Begin Local Includes
//
#include <cowCountedHld.h>
#include <cowListInt.h>
#include <omuPrimSequence.h>
#include <omuPrimNumber.h>
//
// End local includes
//

//
// class declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// omuPrimArrayDataStruct
//
// This data structure owns pointers to data.
//
// This will be held by a cowCountedHld, since the data
// can outlive the omuPrimArray object if the
// 'base' object is deleted while a 'derived' object still
// exists
//
struct omuPrimArrayData
{
    char* data; // 8, 1
    int strides; // 16, 4

    omuPrimArrayData(char* a, int b)
        :   data(a), strides(b) {}
    omuPrimArrayData()
        :   data(nullptr), strides(0) {}

    char* ConstGetData() const { return data; }
    virtual ~omuPrimArrayData();
};

//
// Defines
//
COWCOUNTEDHLD_DECL(omuPrimArrayData, omuPrimArrayDataHolder);

//
// Class definition
//
class omuPrimArray : public omuPrimSequence
{
public:
    // Constructors, Destructor

    // numDims is tested in omuPrimTuple::Get - it is meaningless otherwise
    // without values for the dimensions
    omuPrimArray(int numDims = 0)
        :   omuPrimSequence('o'),
            dataOwner(NULL),
            numDims(numDims),
            data(NULL),
            typeCode((omuPrimNumber::DataTypeEnm)-1), 
            pyType(0), 
            isSAMNDarray(false), 
            colZeroIsInt(false) 
    {

    }

    omuPrimArray(
        int numDimsArg, 
        const cowListInt& dimsArg,
        omuPrimNumber::DataTypeEnm typeArg,
        char* dataArg = NULL
    );

    omuPrimArray(int ndArg, const cowListInt& dimsArg, double* arrayArg);

    omuPrimArray(int ndArg, const cowListInt& dimsArg, float* arrayArg);

    // copy from a PrimSequence
    omuPrimArray(const omuPrimSequence& ps);

    // copy constructor
    omuPrimArray(const omuPrimArray& pa);

    // constructor used by ConstGetArrayItem - borrows data
    omuPrimArray(int numDimsArg, const cowListInt& dimsArg, const cowListInt& stridesArg, char* dataArg,
        int pyTypeArg,
        omuPrimNumber::DataTypeEnm typeCodeArg,
        omuPrimArrayDataHolder ownerArg);

    ~omuPrimArray();

    static const char* TypeName();

    // Primitive interface
    //
    virtual QString AsString(int depth = 0) const;
    virtual bool operator==(const omuPrimitive&) const;
    virtual QString TypeString() const;
    virtual omuPrimitive* Copy() const; // returns new reference

    // Accept method that omuPrimArray must implement so objects
    // can be visited by derived visitors.
    virtual void Accept(omuPrimVisitor* visitor);

    //
    // Sequence Interface 
    //
    int Length() const;

    // get a value from the sequence at given index
    // (Python style negative index not allowed)
    //
    // Return a _new_ omuPrimArray of num dims -1
    // (which does not own it's own data)
    //
    // unless num dims == 1, in which case returns
    // an element of the array.
    //
    // returns a new reference ** Don't forget to delete **
    //
    virtual const omuPrimitive* Index(int idx) const;

    // create _new_ sequence with range of values from original sequence
    // (out of range args are allowed - as in Python)
    virtual omuPrimSequence* Slice(int loArg = 0, int hiArg = INT_MAX) const;

    // create _new_ sequence which is original sequence repeated n times
    virtual omuPrimSequence* Repeat(int numArg) const;

    // create _new_ sequence which is original sequence "+" new sequence
    virtual omuPrimSequence* Concat(omuPrimSequence* seqArg) const;

    //
    // The omuPrimArray interface
    //

    virtual int ConstGetNumDimensions() const { return numDims; }
    virtual int ConstGetDimension(int i) const { return dims.ConstGet(i); }

    virtual omuPrimNumber::DataTypeEnm ConstGetPrimNumberType() const
    {
        return typeCode;
    }

    virtual int ConstGetItemSize() const;
    virtual int ConstGetNumElements() const;
    virtual int ConstGetArraySize() const;

    virtual char* ConstGetData() const { return data; }

    // pyType accessors
    virtual char ConstGetPyType() const // type code used by multiarray
    {
        return pyType;
    }

    virtual void SetPyType(const int pyTypeArg)
    {
        pyType = pyTypeArg;
    }
    virtual void SetPyType(const omuPrimNumber::DataTypeEnm tc);

    // short cuts for up to 4 dimensional array
    void SetItem(const omuPrimNumber&,
        int i0, int i1 = -1, int i2 = -1, int i3 = -1);

    omuPrimNumber ConstGetItem(int i0, int i1 = -1,
        int i2 = -1, int i3 = -1) const;
    double ConstGetDouble(int i0, int i1 = -1, int i2 = -1, int i3 = -1) const;
    int ConstGetInt(int i0, int i1 = -1, int i2 = -1, int i3 = -1) const;

    virtual omuPrimArray& operator=(const omuPrimArray&);

    //
    // Messaging/database interface
    //

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    // data, dimensions, strides are borrowed pointers.
    // They are owned by the cowCountedHld dataOwner.
    // This keeps track automatically, and deletes them
    // when they are no longer referenced.
    omuPrimArrayDataHolder dataOwner; // 32, 4; 40, 5

    int numDims;  //48  12
    cowListInt dims; // 56, 14
    cowListInt strides;// 88, 22
    char* data;  // 120, 15

    omuPrimNumber::DataTypeEnm typeCode; // 128, 32
    int pyType; // 132, 33
    

    bool isSAMNDarray; // 144
    bool colZeroIsInt; // 145

private:
    omuPrimNumber ConstGetNumericItem(int i) const;
    omuPrimArray* ConstGetArrayItem(int i) const;

    char* Index2Ptr(int i) const;

    // basic allocation function
    // if strides is NULL, the data is copied.
    bool FromDimsAndData(int numDimsArg, const cowListInt& dimsArg, char* dataArg,
        omuPrimNumber::DataTypeEnm typeArg);

    // Method used by Slice, Repeat and Concat
    omuPrimArray* SpecialSlice(int loArg, int newLen) const;

public:

    // Messaging/Database interface
    omuPrimArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid; // 136
};

#endif  // #ifdef omuPrimArray_h