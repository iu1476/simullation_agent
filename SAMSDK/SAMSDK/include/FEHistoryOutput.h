#ifndef _FE_HISTORYOUTPUT_H_
#define _FE_HISTORYOUTPUT_H_

#include <FEOdb.h>

#include <string>
#include <vector>

class FEHistoryOutput
{
public:
	FEHistoryOutput(std::string name, std::string description, int type) { historyOutputDescription = description;  };
    void addData(std::vector<int> frameValue, std::vector<double> value);
    std::vector<std::vector<double>> data;
	std::string historyOutputDescription;
};
#endif
