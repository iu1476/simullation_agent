///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKXYToolsetClient.h
// 
// Description:
//

#ifndef visKXYToolsetClient_h
#define visKXYToolsetClient_h

//
// Begin Local Includes
//
#include <pxyKToolsetClient.h>

//
// SECTION: Class definition
//
class visKXYToolsetClient : public pxyKToolsetClient
{
public:
    visKXYToolsetClient();
    ~visKXYToolsetClient();

    // Methods for the Toolset
    const odiKModel *ConstModel( const int vp );
    
    void ActivatePlot( const int vpId );

    void CleanupFromFile( const QString &odbFileName );
    void RespondToUpdateOdb( const QString &odbFileName );

    omuPrimitive *ReadCurveDataFromUserData(const QString &name, omuArguments &args);
    omuPrimitive *ReadCurveDataFromPath(omuArguments &args, bool isTemp);
    omuPrimitive *ReadCurveDataFromThickness(omuArguments &args, bool isTemp);
    omuPrimitive *ReadCurveDataFromField(omuArguments &args, bool isTemp);

    bool updateComplexDefaults(int &numericForm, float &complexAngle);

private:
};

#endif  // #ifdef visKXYToolsetClient_h
