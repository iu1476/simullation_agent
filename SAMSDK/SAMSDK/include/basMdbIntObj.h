#ifndef basMdbIntObj_h
#define basMdbIntObj_h

#include <omuExtendableIntObj.h>
#include <omuInterfaceObj.h>
#include <pytJournal.h>
#include <pyoCatalogObject.h>
#include <basMdbSharedInfo.h>
//
// Forward declarations
//

typedef void (*FuncPtr)();

//
// Class definition
//
class basMdbIntObj : public omuExtendableIntObj<basMdbIntObj>
{
public:
	basMdbIntObj();
	basMdbIntObj(const basMdbIntObj&);
	basMdbIntObj(const QString&, const QString&);
	basMdbIntObj(basMdbSharedInfo* sI);
	~basMdbIntObj();

	// Method functions
	omuPrimitive* ModelConstructor(omuArguments&) const;
	omuPrimitive* close(omuArguments& args);
	omuPrimitive* save(omuArguments& args);
	omuPrimitive* saveAs(omuArguments& args);
	// member function
	omuPrimitive* GetModel() const;
	omuPrimitive* GetName() const;
	omuPrimitive* GetLastChangedCount() const;

	virtual QString FullRepr() const;

	// Other functions
	virtual omuPrimitive* Copy() const;
	pytJournal* GetRecoverFile();
	void DeleteRecoverFile();
	void RevertViewportsToNoname();

	//Register the Call
	void RegisterCall(FuncPtr);
	QString CommandPath(const QString&, const QString&, omuArguments& args) const;

protected:

private:
	// To avoid dependencies problems between bas and mdu
	static FuncPtr func;
	// Class Declaration
	class MdbCopyPtr
	{
	public:
		// Constructors 
		MdbCopyPtr();
		MdbCopyPtr(basMdbSharedInfo*);
		MdbCopyPtr(const QString& recoverName, const QString& journalName);
		// Other functions
		basMdbSharedInfo* GetMdbSharedInfo() { return mdbSharedInfo; }
		void SetMdbSharedInfo(basMdbSharedInfo& bas) { mdbSharedInfo = &bas; }
		void IncCounter() { ++counter; }
		void DecCounter() { --counter; }
		void Destroy();

	private:
		~MdbCopyPtr() {};

		// Members
		int counter;
		basMdbSharedInfo* mdbSharedInfo;
	};

	// Members
	MdbCopyPtr* copyPtr; // 584, 73

	static pyoCatalogObject* catalog;
	// cache the inode number of the open database file, so can check
	// if user has moved another file over the database via the command
	// line. Fix for # 2054
	static ino_t dbInode;
public:
	// Other functions
	MdbCopyPtr* GetMdbCopyPtr();
	void SetMdbCopyPtr(MdbCopyPtr& cpPtr);

	pyoCatalogObject* GetCatalog();
	void SetCatalog(pyoCatalogObject* c);
	void InitializeCatalog(const QString&, pytJournal*);
	void DestroyCatalog();

	ino_t GetDbInode();
	void SetDbInode(ino_t inode);
};


inline basMdbIntObj::MdbCopyPtr* basMdbIntObj::GetMdbCopyPtr()
{
	return copyPtr;
}

inline pytJournal* basMdbIntObj::GetRecoverFile()
{
	return &GetMdbCopyPtr()->GetMdbSharedInfo()->GetRecoverFile();
}

inline void basMdbIntObj::SetMdbCopyPtr(basMdbIntObj::MdbCopyPtr& cpPtr)
{
	copyPtr = &cpPtr;
}

#endif // !basMdbIntObj_h

