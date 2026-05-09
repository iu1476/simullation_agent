#ifndef modCStepStack_h
#define modCStepStack_h

#include <cowListString.h>
#include <cowListInt.h>
#include <QObjectList>

class modCStep;

class StepStack
{
public:
	StepStack();
	~StepStack();

	class StepStackEntry
	{
		friend class StepStack;
	public:
		StepStackEntry(
			modCStep* step,
			const QString& prompt,
			const cowListString& optNames,
			const cowListString& optLabels,
			const cowListString& optAliases,
			const cowListString& optPrompts,
			const cowListInt& optActives,
			const cowListInt& cancels,
			const cowListString& MB3Name,
			const cowListString& MB3Label,
			const cowListString& MB3Alias,
			const cowListInt& MB3Type,
			bool allowCancel,
			bool allowBackup,
			StepStackEntry* entry
		);
		~StepStackEntry();
	private:
		modCStep* step; // 0, 0
		QString prompt; // 8, 1; 16, 2
		bool allowCancel; // 24
		bool allowBackup; // 25
		cowListString optionName; // 32
		cowListString optionLabel; // 64
		cowListString optionAlias; // 96
		cowListString optionPrompt; // 128
		cowListInt optionActive; // 160
		cowListInt cancel; // 192
		cowListString MB3Names; // 224
		cowListString MB3Labels; // 256
		cowListString MB3Aliases; // 288
		cowListInt MB3Types; // 320
		QObjectList* commands[4]; // 352
		QObjectList* targets[4]; // 384
		StepStackEntry* prev;	// 416, 52
		bool endTheMode; // 424
	};

public:
	modCStep* TopStep() const { return top->step; }
	modCStep* BottomStep() const { return bottom; }
	uint Depth() const { return depth; }

public:
	const QString& TopPrompt() const { return top->prompt; }
	const cowListString& TopOptName() const { return top->optionName; }
	const cowListString& TopOptLabel() const { return top->optionLabel; }
	const cowListString& TopOptAlias() const { return top->optionAlias; }
	const cowListString& TopOptPrompt() const { return top->optionPrompt; }
	const cowListInt& TopOptActive() const { return top->optionActive; }
	const cowListInt& TopCancel() const { return top->cancel; }
	const cowListString& TopMB3Names() const { return top->MB3Names; }
	const cowListString& TopMB3Labels() const { return top->MB3Labels; }
	const cowListString& TopMB3Aliases() const { return top->MB3Aliases; }
	const cowListInt& TopMB3Types() const { return top->MB3Types; }

public:
	bool TopAllowCancel() const { return top->allowCancel; }
	bool TopAllowBackup() const { return top->allowBackup; }

public:
	QObjectList* getCmdByIndex(int idx) const { return top->commands[idx]; }
	QObjectList* getTgtByIndex(int idx) const { return top->targets[idx]; }
	void setCmdByIndex(QObjectList* cmd, int idx) { top->commands[idx] = cmd; }
	void setTgtByIndex(QObjectList* tgt, int idx) { top->targets[idx] = tgt; }

public:
	void Push(modCStep*, const QString&,
		const cowListString&, const cowListString&,
		const cowListString&, const cowListString&,
		const cowListInt&, const cowListInt&,
		const cowListString&, const cowListString&,
		const cowListString&, const cowListInt&,
		bool, bool
	);

	modCStep* Pop();
	modCStep* PopFirst();
	void CancelHighlights();

private:
	StepStackEntry* top; // 0, 0
	StepStackEntry* last; // 8, 1
	modCStep* bottom; // 16, 2
	uint depth; // 24, 6
};

#endif