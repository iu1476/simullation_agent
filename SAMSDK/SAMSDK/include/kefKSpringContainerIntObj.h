/* -*- mode: c++ -*- */
#ifndef kefKSpringContainerIntObj_h
#define kefKSpringContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
// Name: kefKSpringContainerIntObj.h
// Description: Inertia container interface object class.

// Includes
// Begin Local Includes
#include <kutEOContainerIntObj.h>
#include <kefCSpringContainer.h>
#include <kefKSpringShortcut.h>
#include <ftrPrimaryObjShortcut.h>

// Forward declarations

// Class definition
KUTEO_CONTAINER_INT_OBJ_DECL(kefCSpringContainer, kefKSpringContainerIntObjImpl)

class kefKSpringContainerIntObj : public kefKSpringContainerIntObjImpl
{
public:
    kefKSpringContainerIntObj(const kefKSpringContainerInEngFtrShortcut& sc, const ftrPrimaryObjShortcut& poS);
    virtual ~kefKSpringContainerIntObj() { ; }

    virtual omuPrimitive* Copy() const;
    int Remove(const QString&);
    virtual omuPrimitive* GetIntObj(const QString&) const;

private:
    ftrPrimaryObjShortcut poShortcut;
};

class kefKAllSpringContainerIntObj : public omuDictIntObjStrABC
{
public:
    // Constructors, Destructor
    kefKAllSpringContainerIntObj(const kefKAllSpringContainerInEngFtrShortcut& sc, const ftrPrimaryObjShortcut&);
    ~kefKAllSpringContainerIntObj();

    static const char* TypeName();    // used for dynamic typing.

    // Mapping (dictionary) Interface
    int Length() const;     // Get the length of the map

    // To support queries
    virtual cowListString Keys() const;
    virtual omuPrimitive* Summary() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    omuPrimitive* Subscript(const QString& key) const;  // i.e dictionary['key']

    // Not allowed.....
    int Assign(const QString& key, omuPrimitive* value)
    {
        return 0;
    }

    int Remove(const QString& key) { return 0; } // not allowed

    omuPrimitive* ChangeKey(const QString& oldName, const QString& newName)
    {
        return 0;
    } // Not Allowed

    // Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

private:
    const kefCSpring* GetSpring(const QString& name) const;
    cowListString GetSpringNames(const ftrPrimaryObject* po, QString instName = QString()) const;
    omuPrimitive* GetSpringIntObj(const ftrPrimaryObject* po, const QString& name) const;

    // Owner Identifiers
    ftrPrimaryObjShortcut accessor; // owner part or assembly object
    basShortcut<kefCSpringContainer> shortcut;
    int _instId;
};
#endif  // #ifdef kefKSpringContainerIntObj_h