/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pxyKToolsetClient.h
// 

#ifndef pxyKToolsetClient_h
#define pxyKToolsetClient_h

// Begin local includes

// Forward Declarations
class  QString;
class  odiKModel;
class  omuPrimitive;
class  omuArguments;

///////////////////////

// NOTE:  The parent class is only present to make it easier to have
//        both pxy and xyp around at the same time.  It should (and
//        can safely be) deleted when the transition is complete.
class pxyKToolsetClient  
{
public:
    pxyKToolsetClient();
    virtual ~pxyKToolsetClient();

    // These methods must be implemented by the Module 

    // Return the model associated with the viewport.
    virtual odiKModel *GetModel( const int vpId );

    // This method is called when an xy plot is activated in the viewport.
    // The intent is to allow the client to cleanup any unneeded state for
    // the previous primary object.
    virtual void ActivatePlot( const int vpId );

    // This method is called when the specified file is closed.
    // The intent is to allow the client to cleanup any unneeded state
    // for the specified file (e.g. temporary curves).
    virtual void  CleanupFromFile   ( const QString &fileName );
    virtual void  RespondToUpdateOdb( const QString &fileName );

    virtual omuPrimitive *ReadCurveDataFromUserData(const QString &, omuArguments &);
    virtual omuPrimitive *ReadCurveDataFromPath(omuArguments &, bool);
    virtual omuPrimitive *ReadCurveDataFromThickness(omuArguments &, bool);
    virtual omuPrimitive *ReadCurveDataFromField(omuArguments &, bool);

    virtual bool updateComplexDefaults(int &numericForm, float &complexAngle);
};

#endif  // #ifdef pxyKToolsetClient_h
