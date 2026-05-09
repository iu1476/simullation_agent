#ifndef IGeomShape_h
#define IGeomShape_h

#include <IGeomEntity.h>
#include <list>

class IGeomShape : public IGeomEntity
{
	/// Shape type enum
	enum ShapeType 
	{
		COMPOUND, 
		COMPSOLID, 
		SOLID, 
		SHELL,
		FACE, 
		WIRE, 
		EDGE, 
		VERTEX,
		SHAPE
	};

	/// Shape orientation
	enum Orientation 
	{
		FORWARD,
		REVERSED,
		INTERNAL,
		EXTERNAL
	};

public:
	IGeomShape();
	virtual ~IGeomShape();

public:
	/*
	std::list< std::shared_ptr<IGeomShape> > subShapes(
		const ShapeType theSubShapeType,
		const bool theOnlyUnique = false
	) const;
	
	virtual ShapeType shapeType() const;
	*/
private:
};

//! Pointer on list of shapes
typedef std::list<std::shared_ptr<IGeomShape> > ListOfShape;

//! Pointer on attribute object
typedef std::shared_ptr<IGeomShape> GeomShapePtr;

#endif // !IGeomShape_h
