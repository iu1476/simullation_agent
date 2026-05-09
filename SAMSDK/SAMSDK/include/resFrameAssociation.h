#ifndef resFrameAssociation_h
#define resFrameAssociation_h

// Begin local includes
#include <clsIntCOW.h>
#include <resFrameShortcut.h>
#include <cowCOW.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resFrameAssociation
{
public:
     resFrameAssociation(int modeNumber, resFrameShortcut frame);

     int GetModeNumber() const { return modeNumber; }
     resFrameShortcut GetFrame() const { return frame; }

     void SetModeNumber(int mode);
     void SetFrame(const resFrameShortcut& frame);

     virtual resFrameAssociation* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    resFrameAssociation(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
     resFrameShortcut frame; // 8
     int modeNumber; // 40, 10

     clsUid m_ClsUid; // 48
};

COWCOW2_DECL(resFrameAssociation, cowVirtual);

#endif
