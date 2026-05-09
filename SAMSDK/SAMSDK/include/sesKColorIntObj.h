/* -*- mode: c++ -*- */
#ifndef sesKColorIntObj_h
#define sesKColorIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// Forward declarations 
//
class omuPrimitive;

//
// Class definition
//

class sesKColorIntObj : public  omuInterfaceObj
{
public:
    sesKColorIntObj(const QString& name);
    sesKColorIntObj(const sesKColorIntObj& copy);
    ~sesKColorIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //////////////////////////////////////////////////////////////
    // Method functions
    omuPrimitive* SetByRGB(omuArguments& args);

    //////////////////////////////////////////////////////////////
    // Retrieval Functions
    omuPrimitive* GetName();
    omuPrimitive* GetRGB();

    virtual omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    // Utility for argument processing and validation.
    static void ProcessColorArg(
        omuArguments& args,
        QString& retVal,
        const QString& keyword
    );

    static void ProcessColorArg(
        omuArguments& args,
        int& retVal,
        const QString& keyword,
        bool ignoreDef = false
    );

private:
    QString  name;
};

#endif  // #ifdef sesKColorIntObj_h