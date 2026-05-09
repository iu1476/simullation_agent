#ifndef _FE_HISTORYREGION_H_
#define _FE_HISTORYREGION_H_

#include <FEOdb.h>
#include <FEHistoryOutput.h>

#include <string>

class HistoryPoint;
class FEHistoryOutput;

class FEHistoryRegion
{
public:
    FEHistoryRegion(std::string name, std::string description, HistoryPoint* point) {};
    FEHistoryOutput* HistoryOutput(std::string name, std::string description, int type);
    std::map<std::string, FEHistoryOutput*> historyOutputs;
};
#endif
