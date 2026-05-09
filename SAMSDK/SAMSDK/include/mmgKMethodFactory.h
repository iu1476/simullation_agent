/* -*- mode: c++ -*- */
#ifndef mmgKMethodFactory_h
#define mmgKMethodFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodFactory.h>

//
// Forward Declartations.
//
class mmgKStrategy;

//
// Class definition
//

class mmgKMethodFactory : public modCMethodFactory
{
public:
	// Constructors, Destructor
	~mmgKMethodFactory();

	modCScalarMethod* KeyinIntegerMethod(
		modCMethodReceiver*,
		int, 
		int, 
		int, 
		bool, 
		bool,
		const QString& widgetAlias,
		bool blank, 
		bool emptyMb2ok = false, 
		int numCol = 20
	) const;

	modCScalarMethod* KeyinFloatMethod(
		modCMethodReceiver*,
		double, 
		double, 
		double, 
		bool, 
		bool,
		const QString& widgetAlias,
		bool blank, 
		bool emptyMb2ok = false, 
		int numCol = 20
	) const;

	modCScalarMethod* KeyinStringMethod(
		modCMethodReceiver*,
		const QString&,
		const QString& widgetAlias,
		int numCol = 20
	) const;

	modCScalarMethod* KeyinPointMethod(
		modCMethodReceiver*,
		double, 
		double, 
		double, 
		bool, 
		double,
		double,
		bool, 
		bool,
		const QString& widgetAlias,
		bool blank,
		bool emptyMb2ok = false, 
		int numCol = 20
	) const;

	virtual modCScalarMethod* KeyinArrayMethod(
		modCMethodReceiver*, const cowListDouble&,
		double, double, bool, bool, double fillVal, int maxSize,
		const QString& widgetAlias,
		bool blank, bool emptyMb2ok = false, int numCol = 20
	) const;

	modCClickAndDragMethod* ViewportClickAndDragMethod(
		modCMethodReceiver*
	) const;

	modCClickAndDragMethod* ViewManipClickAndDragMethod(
		modCMethodReceiver*
	) const;

	virtual modCButtonMethod* ButtonMethod(
		const cowListString& regButtonNames,
		modCMethodReceiver*,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases,
		const cowListString& mb3ButtonNames = cowListString()
	) const;

	virtual modCButtonMethod* ButtonMethod(
		const cowListString& regButtonNames,
		modCMethodReceiver*,
		const QString& prompt,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases,
		const cowListString& mb3ButtonNames = cowListString()
	) const;

	virtual modCIconBtnMethod* IconBtnMethod(
		uint* pixArr,
		int numberButtons,
		modCMethodReceiver*,
		int _defChoice,
		bool onlyValueChanged,
		const cowListString& aliases
	) const;

	virtual modCPopupMenuMethod* PopupMenuMethod(
		const cowListString& choice,
		modCMethodReceiver*,
		const cowListString& aliases
	) const;

	virtual modCComboMethod* ComboMethod(
		modCMethodReceiver*,
		const cowListString&,
		int choice,
		const QString& widgetAlias,
		int comboSize = 8,
		bool setComboSize = false
	) const;

	virtual modCRadioBtnMethod* RadioBtnMethod(
		const cowListString& choice,
		modCMethodReceiver*,
		int _defChoice,
		const cowListString& aliases
	) const;

	modCDialogMethod* DialogMethod(
		const QString& _dbName,
		const omuPrimTuple& _init,
		modCMethodReceiver*
	) const;

	modCPickMethod* ViewportPickMethod(
		modCMethodReceiver*
	) const;

	modCToggleMethod* ToggleMethod(
		const cowListString& buttons,
		modCMethodReceiver*,
		const cowListInt&,
		const cowListString& aliases
	) const;

	virtual modCFilterMethod* FilterMethod(
		modCMethodReceiver*,
		const omuPrimStrDictionary&
	) const;

	virtual modCPromptMethod* PromptMethod(
		modCMethodReceiver*,
		const QString&,
		const QString& widgetAlias
	) const;

	virtual modCToolsetMethod* ToolsetMethod(
		modCMethodReceiver*,
		const QString&
	) const;

	virtual modCTreeMethod* TreeMethod(
		modCMethodReceiver*,
		const QString&,
		const cowListString&
	) const;

	static mmgKMethodFactory* Instance();

	static void Finalize();

private:
	mmgKMethodFactory();
	mmgKStrategy* strategy; // 8, 1
};

#endif  // #ifdef mmgKMethodFactory_h