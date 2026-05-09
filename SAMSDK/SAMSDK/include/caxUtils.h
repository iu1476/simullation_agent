/* -*- mode: c++ -*- */
#ifndef caxUtils_h
#define caxUtils_h

// Begin local includes
#include <caxEnum.h>
#include <caxPoint.h>
#include <caxStruct.h>


// End local includes

// to override the following
#define CAX_PRINT(arg) ;

// if you need to print function calls, uncomment the following
// comment it back before you check the code in.
// #define CAX_PRINT(arg) \
// if (caxGetDebugFlag() ==  caxPRINT) \
//    cout<<arg<<endl; 

extern "C"
{

    /// Boolean to Int (true becomes 1)
    int caxBoolToInt(bool tf);

    /// Create integer array for the given number 
    caxIntArray caxCreateIntArray(int numValues);

    /// Create array of doubles for the given number 
    caxDoubleArray caxCreateDoubleArray(int numValues);

    /// Create array of void pointers for the given number 
    caxVoidArray caxCreateVoidArray(int numValues);

    /// Create array of points for the given number 
    caxPointArray caxCreatePointArray(int numValues);

    /// Create an empty entity list of the given size
    caxENTITY_LIST caxCreateEntityList(int numValues);  

    /// Convert the integer output of cax function to appropriate boolean value
    /// 0 becomes true
    bool caxConvertStatus(int caxStatus);

    /// Convert the integer output of cax function to appropriate boolean value
    /// true becomes 0
    int caxConvertStatusToInt(bool boolStatus);

    /// Get the current debug flag 
    caxDebugType caxGetDebugFlag();

    /// Int to Boolean
    bool caxIntToBool( int tf);

    /// Checks if the integer output of cax function is an error
    bool caxIsError(int errorCode);

    /// Checks if the given reals values with given tolerance
    bool caxRealEqual( double x1, double x2, double tol = 1E-8);

    /// Set the debug flag
    int caxSetDebugFlag(
	char *debugFlagEnum); ///< pass string with enum value

    /// Get linear tolerance
    double caxUtil_Get_LinTol();

    /// Get maximum tolerance
    double caxUtil_Get_MaxTol();

    /// Get angular tolerance
    double caxUtil_Get_AngTol();

    /// Get square of linear tolerance
    double caxUtil_Get_LinTolSq();

    /// Get curve tolerance
    double caxUtil_Get_CrvTol();

    /// Get fit tolerance
    double caxUtil_Get_FitTol();

    int caxIsInList(void* test, caxENTITY_LIST* list);

    // compare persIds, return 1 if equal
    int caxIsEqualPersId(caxPersId in1, caxPersId in2);

    // create persid from its components
    caxPersId caxCreatePersId(int entid, int feat_id);

    // convert old -style persids to new -style
    caxPersId caxConvertOldStylePersId(int old_style);
   
    /// Convert void pointer to caxENTITY
    caxENTITY CaxEntity(void * ent);

    /// Convert void pointer to caxEDGE
    caxEDGE CaxEdge(void* ent);

    /// Convert caxENTITY to caxEDGE
    caxEDGE CaxEdgeFromEntity(caxENTITY caxent);

    /// Convert void pointer to caxCOEDGE
    caxCOEDGE CaxCoedge(void* ent);

    /// Convert caxENTITY to caxCOEDGE
    caxCOEDGE CaxCoedgeFromEntity(caxENTITY caxent);

    /// Convert void pointer to caxVERTEX
    caxVERTEX CaxVertex(void* ent);

    /// Convert caxENTITY to caxVERTEX
    caxVERTEX CaxVertexFromEntity(caxENTITY caxent);

    /// Convert void pointer to caxFACE
    caxFACE CaxFace(void* ent);

    /// Convert caxENTITY to caxFACE
    caxFACE CaxFaceFromEntity(caxENTITY caxent);

    /// Convert void pointer to caxCELL
    caxCELL CaxCell(void* ent);

    /// Convert caxENTITY to caxCELL
    caxCELL CaxCellFromEntity(caxENTITY caxent);

    /// Convert void pointer to caxBODY
    caxBODY CaxBody(void* ent);

    /// Convert caxENTITY to caxBODY
    caxBODY CaxBodyFromEntity(caxENTITY caxent);

    /// Are points coincident
    bool caxUtil_CoincidentPoints(caxPoint p1, caxPoint p2);

};   
#endif // caxUtils_h
