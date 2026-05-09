/* -*- mode: c++ -*- */
#ifndef edtKCommandObj_h
#define edtKCommandObj_h

//
// Includes
//
// Begin local includes 
#include <gmeSymConst.h>
#include <gmeTypes.h>
#include <cowListString.h>
#include <omuSymConst.h>
#include <omuPrimTuple.h>
/* todo
#include <edtKRenumLocalProc.h>
*/
//
// Forward Declarations
//
class gdyDisplayRep;
class gdyCompositeHitSet;
class gdyHitRecord;
class bmgHitRecord;
class gcuGeomCommandObj;
class omuArguments;
class gslPoint;
class ftrPrimaryObject;
class ftrEvaluatedRep;


//
// Class definition
//

class edtKCommandObj
{

public:
    // Constructors
    // Create a command object using base name, part name is needed only if the 
    // bas type is part since we can have more than one part in the model.
    edtKCommandObj();

    ~edtKCommandObj();

    // Methods
    // Mesh editing  Methods
    void RegenerateAssembly();

	void ImportPartFile(const QString& filepath,
		const QString& suffixValue,
		const double& globalElemSize,
		const int& isQuadratic
	);

private:
    // Copy constructor with no definition
    edtKCommandObj(const edtKCommandObj&);

    // Operators
    edtKCommandObj& operator=(const edtKCommandObj&);
    bool operator==(const edtKCommandObj&) const;
    bool operator!=(const edtKCommandObj&) const;

    // Member functions

private:

    gcuGeomCommandObj* clientCmdObj;  // 0, 0

    const gdyDisplayRep* displayRep; // 8, 1
    const ftrPrimaryObject* primObj; // 16, 2
    const ftrEvaluatedRep* evalRep; // 24, 3

    // Get the client command object
    bool GetClientCmdObj();
    // Initialize temp variables
    void InitTempVar();

    // Send the command 
    void SendCommand(const QString& cmdName, omuArguments& args) const;

};


#endif  // #ifdef edtKCommandObj_h
