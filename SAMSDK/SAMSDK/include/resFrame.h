#ifndef resFrame_h
#define resFrame_h

// Begin local includes
#include <QString>
#include <cowArrayCOW.h>

#include <resFieldFrame.h>
#include <resNormalFrame.h>

#include <typTypeTag.h>
#include <resPredefinedFieldFrame.h>
#include <resFrameAssociation.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations

class resFrame
{
public:
     resFrame(const QString& label, float time, int incrementNum);
     resFrame(const QString& label, double time, int incrementNum);

     resFrame();

     ~resFrame();

     void SetDefaultPrimaryVariable(int index);
     void SetDefaultDeformedVariable(int index);

     const QString &GetFrameLabel() const { return frameLabel; }
     void SetFrameLabel(const QString &label) { frameLabel.clear(); frameLabel.append(label); }
     void SetImaginary() { isImaginary = true; }

     void SetLoadCaseName(const QString &lCase) { loadCaseName.clear(); loadCaseName.append(lCase); }
     const QString &GetLoadCaseName() const { return loadCaseName; }

     int GetDefaultPrimaryVariable() const { return defaultPrimary; }
     int GetDefaultDeformedVariable() const { return defaultDeformed; }

     float GetTime() const { return frameTime; }
     int GetIncrementNumber() const { return incNum; }

     void SetTime( float time );
     void SetTime( double time );
     void SetIncrementNumber( int incrementNum );

     resFieldFrame& GetFieldFrame();

     const resFieldFrame& ConstGetFieldFrame() const;

     bool HasFieldFrame() const { return fieldFrame.HasValue(); }

     resPredefinedFieldFrame& GetPredefinedFieldFrame();

     const resPredefinedFieldFrame& ConstGetPredefinedFieldFrame() const;

     void CreateFieldFrame();

     void CreatePredefinedFieldFrame();

     resNormalFrame& GetNormalFrame();
     const resNormalFrame& ConstGetNormalFrame() const;
     void CreateNormalFrame();

     void SetFrameAssociation(int modeNumber, resFrameShortcut frame);
     void SetModeNumber(int modeNumber);
     int GetModeNumber() const;
     resFrameShortcut GetAssociatedFrame() const;
     bool HasAssociation() const { return hasAssociation; }
     bool HasModeNumber() const { return hasModeNumber; }
     bool HasField() const { return hasField; }
     bool HasPredefinedField() const { return hasPredefinedField; }
     bool HasNormal() const { return hasNormal; }
     bool IsImaginary() const { return isImaginary; }

     virtual resFrame* Copy() const;
     // For dynamic casting
     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    resFrame(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
     resFieldFrameCOW fieldFrame; // 8
     resPredefinedFieldFrameCOW preFieldFrame; // 24
     resNormalFrameCOW normalFrame; // 40
     resFrameAssociationCOW frameAssociation; // 56
     QString frameLabel; // 72, 9; 80, 10
     QString loadCaseName; // 88, 11; 96, 12
     float frameTime; // 104, 26
     int incNum; // 108, 27
     int defaultPrimary; // 112, 28
     int defaultDeformed; // 116, 29
     bool hasAssociation; // 120
     bool hasModeNumber; // 121
     bool hasField; // 122
     bool hasPredefinedField; // 123
     bool hasNormal; // 124
     bool isImaginary; // 125

     clsUid m_ClsUid; // 128
};

COWARRAYCOW2_DECL(resFrame, cowVirtual);

#endif // #ifndef resFrame_h

