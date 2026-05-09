/* -*- mode: c++ -*- */
#ifndef qreKElementProc_h
#define qreKElementProc_h
// File Name: qreKElementProc.h
// 
// Description:
//
//

//
// Begin Local Includes
//
#include <qreKQueryProc.h>
#include <omiBlkBitVect.h>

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

class qreKElementProc : public qreKQueryProc
{
public:

    // Constructors, Destructor
    qreKElementProc();
    ~qreKElementProc();

protected:

    virtual void InstallHook(const omuPrimitive*);
    virtual void StepTerminatedHook(const modCStep&);
	virtual void StepValueChanged(const  modCStep&);

private:
	void DisplayError(const QString& err_string);
	void CreatePickStep();
	void DisplayPartElements(const QString& pttype, const QString& e_type, uint elementID, const QStringList& labels, const QString& sectionData);
	void DisplayAssemblyElements(const QString& pttype, uint elementID, const QStringList& labels, const QString& instanceName, const QString& sectionData);
	bmgMeshEditor* GetMeshEditor() const;
	void HighlightElement(int elemId, int instanceId);

private:
	pslBasicPickStep* _dotStep;  // 1872, 234
	pslBasicPickStep* _elemLabelStep;
    modCErrorStep*    _errorStep; // 1888, 236

	cowListInt m_selectedInstIds;
	QStringList m_selectedInstNames;


};


#endif  // #ifdef qreKElementProc_h