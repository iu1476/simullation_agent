#ifndef occtBody_h
#define occtBody_h

#include <omuVarrayPtr.h>
#include <occtEntity.h>
class OCCTBody : public OCCTEntity
{
public:
#ifndef UNUSE_OCC
	OCCTBody(const TopoDS_Shape& shape);
#else
	OCCTBody();
#endif
	virtual ~OCCTBody();

public:
	virtual caxObjectType Type() const;

public:
	void SetOutDate(bool outOfDate) { out_of_date = outOfDate; }
	bool IsOutOfDate() const { return out_of_date; }

public:
	const omuVarrayPtr& CellList() const { return cells; }
	const omuVarrayPtr& FaceList() const { return faces; }
	const omuVarrayPtr& CoedgeList() const { return coedges; }
	const omuVarrayPtr& VertexList() const { return vertices; }

public:
	void UpdateEntityList();

private:
	omuVarrayPtr cells;
	omuVarrayPtr faces;
	omuVarrayPtr coedges;
	omuVarrayPtr vertices;

private:
	bool out_of_date;

};
#endif