#ifndef omuPrimTuple_h
#define omuPrimTuple_h

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <omuPrimSequence.h>
#include <omuPrimitiveCowList.h>

#include <cowListInt.h>
#include <cowListBool.h>
#include <cowListFloat.h>
#include <cowListString.h>
#include <cowListDouble.h>

#include <cow2DArrayDouble.h>
#include <cow2DArrayString.h>
#include <cowMapString2Float.h>

class omuInterfaceObj;
class omuPrimExpr;
class omuPrimEnumBase;
class omuPrimNone;
class omuPrimType;
class omuPrimPath;
class omiComplex;
template <class T> class omuPrimDictionary;

//
// Class definition
//
class omuPrimTuple : public omuPrimSequence
{
public:
    // Constructors, Destructor
    omuPrimTuple(int size, char type = '(');
    omuPrimTuple(char type = '(');
    omuPrimTuple(omuPrimitiveCowList, char type = '(');

    // Construct from cow lists
    omuPrimTuple(const cowListInt&, char type = '(');
    omuPrimTuple(const cowListBool&, char type = '(');
    omuPrimTuple(const cowListFloat&, char type = '(');
    omuPrimTuple(const cowListString&, char type = '(');
    omuPrimTuple(const cowListEnum&, char type = '(');
    omuPrimTuple(const cowListDouble&, char type = '(');

    // Construct from C array
    omuPrimTuple(const float*, const int, char type = '(');
    omuPrimTuple(const int*, const int, char type = '(');

    // Construct from cow 2dArray
    omuPrimTuple(const cow2DArrayDouble&, char type = '(');
    omuPrimTuple(const cow2DArrayString&, char type = '(');

    // Construct from omu_MapString2Float
    omuPrimTuple(const cowMapString2Float&, char type = '(');

    // destructor
    ~omuPrimTuple();

