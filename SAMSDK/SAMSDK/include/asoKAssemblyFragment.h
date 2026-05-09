/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoKAssemblyFragment.h
// 
//
/// Base class for all fragments that want to append methods to the assembly 
/// object



#ifndef asoKAssemblyFragment_h
#define asoKAssemblyFragment_h


//
// Begin Local Includes
//
#include <QString>
#include <asoKAssemblyShortcut.h>
#include <asoKAssemblyIntObj.h>
#include <omuFragment.h>

class omuArguments;
class asoKAssemblyIntObj;

//
// Class definition
//

class asoKAssemblyFragment : public omuFragment<asoKAssemblyIntObj>
{
public:
	asoKAssemblyFragment();

	virtual ~asoKAssemblyFragment();


	virtual omuPrimitive* Copy() const;

	asoKAssembly* GetAssembly() { return m_assy; }
	const asoKAssembly* ConstGetAssembly()const { return m_assy; }

	void SetShortcut(const ftrPrimaryObjShortcut& sc) { poShortcut = sc; }

	ftrPrimaryObjShortcut AssemblyShortcut() const { return poShortcut; }
	const omuShortcut &BaseShortcut() const { return poShortcut; }
	basNewModel* Model() { return _model; }

	omuPrimitive * CallMethod(const char *path,
		const char *methodName,
		omuArguments &args)const;
protected:

	ftrPrimaryObjShortcut poShortcut;
	asoKAssembly* m_assy;
	basNewModel* _model;

};



#endif  // #ifdef asoKAssemblyFragment_h