/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyo_TypeRegistryPtr.h
// 
// Description:
//
//     A struct to use for the elements of the Python Type Registry
//
//
#ifndef pyoTypeRegistryPtr_h
#define pyoTypeRegistryPtr_h

//
// Includes
//

//
// Begin Local Includes
//

#include <QHash>
#include <QString>
#include <omuTypeRegistryPtr.h>
#include <Python.h>


//
// Static data member initializers
//

//
// Local Declarations
// 

class pyoTypeRegistryPtr : public omuTypeRegistryPtr
{
public:
    pyoTypeRegistryPtr(const QString& typeName);

    ~pyoTypeRegistryPtr();

    QString GetTypeName() const
        { return typeObject->tp_name; }
    
    PyTypeObject *GetTypeObject() const
        { return typeObject; }
    
private:
    // The PyTypeObject below must be accessed 
    // via a pointer to conform to the Python 
    // rules for testing types. 
    // This is done by testing equality of the 
    // Type Objects using their address.
    PyTypeObject *typeObject;

    // Prototype of a type object to be copied
    // to new type objects
    static PyTypeObject Prototype;
};

#endif // pyo_TypeRegistryPtr_h
