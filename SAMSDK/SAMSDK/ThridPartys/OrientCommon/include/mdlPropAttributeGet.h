/*   -*- mode: c++ -*-   */
#ifndef mdlPropAtrributeGet_h
#define mdlPropAtrributeGet_h


// Includes

// Begin local includes

#include <mdlPropagatingAttribute.h>

class omuArguments;
class omuPrimTuple;

// Template functions to read propagating attributes
// These are really template functions disguised of template classes
// for cross-compiler compatibility


// Type is a "basic" type, including cow_String, lists of ints, etc
template <class Type> struct mdlPropAttributeGet {
    static void Get(omuArguments &args, mdlPropAttr<Type> &a, 
		    const char* attName, bool beingCreated,
		    bool supportNone=false);
};

template <class Type> struct mdlPropAttributeGetFromTuple {
    static void Get(omuPrimTuple &args, mdlPropAttr<Type> &a,
		    bool beingCreated, bool supportNone=false);
};

// Type is an enum, represented by a Symbolic Constant (omuPrimEnum)
template <class Type> struct mdlPropEnumGet {
    static void Get(omuArguments &args, mdlPropAttr<Type> &a, 
		    const char* attName, bool beingCreated);
};

template <class Type> struct mdlPropEnumGetFromTuple {
    static void Get(omuPrimTuple &args, mdlPropAttr<Type> &a,
		    bool beingCreated);
};

#endif 
