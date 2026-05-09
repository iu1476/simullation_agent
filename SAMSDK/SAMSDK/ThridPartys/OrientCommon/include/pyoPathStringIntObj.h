/* -*- mode: c++ -*- */
#ifndef pyoPathStringIntObj_h
#define pyoPathStringIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <omuPathString.h>

//
// Forward declarations 
//
class omuPrimitive;

//
// Class definition
//

class pyoPathStringIntObj : public  omuInterfaceObj
{
public:
    // Constructors, Destructor

    pyoPathStringIntObj(const QString& path);
    ~pyoPathStringIntObj();

    static const char* TypeName();    // used for dynamic typing.


    //////////////////////////////////////////////////////////////
    // Members
    omuPrimitive* asList() const;
    omuPrimitive* asDottedList() const;
    omuPrimitive* asString() const;
    omuPrimitive* asDottedString() const;
    omuPrimitive* inObjectModel() const;

    QString AsString(int) const;
    QString AsRepr() const;

    //  virtual copy
    virtual omuPrimitive* Copy() const;

private:
    omuPathString pathString;

};

#endif  // #ifdef pyoPathStringIntObj_h