/* -*- mode: c++ -*- */
#ifndef dgbKLeafIntObj_h
#define dgbKLeafIntObj_h

// Begin Local Includes
#include <omuInterfaceObj.h>
#include <cowListString.h>
#include <omiSingleton.h>

// SECTION: Forward Declarations
class omuPrimitive;
class expLeaf;

// SECTION: Class definition

class dgbKLeafIntObj : public omuInterfaceObj
{
public:
    ~dgbKLeafIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const = 0;

    static dgbKLeafIntObj* ProcessLeafArg(omuArguments& args);

    // Access
    expLeaf* BaseLeaf() const { return  baseLeaf; }

    // Leaf validation method
    virtual bool ValidateLeaf() const;

    //FJAR
    static void RegisterLeafIntObjType(const char* typeName);

    virtual QString FullRepr() const;

    class LeafTypeList : public omiSingleton<LeafTypeList> {
        friend class omiSingleton<LeafTypeList>;
        friend class dgbKLeafIntObj;
        LeafTypeList() {}
        cowListString list;
    };

    omuPrimitive* Type();

protected:
    dgbKLeafIntObj();
    dgbKLeafIntObj(const dgbKLeafIntObj& copy);
    expLeaf* baseLeaf; // 584, 73

};

#endif  // #ifdef dgbKLeafIntObj_h
