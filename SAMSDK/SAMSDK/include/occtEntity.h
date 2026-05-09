#ifndef occtEntity_h
#define occtEntity_h


#include <caxEnum.h>
#ifndef UNUSE_OCC
class TopoDS_Shape;
class OCCTEntity
{
public:
	OCCTEntity(const TopoDS_Shape& shape);
	virtual~OCCTEntity();

public:
	const TopoDS_Shape& ConstShape() const { return *ent; }
	TopoDS_Shape& Shape() { return *ent; }

public:
	virtual caxObjectType Type() const;

protected:
	TopoDS_Shape* ent;
};
#else
class OCCTEntity
{
public:
	OCCTEntity();
	virtual~OCCTEntity();
	
	virtual caxObjectType Type() const;
};
#endif
#endif // !occtEntity_h
