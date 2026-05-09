/* -*- mode: c++ -*- */
#ifndef dgtGDGBaseCreate_h
#define dgtGDGBaseCreate_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dgtGDGBaseCreate.h
//
// Description:
//
// This file contains the definition of the dgtGDGBaseCreate class.
//

// Begin local includes
#include <QGroupBox>
#include <cowListString.h>
#include <odpGPickedExpList.h>
#include <omuPrimList.h>
#include <dgtGDisplayGrpToolsetGui.h>

class dgtGHighlightMode;
class SAMDataDialog;
class SAMList;
class SAMTable;
class QCheckBox;
class QPushButton;
class qryGProxy;

class dgtGDGBaseCreate : public QGroupBox
{
	Q_OBJECT

public:
	/// Constructor.
	dgtGDGBaseCreate(
		SAMDataDialog* parent,
		dgtGHighlightMode* hlmode,
		QWidget* owner,
		int maxMethods,
		const QString& dispObj
	);

	~dgtGDGBaseCreate();

	void initDGBase(
		const QString& classNm,
		const cowListString& itemStrs,
		bool displayItems
		);

	virtual qryGProxy* buildSelectListProxy() = 0;
	virtual qryGProxy* getPartInstanceProxy() = 0;
	virtual void highlightSelected() = 0;
	virtual void highlightPicked() = 0;
	virtual void highlightLabels() = 0;
	virtual void getPick() = 0;
	virtual void setItem() = 0;
	virtual void setMethod() = 0;
	virtual QString getLeafCommand() = 0;

	void quikAll();
	void getQuikPick();
	void quikInvertDisplay();
	void quikUndo();
	void quikRedo();

	const QString& DisplayObjectStr() const { return displayObjectStr; }
	/* todo
	static void BlowSelectionChunks(int irow = -1);
	static void BlowLabelChunks(int irow = -1);
	static QString ListAsString(const cowListString& lst);
	*/
protected:
	// Members
	SAMDataDialog* m_parent; // 288, 36
	dgtGHighlightMode* m_highlighter; // 296, 37
	void addMethodItems(int item, const cowListString& methods);
	void setItemIndex(int item, int method = 0, bool init = false);
	virtual void setMethodIndex(int method, bool init = false);
	void addPickGroup(int item, int method);
	void addSelectGroup(int item, int method, bool pickFlag = false);
	void addLabelGroup(int item, int method);
	QGroupBox* addCustomGroup(int item, int method, int& switchIndex);
	void addRepeatCustomGroup(int item, int method, int switchIndex);
	void addNoteGroup(int item, int method, const QString& note);
	cowListString getSelected();
	omuPrimList* getPickExpression()
	{
		return pickItem == -1 ? NULL : pickExpList.GetExpression(pickItem);
	}
	void updatePickItem(const QString& itemStr);
	void setLabelTableHeadings(const QString& headings);
	void highlightSelectedType(unsigned int typ);
	void highlightPartPick(unsigned int typ);
	/*
	void highlightMeshLabels(unsigned int typ);
	*/
	void installPick(int index, omuPrimitive*& val, bool fromAssy = false);
	void endPick(const QString& str);
	/*
	void enableAddButton(bool flag);
	void selectListItems(const cowListString& setList);
	*/
	void GetGeometryLeafCmd(QString& cmd);
	void GetRefPtLeafCmd(QString& cmd);
	void GetDatumPickLeafCmd(QString& cmd);
	void GetElementPickLeafCmd(QString& cmd);
	void GetNodePickLeafCmd(QString& cmd);
	void GetDGLeafCmd(const char* leafBase, QString& cmd);
	void GetInstancePickLeafCmd(QString& cmd);

	omuPrimList GetOdbPickList();
	omuPrimList GetPartPickList();
	omuPrimList GetOdbLabelList(bool flag);

	int& SelectGroupIndex(int item, int method)
	{
		return selectIndicies[item * maxMethodCount + method];
	}

	//members accessible to children
	int itemIndex; // 304, 76
	int methodIndex; // 308, 77
	dgtGQuikModeEnm quikMode; // 312, 78

	qryGProxy* currSelProxy; // 320, 40
	/*todo
	void odbChanged();
	*/
protected:
	QCheckBox* selectHLBtn; // 328, 41
private:
	int maxMethodCount; // 336, 84
	int selectGroupIndex; // 340, 85
	int selectSwitchCount; // 344, 86
	int pickGroupIndex; // 348, 87
	int labelGroupIndex; // 352, 88
	int* selectIndicies; // 360, 45
	bool* selectPickFlags; // 368, 46
	QString filterText; // 376, 47; 384, 48
	// Widgets
	SAMList* itemList; // 392, 49
	SAMList* selectList; // 400, 50
	SAMList* pickList; // 408, 51
	/*
	FXSwitcher* methodSwitcher;
	FXSwitcher* selectSwitcher;
	*/
	SAMList** methodLists;
	QPushButton* addPickBtn;
	QPushButton* editPickBtn;
	QPushButton* deletePickBtn;
	QPushButton* setPickBtn;
	QCheckBox* pickHLBtn;
	odpGPickedExpList pickExpList; // 480, 60
	int pickItem; // 504, 126
	QString displayObjectStr; // 512
	bool isAssyPick; // 528
	odpGPickedExpList labelExpList;
	SAMTable* labelTable;
	int labelListID;
	QCheckBox* labelHLBtn;
	QPushButton* delLabelBtn;
	int GetNumPickSelected();
	/* todo
	void setSelectList();
	void BuildPartInstItemList();

	static void SelectProxyCB(void*, bool);
	static void PartInstProxyCB(void*, bool);
	*/
};

#endif // #ifdef dgtGDGBaseCreate_h