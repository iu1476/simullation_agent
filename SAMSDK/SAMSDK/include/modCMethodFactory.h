/* -*- mode: c++ -*- */
#ifndef modCMethodFactory_h
#define modCMethodFactory_h

//
// Begin Local Includes
//
#include <cowListDouble.h> 
#include <cowListInt.h> 
#include <cowListString.h> 
#include <QString>
#include <omuPrimStrDictionary.h> 

//
// Forward Declarations
//
class modCMethod;
class modCMethodReceiver;
class modCScalarMethod;
class modCClickAndDragMethod;
class modCToggleMethod;
class modCComboMethod;
class modCFilterMethod;
class modCToolsetMethod;
class modCPromptMethod;
class modCPickMethod;
class modCDialogMethod;
class modCTreeMethod;
class omuPrimTuple;
class modCButtonMethod;
class modCIconBtnMethod;
class modCPopupMenuMethod;
class modCRadioBtnMethod;

//
// Class definition
//

class modCMethodFactory
{
public:

	virtual modCScalarMethod* KeyinIntegerMethod(
		modCMethodReceiver*,
		int, int, int, bool, bool,
		const QString& widgetAlias,
		bool blank, bool emptyMb2ok = false, int numCol = 20
	) const = 0;

	virtual modCScalarMethod* KeyinPointMethod(
		modCMethodReceiver*,
		double, double, double, bool, double, double, bool, bool,
		const QString& widgetAlias,
		bool blank, bool emptyMb2ok = false, int numCol = 20
	) const = 0;

	virtual modCScalarMethod* KeyinArrayMethod(
		modCMethodReceiver*, const cowListDouble&,
		double, double, bool, bool, double fillVal, int maxSize,
		const QString& widgetAlias,
		bool blank, bool emptyMb2ok = false, int numCol = 20
	) const = 0;

	virtual modCScalarMethod* KeyinFloatMethod(
		modCMethodReceiver*,
		double, double, double, bool, bool,
		const QString& widgetAlias,
		bool blank, bool emptyMb2ok = false, int numCol = 20
	) const = 0;

	virtual modCScalarMethod* KeyinStringMethod(
		modCMethodReceiver*,
		const QString&,
		const QString& widgetAlias,
		int numCol = 20
	) const = 0;

	virtual modCClickAndDragMethod* ViewportClickAndDragMethod(
		modCMethodReceiver*
	) const = 0;

	virtual modCClickAndDragMethod* ViewManipClickAndDragMethod(
		modCMethodReceiver*
	) const = 0;

	virtual modCButtonMethod* ButtonMethod(
		const cowListString& regButtonNames,
		modCMethodReceiver*,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases,
		const cowListString& mb3ButtonNames = cowListString()
	) const = 0;

	virtual modCButtonMethod* ButtonMethod(
		const cowListString& regButtonNames,
		modCMethodReceiver*,
		const QString& prompt,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases,
		const cowListString& mb3ButtonNames = cowListString()
	) const = 0;

	virtual modCIconBtnMethod* IconBtnMethod(
		uint* pixArr,
		int numberButtons,
		modCMethodReceiver*,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases
	) const = 0;

	virtual modCPopupMenuMethod* PopupMenuMethod(
		const cowListString& choice,
		modCMethodReceiver*,
		const cowListString& aliases
	) const = 0;

	virtual modCComboMethod* ComboMethod(
		modCMethodReceiver*,
		const cowListString&,
		int choice,
		const QString& widgetAlias,
		int comboSize = 8,
		bool setComboSize = false
	) const = 0;

	virtual modCRadioBtnMethod* RadioBtnMethod(
		const cowListString& choice,
		modCMethodReceiver*,
		int _defChoice,
		const cowListString& aliases
	) const = 0;

	virtual modCDialogMethod* DialogMethod(
		const QString& _dbName,
		const omuPrimTuple& _init,
		modCMethodReceiver*
	) const = 0;

	virtual modCPickMethod* ViewportPickMethod(
		modCMethodReceiver*
	) const = 0;

	virtual modCToggleMethod* ToggleMethod(
		const cowListString& buttons,
		modCMethodReceiver*,
		const cowListInt&,
		const cowListString& aliases
	) const = 0;

	virtual modCFilterMethod* FilterMethod(
		modCMethodReceiver*,
		const omuPrimStrDictionary&
	) const = 0;

	virtual modCPromptMethod* PromptMethod(
		modCMethodReceiver*,
		const QString&,
		const QString& widgetAlias
	) const = 0;

	virtual modCToolsetMethod* ToolsetMethod(
		modCMethodReceiver*,
		const QString&
	) const = 0;

	virtual modCTreeMethod* TreeMethod(
		modCMethodReceiver*,
		const QString& treeAlias,
		const cowListString& patterns
	) const = 0;

protected:
	modCMethodFactory() {};
	virtual ~modCMethodFactory();

private:

};
#endif  // #ifdef modCMethodFactory_h