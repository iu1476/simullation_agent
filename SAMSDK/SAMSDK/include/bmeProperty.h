/*   -*- mode: c++ -*-   */
#ifndef bmeProperty_h
#define bmeProperty_h

///////////////////////////////////////////////////////////////////////////////
//
// Classes: bmeProperty, bmePropertyArray, bmePropertyArrayMap
//
// Description: Holds index of attribute assignment for each element


// Includes

// Begin local includes
#include <cowListInt.h>
#include <cowMap.h>
/*todo
#include <pntPrettyPrint.h>
*/
#include <cowList.h>

// Forward declarations

// Class definition

class bmeProperty
{

public:
    bmeProperty();
    bool operator==(const bmeProperty&) const;
    bool operator<(const bmeProperty& p) const;

    int elemNum;
    int section;
    int elemCtrl;
    int beamOri;
    int matOri;
    int rebarOri;

    static inline int defaultValue();
    static int CompareProperty(const void*, const void*);

};

inline int bmeProperty::defaultValue() { return -1; }

COWLIST_DECL(bmeProperty, bmePropertyArray);
COWMAP_ITER_DECL(int, bmePropertyArray, bmeMapPropertyArrayImpl);

// The following declaration is for an additional cow list since we chose
// to use the cowKeys and cowValues methods in a class template rather then
// as function templates.
COWLIST_DECL(bmePropertyArray, bmePropertyArrayLST);

class bmeMapPropertyArray : public bmeMapPropertyArrayImpl
{
public:
    bmeMapPropertyArray();

    cowListInt ElementIds(int key) const;
    int SectionIndex(int key) const;
    int ElemCtrlIndex(int key) const;
    int BeamOriIndex(int key) const;
    int MatOriIndex(int key) const;
    int RebarOriIndex(int key) const;
};

/* todo
pntPrettyPrint& operator<<(pntPrettyPrint &pp,
                           const bmeProperty& p);

pntPrettyPrint& operator<<(pntPrettyPrint &pp,
                           const bmePropertyArray& p);

pntPrettyPrint& operator<<(pntPrettyPrint &pp,
                           const bmeMapPropertyArray& p);
*/

#endif /* bmeProperty_h */
