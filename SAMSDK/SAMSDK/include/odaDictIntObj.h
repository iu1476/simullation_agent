/* -*- mode: c++ -*- */
#ifndef odaDictIntObj_h
#define odaDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <omuDictIntObjInst.h>
#include <odaShortcut.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//
template <class pyObj, class cppObj, class cppObjContainer>
class odaDictIntObj : public omuDictIntObjStrABC
{
public:
    odaDictIntObj(const odaShortcut& sc, cppObjContainer&);
    odaDictIntObj(const odaDictIntObj& copy);
    ~odaDictIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Subscript(const QString& key) const;

    int Assign(const QString& key, omuPrimitive* value);   // not allowed
    int Remove(const QString& key);	// i.e. del dictionary['key']
    // not allowed
    // Rename a key.
    omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey);

    //omuPrimList *    Values() const;
    cowListString Keys() const;
    //virtual omuPrimitive *Items() const ;
    virtual bool HasKey(const QString& key) const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual omuPrimitive* Summary() const;
    const omuShortcut& BaseShortcut() const { return shortcut; }

    // Modify command path used to trigger queries to ignore keys, items, etc
    virtual QString CommandPath(
        const QString& path,
        const QString& method,
        omuArguments& args
    ) const;

private:
    cppObjContainer& _map;
    odaShortcut shortcut;
};

#define ODA_DICTINTOBJ_DECL(PYOBJ,CPPOBJ,CPPOBJCONT,NAME)\
typedef odaDictIntObj<PYOBJ,CPPOBJ,CPPOBJCONT> NAME;

#define ODA_DICTINTOBJ_IMPL(PYOBJ,CPPOBJ,CPPOBJCONT)\
template class odaDictIntObj<PYOBJ,CPPOBJ,CPPOBJCONT>;

#endif  // #ifdef odaDictIntObj_h