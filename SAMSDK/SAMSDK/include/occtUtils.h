#ifndef occtUtils_h
#define occtUtils_h

#ifndef UNUSE_OCC
class TopoDS_Shape;

class OCCTEntity;

OCCTEntity* OCCTFromShape(const TopoDS_Shape& shape);

#endif
#endif