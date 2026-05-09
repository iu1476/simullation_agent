#ifndef odmStep_h
#define odmStep_h

#include <omiBlkBitVect.h>
#include <utlBtreeInt2Int.h>
#include <omuVarrayPtr.h>
#include <odmDataSet.h>
#include <odmStatusSet.h>

class odmVariableDesc;
class odmInstance;
class odmFrame;

class odmStep
{
public:
    odmStep(odmInstance*, bool, int);
    odmStep(odmInstance*, const odmStep&);
    virtual ~odmStep();

public:
    const odmInstance* constGetInstance() const { return m_instance; }
    odmInstance* getInstance() { return m_instance; }

public:
    const QString& stepName() const { return m_stepName; }
    int getStepId() const { return m_stepId; }

public:
    virtual int appendFrames() = 0;
    int getNumFrames() const { return m_frames.Length(); }
    const odmFrame* constGetFrame(int indx) const;
    odmFrame* getFrame(int indx);
public:
    virtual void processBaseCoords() = 0;
    const odmDataSet* constGetBaseCoord(int) const;
    const odmDataSet* constGetCaxaCoords() const { return m_caxaCoords; }

    virtual void processCaxaCoords() = 0;
    virtual void processBaseRotations() = 0;
    virtual void processBeamNormals() = 0;
    virtual const odmDataSet* getShapeOptCoords(const odmStep*, int) const = 0;

public:

    bool hasCoordOverride() const { return m_hasCoordOverride; }
    bool isUserStep() const { return m_isUserStep; }

    bool isOptimizationStep() const { return m_isOptimizationStep; }
    void setOptimizationStep() { m_isOptimizationStep = true; }

    bool isSteadyStateDynamicsStep() const { return m_flag & 8; }
    bool isNlgeom() const { return m_flag & 0x10; }
    
    bool isDefaultFrameLast() const { return m_isDefaultFrameLast; }

    float getPeriod() const { return m_period; }
    
    float getStepTime() const { return m_stepTime; }
    void setStepTime(float val) { m_stepTime = val; }

    float getTotalTime() const { return m_totalTime; }
    void setTotalTime(float val) { m_totalTime = val;}

    bool hasField() const { return m_hasFiled; }
    bool hasPredefinedField() const { return m_hasPredefinedField; }

    float getUserPeriod() const { return m_userPeriod;}
    void setUserPeriod(float);

    float getTimeScale() const;

    bool isMissingFreqStress() const { return m_isMissingFreqStress; }

public:
    const odmStatusSet* constGetExcludedElems() const { return m_excluedeElems; }
    bool CheckForExcludedElem() const { return m_excludedElemChecked; }
    void ResetCheckForExcludedElem() { m_excludedElemChecked = false; }
public:

    virtual void releaseFrame(int);
    virtual odmVariable* createAssociatedVariable(const odmVariableRef&, int);
    virtual bool setRotationQuat(int, float[4]);

public:
    virtual void defaultStepPeriod() = 0;

protected:
    void copyStepTime();

public:
    static QString variableKey(const QString&, resOutputPositionEnm, bool, bool);

protected:
    odmInstance* m_instance; // 8, 1
    const odmStep* m_reference; // 16, 2
    QString m_stepName; // 24, 3; 32, 4
    int m_stepId; // 40, 10
    int m_baseCoordIndex; // 44, 11
    omuVarrayPtr m_frames; // 48
    utlBtreeInt2Int m_normalMap; // 80
    omuVarrayPtr m_beamNormals; // 96
    odmDataSet* m_rotations; // 128, 16
    odmDataSet* m_caxaCoords; // 136, 17
    bool m_hasCoordOverride; // 144
    bool m_isUserStep; // 145
    bool m_isOptimizationStep; // 146
    uint m_flag; // 148, 37
    bool m_isDefaultFrameLast; // 152
    omiBlkBitVect* m_nonActiveClasses; // 160, 20
    float m_period; // 168, 42
    float m_stepTime; // 172, 43
    float m_totalTime; // 176, 44
    float m_userPeriod; // 180, 45
    bool m_hasFiled; // 184
    bool m_hasPredefinedField; // 185
    uint m_domain; // 188, 47
    bool m_isMissingFreqStress; // 192
    odmStatusSet* m_excluedeElems; // 200, 25
    odmVariableDesc* m_shapeOptDesc; // 208, 26
    odmVariableRef m_keyRef; // 216
    bool m_excludedElemChecked; // 232
};

#endif