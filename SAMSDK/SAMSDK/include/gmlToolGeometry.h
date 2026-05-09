/* -*- mode: c++ -*- */
#ifndef gmlToolGeometry_h
#define gmlToolGeometry_h

//
// Includes
//

// Begin local includes

#include <gslMatrix.h>
#include <typTypeTag.h>
#include <QString>
#include <caxStruct.h>

// Constants
//

//
// Class definition
class gslPlane;
class gslPoint;
//

class gmlToolGeometry
{

public:

    gmlToolGeometry(caxBODY pCaxBdy);
    gmlToolGeometry(bool createEmptyBody);

    gmlToolGeometry();
    virtual ~gmlToolGeometry();

    // Operators
    bool operator==(const gmlToolGeometry& obj) const
    {
        return &obj == this;
    }

    bool operator!=(const gmlToolGeometry& obj) const
    {
        return &obj != this;
    }

    // get and set the acis representation of the body
    caxBODY& GetCaxBody() { return _cax_body; }
    const caxBODY& GetCaxBody() const { return _cax_body; }
    void SetCaxBody(caxBODY pCaxBdy);

    void Transform(const gslMatrix&);

    void ApplyTransform(); // move transform to ACIS

    void ClearTransform();

    void GetGMFaces(caxENTITY_LIST* pFaceList) const;

    int GetNumberOfVertices()const;
    int GetNumberOfCells() const;

    double GetVolume()const;
    void GetCentreOfTwist(gslPoint& oCentroid) const;

    const gslMatrix* RigidTransform() const { return &_rigid_transform; }
    bool WriteAcis(const QString&) const;  // file name
    bool OK() const;

    /**returns TRUE if body has face-face intersections
     *or self intersections
     */
    bool HasFaceIntersections();

    double Length();

    bool Reverse();

    bool GetEndPoints(gslPoint& oStartPoint, gslPoint& oEndPoint);

    bool GetOutwardPlaneAtStart(gslPlane& oPlane);

    bool MoveTowards(gmlToolGeometry* iTool, gslPoint* iPoint = NULL);
    bool MoveTowardsPoint(const gslPoint& iPoint);

protected:
    caxBODY _cax_body; // 8, 1
    gslMatrix _rigid_transform; // 16

};

#endif  // #ifdef gmlToolGeometry_h