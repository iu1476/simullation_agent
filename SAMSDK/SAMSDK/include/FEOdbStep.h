#ifndef _FE_ODBSTEP_H_
#define _FE_ODBSTEP_H_

#include <FEOdb.h>
#include <FEOdbFrame.h>
#include <FEHistoryRegion.h>


class FELoadState;
class FEOdbFrame;
class FEFieldOutput;
class FEHistoryRegion;
class HistoryPoint;

// ddb
class FEDdbStep;

class FEOdbStep
{
public:
    FEOdbStep(std::string name, std::string description, int domain, double timePeriod);
    FEOdbFrame* Frame(int mode=-1, double frequency=0.0, std::string description="", int incrementNumber=-1, double frameValue=0.0, std::string loadCase="");
	void CombineLC(std::string type,std::string description, std::vector<std::vector<double>> CombineFrame);
	void setDefaultDeformedField(FEFieldOutput* field) {};
    FEHistoryRegion* HistoryRegion(std::string name, std::string description, HistoryPoint* point);

public:
    std::string name;
    std::string description;
    int domain;
    double timePeriod;
    std::vector<FEOdbFrame*> frames;
    std::map<std::string, FEHistoryRegion*> historyRegions;

public:
    void setDdbStep(FEDdbStep* ddbStep);
    FEDdbStep* step() const;

private:
    QMap<QString, QVector<float>> GetFrameValue(int FrameIndex);
    void setFrame(std::string description, int FrameIndex, QMap<QString, QVector<float>>FrameData);

private:
    FEDdbStep* ddbStep;
};

#endif