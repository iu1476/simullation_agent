/* -*- mode: c++ -*- */
#ifndef omuPrimNumber_h
#define omuPrimNumber_h

//
// Begin Local Includes
//
#include <omuPrimitive.h>
#include <omuPrimEnum.h>
//
// Forward Declarations
//

//
// Class definition
//


class omuPrimNumber : public omuPrimitive
{
  public:
    enum DataTypeEnm
    {
        SCHAR,SHORT,INT,FLOAT,DOUBLE,UINT
    };
    // Constructors, Destructor
    omuPrimNumber(bool i)      :   omuPrimitive('i'),  dataType(INT),      uvalue(0),  value((double)i)    { }
    omuPrimNumber(qint8 i)     :   omuPrimitive('i'),  dataType(SCHAR),    uvalue(0),  value((double)i)    { }
    omuPrimNumber(short i)     :   omuPrimitive('i'),  dataType(SHORT),    uvalue(0),  value((double)i)    { }
    omuPrimNumber(int i)       :   omuPrimitive('i'),  dataType(INT),      uvalue(0),  value((double)i)    { }
    omuPrimNumber(uint i)      :   omuPrimitive('i'),  dataType(UINT),     value(0),   uvalue(i)           { }
    omuPrimNumber(double f)    :   omuPrimitive('f'),  dataType(DOUBLE),   uvalue(0),  value(f)            { }
    omuPrimNumber(float f)     :   omuPrimitive('f'),  dataType(FLOAT),    uvalue(0),  value(f)            { }
    virtual ~omuPrimNumber();

    //
    // From the base class
    //
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.
    //
    // Class interface.
    //
    qint8  AsSchar() const  {return (qint8)value;};
    short  AsShort() const  {return (short)value;};
    int  AsInt() const  {return (int)value;};
    uint AsUint() const  {return uvalue;};
    double AsDouble() const {return value;};
    float AsFloat() const {return (float)value;};
    DataTypeEnm DataType() const {return dataType;}

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor *);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    double value;
    uint uvalue;
    DataTypeEnm dataType;

public:

    // Messaging/Database interface
    omuPrimNumber(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

typedef omuPrimEnum<omuPrimNumber::DataTypeEnm, 1> omuPrimNumberDataTypeSymConst;

#endif  // #ifdef omu_PrimNumber_h
