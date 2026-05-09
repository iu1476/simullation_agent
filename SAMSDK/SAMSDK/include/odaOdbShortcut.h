/*   -*- mode: c++ -*-   */
#ifndef odaOdbShortcut_h
#define odaOdbShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaOdbShortcut.h
//
// Description:  short cut to the odbOdb instance.
//

// Begin Local Includes
#include <odaShortcut.h>
#include <odbOdb.h>
#include <cowMapInt2String.h>

//
// Define odaOdbShortcutBase
// The real odaOdbShortcut is defined after odaOdbShortcutImpl
//
odaSHORTCUT_DECL(odbOdb, odaOdbShortcutBase)

//
// This is the terminal shortcut.
//
class odaOdbShortcutImpl : public odaShortcutImpl<odbOdb>
{
public:
    odaOdbShortcutImpl(odbOdb& o, odaShortcut::rootEnm rt);

    odaOdbShortcutImpl(const odaOdbShortcutImpl& copy)
        : odaShortcutImpl<odbOdb>(copy),
        rootType(copy.rootType), name(copy.name),
        meshInstMap(copy.meshInstMap) {};

    virtual ~odaOdbShortcutImpl();

    // Specialized implementation of OdbShortcut
    virtual odaShortcut OdbShortcut() const;

    virtual odbOdb& Get() const;
    virtual odbOdb& GetOdb() const;

    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the odaShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the odaShortcut for description
    virtual QString Path() const;

    // map instance name from mesh index
    QString InstanceName(int meshIndex);

private:
    QString name; // 32
    odaShortcut::rootEnm rootType; // 48, 12

    void CreateMeshInstMap();
    cowMapInt2String meshInstMap;
};

//
// Declare the odaOdbShortcut
//
class odaOdbShortcut : public odaOdbShortcutBase
{
public:
    odaOdbShortcut(const odaOdbShortcutImpl& implSC)
        : odaShortcutABC<odbOdb>(implSC) {}

    odaOdbShortcut(const odaOdbShortcut& sc)
        : odaShortcutABC<odbOdb>(sc) {}

    QString InstanceName(int meshIndex)
    {
        return ((odaOdbShortcutImpl&)impl.ConstGet()).InstanceName(meshIndex);
    }
};


#endif