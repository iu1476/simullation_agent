/* -*- mode: c++ -*- */
#ifndef omuPrimUtils_h
#define omuPrimUtils_h

//
// Begin Local Includes
//
#include <cowList.h>
#include <cowMap.h>
#include <QString>
#include <omuPrimitive.h>
#include <omuPrimList.h>
#include <omuPrimString.h>
#include <omuArguments.h>
#include <omuPrimNumber.h>
#include <omuPrimIntDictionary.h>
#include <omuPrimStrDictionary.h>
#include <omuPrimTuple.h>
#include <cow2DArray.h>
#include <omnFixedString.h>
//
// Some primitive types.
//
inline void omuGet(omuPrimTuple &args,int &i)
{
    args.Get(i);
}

inline void omuGet(omuPrimTuple &args,uint &i)
{
    int &j = (int &)i;
    args.Get(j);
}

inline void omuGet(omuPrimTuple &args,double &d)
{
    args.Get(d);
}

inline void omuGet(omuPrimTuple &args, QString& s)
{
    args.Get(s);
}

inline void omuGet(omuPrimTuple &args, omuPrimEnumBase& e)
{
    args.Get(e);
}

inline omuPrimitive* omuReturnPrim(int i)
{
    return new omuPrimNumber(i);
}

inline omuPrimitive* omuReturnPrim(uint i)
{
    return new omuPrimNumber((int)i);
}

inline omuPrimitive* omuReturnPrim(double d)
{
    return new omuPrimNumber(d);
}

inline omuPrimitive* omuReturnPrim(const QString& s)
{
    return new omuPrimString(s);
}

inline omuPrimitive* omuReturnPrim(const omuPrimEnumBase& e)
{
    return e.Copy();
}

//
// Generic Put template
//
template <class Arg>
inline 
void omuPut(omuPrimTuple &args,const Arg &a)
{
    args.Put(omuReturnPrim(a));
}

//
// cowList templates. 
//
template <class Arg>
omuPrimitive* omuReturnPrim(const cowList<Arg> &a);

template <class Arg>
void omuGet(omuPrimTuple &args, cowList<Arg> &a);

//
// cow_Map<QString,...> to omuPrimStrDictionary templates. 
//
template <class Value>
omuPrimitive* omuReturnPrim(const cowMap<QString,Value> &a);

template <class Value>
void omuGet(omuPrimTuple &args, cowMap<QString,Value> &a);

//
// cow_Map<int,...> to omuPrimIntDictionary templates. 
//
template <class Value>
omuPrimitive* omuReturnPrim(const cowMap<int,Value> &a);

template <class Value>
void omuGet(omuPrimTuple &args, cowMap<int,Value> &a);

//
// cow_2DArray to omuPrimTuple of omu_PrimTuples
//
template <class Value>
omuPrimitive* omuReturnPrim(const cow2DArray<Value> &a);

template <class Value>
void omuGet(omuPrimTuple &args, cow2DArray<Value> &a);

template <class Value>
void omuGetIrregular(omuPrimTuple &args, cow2DArray<Value> &a);

//
// The overloads of omuGet above all extract arguments in sequential order.
//
// The following templates are used to extract an argument by name.
//
template <class Arg>
void omuGet(omuArguments& args, cow2DArray<Arg>& a, const QString& name);

template <class Arg>
void omuGetIrregular( omuArguments& args, cow2DArray<Arg>& a, const QString& name);

template <class Arg>
void omuGet(omuArguments& args, cowList<Arg>& a, const QString& name);

#endif  // #ifdef omu_primUtils_h
