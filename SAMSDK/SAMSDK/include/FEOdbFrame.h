#ifndef _FE_ODBFRAME_H_
#define _FE_ODBFRAME_H_

#include <FEFieldOutput.h>
#include <map>

class FEFieldOutput;
class FEOdbStep;
class FEDdbAssembly;
class FEDdbFrame;

class FEOdbFrame
{
public:
    FEOdbFrame(int mode, double frequency, std::string description, int incrementNumber, double frameValue, std::string loadCase);
    FEFieldOutput* FieldOutput(std::string name, std::string description, int type, std::vector<std::string> componentLabels = std::vector<std::string>(), std::vector<int> validInvariants = std::vector<int>(), int isEngineeringTensor=0);

public:
    int mode;
    double frequency;
    std::string description;
    int incrementNumber;
    double frameValue;
    std::string loadCase;
public:
    std::map<std::string, FEFieldOutput*> fieldOutputs;

public:
    void SetParent(FEOdbStep* parent) { this->parent = parent; }
    const FEOdbStep* ConstParent() const { return parent; }
    FEOdbStep* Parent() { return parent; }
    void SetDdbFrame(FEDdbFrame* frame) { this->frame = frame; }
    const FEDdbFrame* ConstDdbFrame() const { return frame; }
    FEDdbFrame* DdbFrame() { return frame; }

private:
    FEOdbStep* parent;
    FEDdbFrame* frame;
};
#endif
