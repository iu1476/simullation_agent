/* -*- mode: c++ -*- */
#ifndef qreKCoordsProc_h
#define qreKCoordsProc_h
// File Name: qreKCoordsProc.h
// 
// Description:
//
//

//
// Begin Local Includes
//
#include <qreKQueryProc.h>

//
// Constants
//
class gdyEditor;

class modCErrorStep;
class pslBasicPickStep;
class gdyHitRecord;
class gslPoint;
class bmgMeshEditor;

//
// Class definition
//

class qreKCoordsProc : public qreKQueryProc
{
public:

    // Constructors, Destructor
    qreKCoordsProc();
    ~qreKCoordsProc();

protected:

    virtual void InstallHook(const omuPrimitive*);
    virtual void StepTerminatedHook(const modCStep&);
	virtual void StepValueChanged(const  modCStep&);

private:
	void DisplayError(const QString& err_string);
	void CreatePickStep();
	void DisplayCoordinates(const QString& pttype, uint pointID, const gslPoint& point);
	bmgMeshEditor* GetMeshEditor() const;
	void HighlightNode(int nodeId,int instanceId);
private:
	pslBasicPickStep* _dotStep;  // 1872, 234
	pslBasicPickStep* _nodeLabelStep;
    modCErrorStep*    _errorStep; // 1888, 236

	cowListInt m_selectedInstIds;
	QStringList m_selectedInstNames;
};


#endif  // #ifdef qreKCoordsProc_h