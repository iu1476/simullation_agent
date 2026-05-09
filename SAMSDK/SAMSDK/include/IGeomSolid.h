#ifndef IGeomSolid_h
#define IGeomSolid_h

#include <IGeomShape.h>

class IGeomSolid : public IGeomShape
{
public:
	/// Makes an undefined solid.
	IGeomSolid();

	/// Creation of solid by the solid-shape
	IGeomSolid(const std::shared_ptr<IGeomShape>& theShape);

	virtual ~IGeomSolid();

};

typedef std::shared_ptr<IGeomSolid> GeomSolidPtr;

#endif // !IGeomSolid_h
