/* -*- mode: c++ -*- */
#ifndef visKDisplayIntObj_h
#define visKDisplayIntObj_h

//
// Begin Local Includes
//
#include <odpKDisplayIntObj.h>

//
// SECTION: Forward declarations 
//
class odpCDisplayCTX;
class visKScene;

//
// SECTION: Class definition
//

class visKDisplayIntObj : public odpKDisplayIntObj
{
public:
    visKDisplayIntObj(const omuShortcut&, visKScene* scene);
    visKDisplayIntObj(const visKDisplayIntObj& copy);
    ~visKDisplayIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    ////////////////////
    // Methods on object
    omuPrimitive* SetAttributes(omuArguments& args);

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

    void SetIsLinking() { isLinking = true; }

private:
    visKScene* scene;
    bool isLinking;

    virtual const odpCDisplayCTX& DisplayCTX() const;
};

#endif  // #ifdef visKDisplayIntObj_h