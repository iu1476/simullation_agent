/* -*- mode: c++ -*- */
#ifndef sesKLayerIntObj_h
#define sesKLayerIntObj_h


//
// Begin Local Includes
//
#include <omuExtendableIntObj.h>
//
// Forward Declarations
//
class omuPrimNone;
class omuPrimType;
class omuPrimTuple;

//
// Class definition
//

class sesKLayerIntObj : public omuExtendableIntObj<sesKLayerIntObj>
{
public:
    // Constructors, Destructor

    sesKLayerIntObj(const omuShortcut& bsc, int vid, const QString& layerName = "")
        :   omuExtendableIntObj<sesKLayerIntObj>(bsc),
            name(layerName), vpid(vid) 
    {

    }


    ~sesKLayerIntObj();

    int GetID() const { return vpid; }
    QString GetName() const { return name; }


    /// This function will pull arguments from a argument list
    /// (the caller must Call begin and End) and set the attributes
    /// for the object to display and the type to display. This is
    /// designed to be called to support the viewport interface where 
    /// part of the viewport interface is the layer members.
    bool SetValuesFromArgs(omuArguments&);

    void SetColorFromArgs(omuArguments&) const;
    void ClearColorFromArgs(omuArguments&) const;

    void SetPrimaryObjectPath() const;
    void SetViewportOptions() const;


    //////////////////////////////////////////////////////////////
    // Python Members
    omuPrimitive* GetObjectToDisplay() const;
    // GetPart() - implemented on the ptsK_LayerFragment
    // GetAssembly() - implemented on the asoK_LayerFragment
    // GetSketch() - implemented on the sktK_LayerFragment
    // GetXYplot() - implemented on the xypK_LayerFragment
    // GetODB() - implemented on the visK_LayerFragment


    //////////////////////////////////////////////////////////////
    // Python Methods
    omuPrimitive* SetValues(omuArguments&) const;
    omuPrimitive* MoveBefore(omuArguments&) const;
    omuPrimitive* MoveAfter(omuArguments&) const;
    omuPrimitive* Synch(omuArguments&) const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments& args) const;

private:
    // helper function
    bool SetObjectToDisplayThroughFragments(const QString&,
        const omuPrimNone& isNone,
        const omuInterfaceObj*,
        omuPrimTuple&,
        const omuPrimType&,
        bool append);

    QString name;
    int vpid;
};

#endif  // #ifdef sesKLayerIntObj_h
