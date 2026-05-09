/* -*- mode: c++ -*- */

#ifndef sesKViewportIntObj_h
#define sesKViewportIntObj_h


//
// Begin Local Includes
//
#include <omuExtendableIntObj.h>
#include <sesKViewExtensionShortcut.h>
#include <sesKShortcut.h>
#include <omuPrimNone.h>

//
// Forward Declarations
//
class sesKViewExtension;
class smgLayer;

//
// Class definition
//

class sesKViewportIntObj : public omuExtendableIntObj<sesKViewportIntObj>
{
public:
    // Constructors, Destructor

    sesKViewportIntObj(int vpid);

    ~sesKViewportIntObj();

    int GetID() const { return vpid; }
    //////////////////////////////////////////////////////////////
    // Members
    omuPrimitive* GetLayerRepos() const;

    //////////////////////////////////////////////////////////////
    // Methods
    omuPrimitive* LayerCtor(omuArguments&) const;

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;
    virtual QString FullRepr() const;

    // Query
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // overloads to support default layer
    virtual bool IsMethod(const char*) const;

    virtual omuPrimitive* CallMethod(const char* path, const char* methodName, omuArguments& args) const;

    virtual omuPrimitive* GetMember(const char* memberName) const;

    virtual cowListString MemberList() const;

    virtual cowListString MethodList() const;

    const omuShortcut& BaseShortcut() const { return viewSC; }

    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;

private:
    // helper function
    void SetObjectToDisplayThroughFragments(QString, omuPrimNone isNone, const omuInterfaceObj*) const;

    int vpid;

    sesKViewExtensionShortcut viewSC;
};

#endif  // #ifdef sesKViewportIntObj_h
