#ifndef prbKProbeData_h
#define prbKProbeData_h

#include <QString>

#include <cowList.h>
#include <omiBtree.h>

class prbKProbData
{
public:
	prbKProbData();
	~prbKProbData();
private:
	int m_id1;
	int m_id2;
	int m_id3;
};

COWLIST_ITER_DECL(prbKProbData, prbKProbeDataList);
OMIBTREE_DECL(QString, prbKProbeDataList, prbKProbeDataMap);

#endif