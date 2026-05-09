#ifndef ddbFieldStep_h
#define ddbFieldStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: resFieldStep.h
//
// Description:
//
// Includes

// Begin local includes
#include <ddbFieldDescription.h>
#include <ddbFieldDescriptionContainer.h>
#include <resFieldStepShortcut.h>

#include <cowCOW.h>

// Forward declarations
class ddbElementClass;
class ddbPartInstance;
class ddbSet;
class ddbAssembly;

// Class definition

class ddbFieldStep
{
public:

    ddbFieldStep(const resFieldStepShortcut&);
    ddbFieldStep();

    int numberField() const;
    ddbFieldDescription Field(
        int, resDataTypeEnm, resOutputPositionEnm, int, 
	const ddbElementClass&, const ddbPartInstance&, const ddbSet&, 
	const QString&, const QString&, 
	const cowListString&, const resComponentMap&,
	const ddbFieldDescription&, resInvariant, int, int width=0);
    ddbFieldDescription Field(
        int, resDataTypeEnm, resOutputPositionEnm, int, 
	const ddbElementClass&, const ddbAssembly&, const ddbSet&, 
	const QString&, const QString&, 
	const cowListString&,  const resComponentMap&,
	const ddbFieldDescription&, resInvariant, int, int width=0);
    ddbFieldDescription field(int) const;
    ddbFieldDescription field(
        resDataTypeEnm, resOutputPositionEnm, int, const ddbElementClass&,
	const ddbPartInstance&, const ddbSet&, const QString&) const;
    ddbFieldDescription field(
        resDataTypeEnm, resOutputPositionEnm, int, const ddbElementClass&,
	const ddbAssembly&, const ddbSet&, const QString&) const;
    ddbFieldDescriptionContainer field() const;

    resFieldStepShortcut Shortcut() const { return shortcut; }
private:
    resFieldStepShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbFieldStep);

#endif 
