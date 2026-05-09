#ifndef mmgGModeInstallerStack_h
#define mmgGModeInstallerStack_h

#include <mmgGModeInstaller.h>
#include <omnSimpleCallback.h>

class ModeInstallerStack
{
	friend class mmgGModeStack;
	friend class Operation;
	friend class InstallOp;
	friend class CancelOp;

public:
	ModeInstallerStack(
		mmgGModeInstaller*,
		mmgGModeInstaller::ModeTypeEnm,
		int,
		ModeInstallerStack*,
		bool
	);
	~ModeInstallerStack();

public:
	static void Push(ModeInstallerStack*, int);
	static void Pop();
	static ModeInstallerStack* Top();
	static ModeInstallerStack* Last();

public:
	static int depth;
	static ModeInstallerStack* head;
	static ModeInstallerStack* suspendedStack;
	static ModeInstallerStack* temporaryStack;

public:
	mmgGModeInstaller* installer; // 0, 0;
	mmgGModeInstaller::ModeTypeEnm type; // 8, 2
	int level; // 12, 3
	ModeInstallerStack* next; // 16, 2
	bool suspended; // 24, 3
};

class Operation
{
public:
	Operation();
	virtual ~Operation();

public:
	virtual bool Perform() = 0;
	virtual bool ModeComplete() = 0;
	virtual bool CancelComplete(bool canceled) = 0;

public:
	void ApplyCancelComplete(bool);
	void ApplyModeComplete();
	static void Dequeue();
	static bool Pending();
	static void QueueOperation(Operation*);

public:
	static Operation* head;
	static Operation* tail;

protected:
	Operation* next; // 8, 1
};

class InstallOp : public Operation
{
public:
	InstallOp(ModeInstallerStack*);
	virtual ~InstallOp();

public:
	virtual bool Perform();
	virtual bool ModeComplete();
	virtual bool CancelComplete(bool canceled);

private:
	bool ApplyTransition();

private:
	ModeInstallerStack* node; // 16, 2
};

class CancelOp : public Operation
{
public:
	CancelOp(mmgGModeInstaller*, omnSuccessCallback* cb);
	virtual ~CancelOp();

	virtual bool Perform();
	virtual bool ModeComplete();
	virtual bool CancelComplete(bool canceled);

private:
	mmgGModeInstaller* node; // 16, 2
	omnSuccessCallback* cbProc; // 24, 3
};

extern int m_ModeCommandIsSent;

#endif