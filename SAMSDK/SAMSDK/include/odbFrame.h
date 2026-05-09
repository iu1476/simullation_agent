#ifndef odbFrame_h
#define odbFrame_h

// Begin local includes
//to do
#include <odbFieldOutputRepository.h>
#include <odbFieldOutput.h>
#include <odbAssembly.h>
#include <odbLoadCase.h>
#include <cowMap.h>
// End local includes

// Forward declarations
class ddbFrame;
COWCOW_DECL(ddbFrame);
class odbStep;
COWCOW_DECL(odbStep);

class odbFrame 
{
public:
    odbFrame(const odbFrame& frame);
    // member access
    int frameId() const; // Deprecated after 6.6
    int incrementNumber() const;
    int mode() const;
    double frameValue() const;
    double frequency() const;
    QString description() const;
    odbEnum::odbDomainEnum domain() const;
    odbFrame associatedFrame();
    int cyclicModeNumber() const;
    const odbLoadCase& loadCase() const;
    // methods
    bool hasAssociatedFrame() const;
    bool isImaginary() const;

    // fields 
    
    odbFieldOutput& FieldOutput(const QString& fieldName,
        const QString& fieldDescrib,
        const odbEnum::odbDataTypeEnum& type,
        const odbSequenceString& componentLabels = odbSequenceString(),
        const odbSequenceInvariant& validInvar = odbSequenceInvariant(),
        bool isEngineeringTensor = false);
    odbFieldOutput& VectorOutput(const QString& fieldName,
        const QString& fieldDescrib,
        int width);
    odbFieldOutput& MatrixOutput(const QString& fieldName,
        const QString& fieldDescrib,
        int rows, int cols);
    odbFieldOutput& SymmetricMatrixOutput(const QString& fieldName,
        const QString& fieldDescrib,
        int dim);
    odbFieldOutput& FieldOutput(odbFieldOutput& field,
        const QString& name = "",
        const QString& description = ""); //copy field to frame
    odbFieldOutputRepository& fieldOutputs();
    const odbFieldOutputRepository& fieldOutputs() const;
    
private:
    int                       m_frameIndex;  
    odbEnum::odbDomainEnum  m_domain; 
    ddbFrameCOW              m_frame; 
    ddbAssemblyCOW           m_rootAssy;
    odbStepCOW               m_parent;  //1096
    // TO DO
    odbFieldOutputRepository m_fieldContainer;  //40
    odbLoadCase              m_loadCase;  //1112

public:   // undocumented and unsupported
    odbFrame();
    ~odbFrame();
    odbFrame(int frame_index,
        const ddbFrameCOW f,
        const ddbAssemblyCOW a,
        odbEnum::odbDomainEnum domain,
        const odbStep& parent,
        const odbLoadCase& lc = odbLoadCase());

    // 
    bool update();
    const odbStep& ConstParent() const
    {
        return m_parent.ConstGet();
    }
    odbStep& Parent();

    const ddbFrame& ConstDdbFrame() const
    {
        return m_frame.ConstGet();
    }
    ddbFrame& DdbFrame()
    {
        return m_frame.Get();
    }
    int frameIndex() const;

    // mutator
    // TO DO
    void setLoadCase(const odbLoadCase& lc);
};

COWARRAYCOW_DECL(odbFrame);
COWMAP_DECL(int, odbFrameCOW, cowMapInt2FrameCOW);

#endif // odbFrame_h
