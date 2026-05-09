/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyoModule.h
// 
// Description:
//      an encapsulation of a python module. It is a variant of the
//       omu_interface object
//     

#ifndef pyoModule_h
#define pyoModule_h

//
// Begin Local Includes
//

#include <omuInterfaceObj.h>
#include <QString>

#include <pyoNameSpace.h>
//
// Forward Declarations
//
typedef struct _object PyObject;
class omuPrimTuple;
class omuPrimEnumBase;
class pyoJournal;
//
// Class definition
//

class pyoModule : public omuInterfaceObj
{
public:
    // Constructors, Destructor
    enum ImportEnm { IMPORT, IMPORT_STAR, NO_IMPORT };
    pyoModule(const char* name,omuInterfaceObj::methodTable* methods, ImportEnm autoImport = NO_IMPORT);
    virtual ~pyoModule();
protected:
    //
    // Interface for adding module data to the module.
    //
    void DefineVariable(const char*, PyObject&);
    void DefineVariable(const char*, int);
    void DefineVariable(const char*, double);
    void DefineVariable(const char*, const char*);
    void DefineVariable(const char*, omuPrimTuple*);
    void DefineVariable(const char*, const omuInterfaceObj&,
        pyoJournal* journal = 0);
    void DefineConstant(const omuPrimEnumBase&);
    virtual void DefineConstants() = 0;

    // Define an ABAQUS Type
    // This method creates a TypeObject using the
    // name of the Interface Object
    void DefineType(const char* name);

    //
    // Define the an exception.
    //   The python type of an exception is a string
    //   Abaqus type is an exception. 
    //
    // The minimum amount of information necessary to register
    // and exception is a string for the python type and 
    // a type tag for the abaqus exception. The interface using
    // the ExceptionPtr is a convenience if it is possible to
    // construct a dummy exception object.

    //void DefineException(const nex_CommandException&);
    //void DefineException(const QString&, typTypeTag);

    //
    // Interface to allow the a module to import another 
    //  module
    //
    void Import(const char* module);      // import module
    void ImportStar(const char* module,   // from module import *
        pyoNameSpace::isFilterEnum isFilter = pyoNameSpace::IS_ALL);

    // from module import varName
    void ImportFrom(const char* module, const char* varName);
    // import module as varName
    void ImportAs(const char* module, const char* varName);

    void Import(const pyoModule* m) { Import(m->name.toUtf8().data()); }
    void ImportStar(const pyoModule* m) { ImportStar(m->name.toUtf8().data()); }

    // Versions of Import that allow for backward compatibility

    // Delete a variable name from the moduke
    void DeleteVar(const char* varName);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    PyObject* dict;
    PyObject* module;

private:
    const omuInterfaceObj::methodTable* methods;
    QString name;
    pyoNameSpace* nameSpace;

    // not implemented
    pyoModule(const pyoModule&);
    pyoModule& operator= (const pyoModule&);
};


#endif  // #ifdef pyo_Module_h
