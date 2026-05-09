#ifndef _FE_FIELDOUTPUT_H_
#define _FE_FIELDOUTPUT_H_

#include <QHash>

#include <FEOdb.h>
#include <FEFieldValue.h>
#include <FESectionPoint.h>
#include <map>

class FEOdbInstance;

class FEDdbStep;
class FEDdbFrame;
class FEDdbAssembly;
class bmeElementClass;
class FEDdbPartInstance;

class FEDdbFieldDescription;
class FEDdbSubset;

class FEFieldOutput
{
public:
    FEFieldOutput(std::string name, std::string description, int type, std::vector<std::string> componentLabels, std::vector<int> validInvariants, int isEngineeringTensor);

//! Interfaces for python and redevelop
public:
    void addData(int position, FEOdbInstance* instance, std::vector<int> labels, const std::vector<std::vector<float>>& data, const std::vector<std::vector<float>>& conjugateData = std::vector<std::vector<float>>(), FESectionPoint* sectionPoint = nullptr);
    std::vector<float> getFieldData();
private:
    void writeData(FEDdbFieldDescription* fieldD, const std::vector<std::vector<float>>& data, const std::vector<std::vector<float>>& conjugateData);
    void writeScalarData(FEDdbFieldDescription* fieldD, const std::vector<std::vector<float>>& data, const std::vector<std::vector<float>>& conjugateData);
    void writeVectorData(FEDdbFieldDescription* fieldD, const std::vector<std::vector<float>>& data, const std::vector<std::vector<float>>& conjugateData);
    void writeTensorData(FEDdbFieldDescription* fieldD, const std::vector<std::vector<float>>& data, const std::vector<std::vector<float>>& conjugateData);

// efficiently
public:
    void addDataFromPointer(int position, FEOdbInstance* instance, const int number, const int* labels, const float* data, const float* conjugateData, int locationIndex);
	void addDataFromPointer(int position, FEDdbPartInstance* instance, const int number, const int* labels, const float* data, const float* conjugateData, int locationIndex);
private:
    void writeData(FEDdbFieldDescription* fieldD, const float* data, const float* conjugateData);

private:
    void GetClassSubData(
        int position,
        const std::vector<int>& Labels,
        const QHash<int, int>& positionMap,
        const QHash<int, int>& classMap,
        FEDdbSubset* subSet,
        const bmeElementClass* elClass,
        const std::vector< std::vector<float> >& data,
        const std::vector< std::vector<float> >& conjugateData,
        std::vector< std::vector<float> >& requestData,  // out
        std::vector< std::vector<float> >& requestConjugateData  // out
    ) const;

    void FEFieldOutput::GetClassSubData(
        int position,
        const QVector<int>& Labels,
        const QHash<int, int>& positionMap,
        const QHash<int, int>& classMap,
        FEDdbSubset* subSet,
        const bmeElementClass* elClass,
        const float* data,
        const float* conjugateData,
        QVector<float>& requestData,  // out
        QVector<float>& requestConjugateData  // out
    ) const;

public:
    bool m_isComplex;
    std::string name;
    std::string description;
    int type;
    int position;
    std::vector<int> validInvariants;
    int isEngineeringTensor;
    std::vector<std::string> componentLabels;
    std::vector<std::string> invariantLabels;
    std::map<std::string, std::vector<float>> valueData;

    //std::vector<double> dataValues;

// ddb
public:
    void SetParent(FEDdbStep* parent) { this->parent = parent; }
    const FEDdbStep* ConstParent() const { return parent; }
    FEDdbStep* Parent() { return parent; }
    void SetDdbFrame(FEDdbFrame* frame) { this->frame = frame; }
    const FEDdbFrame* ConstDdbFrame() const { return frame; }
    FEDdbFrame* DdbFrame() { return frame; }

private:
    FEDdbStep* parent;
    FEDdbFrame* frame;
};
#endif
