#ifndef bmgDisplayMeshDelta_h
#define bmgDisplayMeshDelta_h

#include <omiIntTablePtr.h>

class bmgDisplayMeshDelta
{
public:
	bmgDisplayMeshDelta(uint);
	bmgDisplayMeshDelta(const bmgDisplayMeshDelta&);
	~bmgDisplayMeshDelta();

	bmgDisplayMeshDelta& operator=(const bmgDisplayMeshDelta&);

public:


private:
	uint instId;
	omiIntTablePtr nodes;
};

#endif