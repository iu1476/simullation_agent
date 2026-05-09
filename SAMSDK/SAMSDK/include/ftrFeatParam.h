/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ftr_FeatParam.h
// 
//

#ifndef ftrFeatParam_h
#define ftrFeatParam_h

//
// Includes
//
#include <assert.h>

// Begin local includes

#include <QString>
#include <cowListInt.h>
#include <cowMapUint2Uint.h>
#include <bdoTypes.h>
#include <cowCOW.h>
#include <ftrConstants.h>
#include <clsUid.h>
#include <omuVarrayInt.h>
#include <omuxoObjVarray.h>
#include <omuobjectId.h>    // for omu simpleId
#include <omuAtom.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

//class ske_Sketch;
//class ftr_DatumList;
class ftrEvaluatedData;
class gdyEditor;
class ftrFeatureList;
class depGraph;
class gslMatrix;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ftrFeatParam
{
public:
    ftrParamtype type;
    QString    name;    // name to be used in command
    QString    dispName; // name to be used in GUI
    int         modifiable;


    // force access to below to be through the accessor methods, which
    // check the discriminant field (type)
private:
    int int_val;
    double real_val;
    QString string_val;

    omuPrimEnumBase enum_val;
    QString enum_str_val; //only for database purposes

    bool bool_val;

public:
    ftrFeatParam(const QString& Name,
        const QString& DisplayName,
        int Value,
        int Modif)
        : type(intval), name(Name), dispName(DisplayName), int_val(Value),
        real_val(0), enum_val(), bool_val(0), modifiable(Modif)
    { }

    ftrFeatParam(const QString& Name,
        const QString& DisplayName,
        bool Value,
        int Modif)
        : type(boolval), name(Name), dispName(DisplayName), int_val(Value),
        real_val(0), enum_val(), bool_val(Value), modifiable(Modif)
    { }

    ftrFeatParam(const QString& Name,
        const QString& DisplayName,
        double Value,
        int Modif)
        : type(doubleval), name(Name), dispName(DisplayName), real_val(Value),
        int_val(0), enum_val(), bool_val(0), modifiable(Modif)
    { }

    ftrFeatParam(const QString& Name,
        const QString& DisplayName,
        const QString& Value,
        int Modif)
        : type(stringval), name(Name), dispName(DisplayName), int_val(0),
        real_val(0), string_val(Value), bool_val(0), enum_val(), modifiable(Modif)
    { }

    ftrFeatParam(const QString& Name,
        const QString& DisplayName,
        omuPrimEnumBase Value,
        int Modif)
        : type(enumval), name(Name), dispName(DisplayName), int_val(0),
        real_val(0), bool_val(0), modifiable(Modif)
    {
        enum_val = Value;
        enum_str_val = enum_val.AsString();
    }

    ftrFeatParam(const ftrFeatParam& p) : type(p.type), name(p.name),
        dispName(p.dispName), modifiable(p.modifiable), int_val(p.int_val),
        real_val(p.real_val), string_val(p.string_val), bool_val(p.bool_val)
    {
        enum_val = p.enum_val;
        enum_str_val = enum_val.AsString();
    }

    int GetIntVal() const 
    {
        if (type == boolval)
        {
            if (bool_val)
                return 1;
            else
                return 0;
        }
        else
            assert(type == intval);

        return int_val;
    }

    bool GetBoolVal() const 
    {
        assert(type == boolval);
        return bool_val;
    }

    double GetRealVal() const 
    {
        assert(type == doubleval);
        return real_val;
    }

    QString GetStringVal() const 
    {
        assert(type == stringval);
        return string_val;
    }

    omuPrimEnumBase GetEnumVal() const 
    {
        assert(type == enumval);
        return enum_val;
    }

    void   SetIntVal(int u) 
    {
        if (type == boolval)
        {
            if (u)
            {
                bool_val = true;
                int_val = 1;
            }
            else
            {
                bool_val = false;
                int_val = 0;
            }

            return;
        }
        else
            assert(type == intval);

        int_val = u;
    }

    void   SetBoolVal(bool u) 
    {
        assert(type == boolval);
        bool_val = u;
    }

    void  SetRealVal(double r) 
    {
        assert(type == doubleval);
        real_val = r;
    }

    void  SetStringVal(QString str)
    {
        assert(type == stringval);
        string_val = str;
    }

    void SetEnumVal(omuPrimEnumBase val) 
    {
        assert(type == enumval);
        enum_val = val;
        enum_str_val = enum_val.AsString();
    }

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    ftrFeatParam(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

OMUxoOBJVARRAY_DECL(ftrFeatParam, ftrFeatParamVarray);

#endif  // #ifdef ftr_FeatParam

