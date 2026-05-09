/* -*- mode: c++ -*- */
#ifndef mmgGFilterMethodImpl_h
#define mmgGFilterMethodImpl_h

//
// Begin System Includes
//
#include <QObject>
//
// Begin Local Includes
//
#include <modCFilterMethodImpl.h>
#include <oslGFilterContext.h>

//
// Forward Declarations
//
class SAMPromptArea;
class modCStepStateInfo;
class mdmCMouseInfo;

//
// Class definition
//

class mmgGFilterMethodImpl : public modCFilterMethodImpl
{
public:
	// Constructors, Destructor
	mmgGFilterMethodImpl(const omuPrimStrDictionary&);

	~mmgGFilterMethodImpl();

	//
	// Standard methods
	//
	virtual void Execute();
	virtual void Cancel();
	virtual void Suspend();
	virtual void Resume();

	//
	// External interface to the method implementation.
	//
	virtual void ExternalDone(const modCStepStateInfo*);
	virtual void ExternalValueChanged(const modCStepStateInfo*);
	virtual void ExternalDirectManipulation(
		const mdmCMouseInfo*
	);

	void Reset(const omuPrimStrDictionary&);

	// to be removed; also from export.xml and initialize.txt
	// static method to be called to delete the static data
	static void Finalize();

	void FilterValueChanged(const oslGFilterContext& context);

	// to be removed
	void ToolboxClose();

	// to be removed
	static void onCmdFilterBtn(QObject* w);

	static void SelectionOptionsChangedCB(const oslGFilterContext& context, void* clientData);

private:

	SAMPromptArea* promptArea; // 144, 18
	bool isSuspended; // 152
	int myNum; // 156, 39

	oslGFilterContext filterContext; // 160

	void ResetFilterContext();
	static void FilterBtnProc(void*, void*);
};

#endif // #ifdef mmgGFilterMethodImpl_h