    //
    // Primitive interface
    //
    // Virtuals from the base class.
    //
    virtual QString AsString(int depth = 0) const;
    virtual QString AsRepr() const;
    virtual bool operator==(const omuPrimitive&) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor*);
    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    //
    // Sequence interface 
    //
    int Length() const { return size; };
    const omuPrimitive* Index(int i) const;
    // Create an orphan Tuple  by slicing the tuple from
    // i to j.
    omuPrimSequence* Slice(int i, int j) const; // orphan return.
    omuPrimSequence* Repeat(int _num) const;
    omuPrimSequence* Concat(omuPrimSequence* _newSeq) const;


    //
    // Tuple interface 
    //
    virtual void Put(qint8);
    virtual void Put(short);
    virtual void Put(int);
    virtual void Put(bool);
    virtual void Put(uint);
    virtual void Put(const char*);
    virtual void Put(const QString&);
    virtual void Put(const omiComplex&);
    virtual void Put(double);
    virtual void Put(const omuPrimExpr&);
    virtual void Put(const omuPrimPath&);   // copy a path (shallow copy)
    virtual void Put(const omuPrimTuple&);  // copy a tuple (shallow copy)
    //copy a dictionary (shallow copy)
    virtual void Put(const omuPrimDictionary<int>&);
    //copy a dictionary (shallow copy)
    virtual void Put(const omuPrimDictionary<QString>&);
    virtual void Put(omuInterfaceObj*); // borrow an interface pointer
    virtual void Put(omuPrimitive*);    // adopt a primitive pointer
    virtual void Put(const omuPrimEnumBase&);
    virtual void Put(const omuPrimNone&);
    // Put for cow lists
    virtual void Put(const cowListInt&);
    virtual void Put(const cowListBool&);
    virtual void Put(const cowListFloat&);
    virtual void Put(const cowListString&);
    virtual void Put(const cowListEnum&);
    virtual void Put(const cowListDouble&);

    // Put for cow 2dArray
    //virtual void Put(const cow_2DArrayDouble&);
    //virtual void Put(const cow_2DArrayString&);

    // Put for omu_MapString2Float
    virtual void Put(const cowMapString2Float&);



    //
    // Get values by type.
    // With these simple types, the C++ compiler will do static type
    // checkin for the arguments, and choose the correct Get call
    // The Get call will then test to see if the cursor points to 
    // and object of that type if it does it will assign the reference 
    // with the value. If the it is not the correct type, it will
    // set the error flags, and NOT modify the reference.
    //
    // example call:
    // 
    //     int i = 5;   // default value for optional arguments;
    //     args.Begin();
    //     args.Get(i);
    //     args.End();
    //
    virtual void Get(bool&);
    virtual void Get(qint8&);
    virtual void Get(short&);
    virtual void Get(int&);
    virtual void Get(uint&);
    virtual void Get(double&);
    virtual void Get(QString&);
    virtual void Get(omiComplex&);
    virtual void Get(omuPrimPath&);
    virtual void Get(omuPrimTuple&);
    virtual void Get(omuPrimDictionary<int>&);
    virtual void Get(omuPrimDictionary<QString>&);
    virtual void Get(omuPrimEnumBase&);
    virtual void Get(omuPrimNone&);
    virtual void Get(cowListInt&);
    virtual void Get(cowListBool&);
    virtual void Get(cowListFloat&);
    virtual void Get(cowListString&);
    virtual void Get(cowListDouble&);
    virtual void Get(cowMapString2Float&);

    //
    // For omu_InterfaceObj the types are more dynamic, it is not practical 
    // to put all concrete types in this interface, so the get interface
    // changes slightly. The Get() returns an interface object (allowing the
    // return value to be cast to the correct type) if the object at the 
    // cursor is an interface object that inherits from the type name given.
    // Otherwise the error state is set and the default is returned.
    //
    // As a matter of convention Interface Objects that are intended to be
    // used as arguments should define a static member:
    // static const char *TypeString()
    // which returns the string for the type, freeing the clients from knowing
    // the details of the name.
    //
    // example call:
    // 
    //     const FooIntObj *fooIO;
    //     args.Begin();
    //     fooIO = (const foo *)args.Get(FooIntObj::TypeString(),0);
    //     args.End();
    //
    // (Note: C++ does not allow a Derived object to be passed as a
    //        reference to a Base object. So the same style could not
    //        be used as above in the other Gets())
    //
    virtual const omuInterfaceObj* Get(
        const char* typeName,
        const omuInterfaceObj* def
    );
    //
    // Argument parsing methods
    //
    virtual void Begin();    // begin pulling args, reset cursor (optional)  
    virtual void End(QString nestingStr = "");
    // end pulling arguments, raise exceptions.
    // the nestingStr argument used to pass a suffix to the error msg when
    //     parsing a tuple inside another. i.e. " of arg 3"

    void Optional(); // Get()s following Optional will not raise # arg errors
    bool Error();    // Returns True if there was an error in the previous
                     // set of gets. (used to implement overloading)
    bool Alternative(); // another form of overloading, allows the client to
                        // re-try the previous get.

    // Conversions

    // Convert to cow_Lists. If the types in the prim tuple are not
    // homogeneous these converstion operators will throw type errors.
    cowListBool AsListBool();
    cowListInt AsListInt();
    cowListFloat AsListFloat();
    cowListString AsListString();
    cowListDouble AsListDouble();

    cowMapString2Float AsMapString2Float();

    omuPrimitive& operator[](int i);
    const omuPrimitive& operator[](int i) const;

    void SetNestedErrorStr(const QString& str)
    {
        nestedErrorStr = str;
    }
    const QString& ConstGetNestedErrorStr() const
    {
        return nestedErrorStr;
    }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


protected:
    // arguments used when parsing args

    int size;        // 32, 8 max size of tuple
    int cursor;      // 36, 9 current position

    int reqcount;    // 40, 10 number of required arguments
    int argcount;    // 44, 11 total number of required and optional arguments
    bool isOptional; // 48 was optional called?

    // Error condition flags.
    int errorArg;    // 52, 13 There was an error in this argument (1 based)
    QString typeFound; // 56, 7; 64, 8
    QString typeExpected; // 72, 9; 80, 10

    int numGets;     // 88, 22 count on number of gets

    omuPrimitiveCowList  primVector; // 96

    // Non-persistent data, not included in WriteData/ReadData
    // Provide a context string for error messages in nested tuples
    QString  nestedErrorStr; // 136, 17; 144, 18
private:
    bool CountError(); // Returns true if there is an error in the number
                       // of arguments.
    void SetTypeError(const QString& Expected);
    void IncrementCursor();

public:
    // Messaging/Database interface
    omuPrimTuple(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid; // 152
};

#endif  // #ifdef omuPrimTuple_h
