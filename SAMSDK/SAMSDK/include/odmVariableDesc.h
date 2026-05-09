#ifndef odmVariableDesc_h
#define odmVariableDesc_h

// SECTION: System includes

// Begin Local includes
#include <odiCVariableDesc.h>
#include <odiCOdmEnum.h>

#include <omuVarrayPtr.h>

// SECTION: Forward declarations
class omiBlkBitVect;

// SECTION: Class definition
class odmVariableDesc
{

public:
    odmVariableDesc(const QString& variableLabel,
        const QString& variableDescription,
        resOutputPositionEnm outputPosition,
        const QString& outputPositionLabel,
        resDataTypeEnm dataType,
        const QString& dataTypeLabel,
        resStorageTypeEnm storageType,
        bool isComplex = false,
        float minClamp = -FLT_MAX,
        float maxClamp = FLT_MAX);

    ~odmVariableDesc();

    /// Get the VariableDesc
    const odiCVariableDesc& getVariableDesc() const { return m_variableDesc; }

    /// Get the mutable VariableDesc 
    odiCVariableDesc& variableDesc() { return m_variableDesc; }

    /// Get the activeFrame for a given step index
    omiBlkBitVect* activeFrames(int stepIndex)
    {
        return (stepIndex > -1 && stepIndex < m_activeFramesSize) ? m_activeFrames[stepIndex] : 0;
    }

    /// Get the activeFrame for a given step and frame index
    bool isFrameActive(int stepIndex, int frameIndex) const;

    /// Set the a given frame active
    bool setFrameActive(int numSteps, int stepIndex, int frameIndex);
    void clearActiveFrames();

private:
    odmVariableDesc(const odmVariableDesc& copy);
    odmVariableDesc& operator=(const odmVariableDesc&);

    odiCVariableDesc m_variableDesc;

    int m_activeFramesSize;  // 256, 64
    omiBlkBitVect** m_activeFrames; // 264, 33
};

#endif // #ifndef odmVariableDesc_h