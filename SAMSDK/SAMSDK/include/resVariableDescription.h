/* -*- mode: c++ -*- */
#ifndef resVariableDescription_h
#define resVariableDescription_h

// Begin local includes
#include <clsIntCOW.h>
#include <QString>
#include <cowArrayCOW.h>
#include <clsMap2Obj.h>

#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations

class resVariableDescription
{
public:
     resVariableDescription(
         const QString& varLabel,
         const QString& varDescription
     );

     resVariableDescription();

     ~resVariableDescription();

     const QString& VariableLabel() const { return varLabel; }
     const QString& VariableDescription() const { return varDescription; }

     void SetVariableLabel(const QString& label) { varLabel = label; }
     void SetVariableDescription(const QString& desc) { varDescription = desc; }

     virtual resVariableDescription* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    resVariableDescription(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
     QString varLabel; // 8, 1; 16, 2
     QString varDescription; // 24, 3; 32, 4

     clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resVariableDescription, cowVirtual);

CLSMAP2OBJ_ITER_DECL(QString, resVariableDescription, resVariableDescriptionMap);

#define CLS_ATTR_resVariableDescriptionMap(MEMBER) CLS_ATTR_MAPSTRING2OBJ(MEMBER, resVariableDescriptionMap)
#define CLS_ATTR_resVariableDescriptionMap_I(MEMBER) CLS_ATTR_MAPSTRING2OBJ_I(MEMBER, resVariableDescriptionMap)

#endif // #ifndef resVariableDescription_h
