/* -*- mode: c++ -*- */
#ifndef dtuNodesPackage_h
#define dtuNodesPackage_h

// Begin local includes
#include <g3dVector.h>
#include <gslDot.h>
#include <typTypeTag.h>
#include <dtuTypeTable.h>
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

struct dtuNodesCoordPackage
{
	g3dVector coord1, coord2, coord3;
};

class dtuNodesPackage
{
public:
	dtuNodesPackage();
	static typTypeTag TypeId() { return TYP_TIX_dtuNodesPackage; }

	int ConstGetInstanceID(int) const;
	int ConstGetNodeLabel(int) const;
	void SetInstanceID(int n, int id);
	void SetNodeLabel(int n, int label);
	void SetNodesOnCircle(bool tf) { nodesOnCircle = tf; }
	bool IsNodesOnCircle() const { return nodesOnCircle; }

	// Database interface
	dtuNodesPackage(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
	gslDot node1, node2, node3;
	bool nodesOnCircle;
	clsUid m_ClsUid;
};

#endif