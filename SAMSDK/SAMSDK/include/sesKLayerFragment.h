/* -*- mode: c++ -*- */
#ifndef sesKLayerFragment_h
#define sesKLayerFragment_h

//
// Begin Local Includes
//
#include <omuFragment.h>
#include <sesKLayerIntObj.h>
#include <sesCCanvasEnums.h>
//
class sesKLayerIntObj;

// Class definition
//

class sesKLayerFragment : public omuFragment<sesKLayerIntObj>
{
public:
    virtual ~sesKLayerFragment();

    //
    // Set the id of the viewport.
    //
    void SetViewportID(int _id);
    void SetLayerName(const QString& name) { layerName = name; }

    virtual const omuShortcut& BaseShortcut() const { return lsc; }

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // interface used to extend the displayable objects in the
    // setObjectToDisplay  interface to the layer.
    //
    // The base class implementation of these methods raise an
    // attribute error. to indicate that these methods are not
    // implemented on all of the fragments.
    // 
    // If a derived fragment needs to extend these methods to support
    // an additional displayable object, however if the fragment does
    // not add an additional displayable object, then it should not
    // implement these interfaces.
    //
    virtual void UnsetCurrentDisplayedObj() const;
    virtual void SetObjectToDisplay(omuArguments& args) const;
    // raises a type error exception if the type of the argument is
    // not correct.

    virtual bool SetPrimaryObjectPath() const;
    virtual bool SetViewportOptions() const;

    // method to extend keywords for setValues method of the layer
    virtual void SetValuesFromArgs(omuArguments& args);

    // method to extend keywords for setColor method of the layer
    virtual void SetColorFromArgs(omuArguments& args);
    virtual void ClearColorFromArgs(omuArguments& args);


    virtual omuPrimitive* GetObjectToDisplay() const;

    virtual void ResetDisplayMode(sesCDisplayModeEnm mode);

    virtual void SynchLayers(sesCSynchTypeEnm typeEnm);

protected:
    // Constructors, Destructor
    sesKLayerFragment() : id(0) {}

    int id; // 584, 146
    QString layerName; // 592, 74; 600, 75 empty string means default layer

private:
    omuShortcut lsc; // 608 used for Path only
};



#endif  // #ifdef sesKLayerFragment_h
