/* -*- mode: c++ -*- */
#ifndef visKLayerFragment_h
#define visKLayerFragment_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <sesKLayerFragment.h>
#include <sesCCanvasEnums.h>
#include <omuVarrayPtr.h>
//
// SECTION: Forward declarations 
//
class odaOdbIntObj;
class visKScene;

//
// SECTION: Class definition
//

class visKLayerFragment : public sesKLayerFragment
{
public:
    visKLayerFragment();
    visKLayerFragment(const visKLayerFragment&);
    ~visKLayerFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    // Methods
    omuPrimitive* GetNodalCoordsFromLabels(omuArguments& args);

    //////////////////////////////////////////////////////////////
    // Methods
    virtual void SetObjectToDisplay(omuArguments& args) const;
    virtual omuPrimitive* GetObjectToDisplay() const;
    virtual void SetValuesFromArgs(omuArguments& args);
    virtual bool SetPrimaryObjectPath() const;
    virtual bool SetViewportOptions() const;

    virtual void SynchLayers(sesCSynchTypeEnm typeEnm);

    //////////////////////////////////////////////////////////////
    // Members
    omuPrimitive* OdbDisplay();

    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;

private:
    bool SetModelObject(omuVarrayPtr&, visKScene*);
    void SetOdbObject(const odaOdbIntObj*, visKScene*, bool append) const;
};

#endif  // #ifdef visKLayerFragment_h
