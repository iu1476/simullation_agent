#ifndef ddrDdbShortcut_h
#define ddrDdbShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class ddrDdb;
class QString;

ddrSHORTCUT_DECL(ddrDdb, ddrDdbShortcut);

// 
// This is the terminal shortcut
//

class ddrDdbShortcutImpl : public ddrShortcutImpl<ddrDdb>
{
public:
     ddrDdbShortcutImpl(const QString& name);

     virtual ddrDdb& Get(ddrDdbContainer&) const;
     virtual const ddrDdb& ConstGet(const ddrDdbContainer&) const;
     virtual omuShortcutImpl* Copy() const;

     // Return the name of the object
     virtual QString Name() const;
     // Return the path of the object
     virtual QString Path() const;
     
     virtual QString DdbName() const;

     // Database interface
     static void* Ctor(clsReadVisitor& rv);
     ddrDdbShortcutImpl(const clsReadVisitor& rv);
     virtual void DBWrite(const clsWriteVisitor& wv) const;
     static void InitializeMetadata(clsClassRegistrar& reg);

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();
private:
     QString name;
     clsUid m_ClsUid;
};

#endif
