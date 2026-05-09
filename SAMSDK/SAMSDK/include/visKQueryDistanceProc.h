/* -*- mode: c++ -*- */
#ifndef visKQueryDistanceProc_h
#define visKQueryDistanceProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKQueryDistanceProc.h
// 
// Description:
//
//    This class will implement a procedure for determining distances
//    between pair of nodes in the visualization module.

//
// Begin Local Includes
//
#include <visKQueryBaseProc.h>
//#include <atrString.h>

//
// Forward Declarations
//

class visKPickItemsStep;
class odiKModel;

//
// Class definition
//
class visKQueryDistanceProc: public visKQueryBaseProc
{
public:
// Constructors, Destructor
    visKQueryDistanceProc();
     ~visKQueryDistanceProc();

// Member functions
protected:
    virtual void InstallHook(const omuPrimitive  *);
    virtual void StepTerminatedHook(const modCStep &);
	void StartPickStep(int num);
	void BackupHook(const modCStep&);
	void ClearStepStk();

    void HighlightLayer( gdyCompHitType hitType,
		         const QString &layerName,
			 int partId1 = -1,
			 int meshElemId1 = -1); 
private:
    void DisplayDistanceInfo();
	void getNodeinfo(int num);

	QString VerboseDistanceInfo (
	const QString &layer1,
	const QString &partInstLabel1,
	int userNodeId1,
	const QString &layer2,
	const QString &partInstLabel2,
	int userNodeId2,
	resCoordSystemEnm coordSystem,
	const g3dVector &baseCoord1,
	const g3dVector &baseCoord2,
	bool gotDeformedInfo1,
	bool gotDeformedInfo2,
	const g3dVector &rawDefCoord1,
	const g3dVector &rawDefCoord2,
	const g3dVector &scaleDefCoord1,
	const g3dVector &scaleDefCoord2,
	const g3dVector &displacement1,
	const g3dVector &displacement2,
	const g3dVector &scaleFactors1,
	const g3dVector &scaleFactors2
       	);

	visKPickItemsStep* PickStep[2];
    visKPickItemsStep* pickNodeStep;

    int partId1, partId2;
    unsigned int nodeId1, nodeId2;
	QString layer1;

    static int userLabelKeyin;
    static int storedVPId;
    static char storedLayer[];
    static int layerPartId1;
    static unsigned int layerNodeId1;
	int nodeNumber;
	float dx, dy, dz;
};

#endif  // #ifdef visKQueryDistanceProc_h




