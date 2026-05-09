/*   -*- mode: c++ -*-   */
#ifndef inpKeywordsRearranger_h
#define inpKeywordsRearranger_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpKeywordsRearranger.h
//
// Description: Put RigidSurface before the corresponding RigidBody
//
// Ordinarily, the user defines the rigid surface BEFORE the
// rigid body:
// *surface, type=cylinder, name=poon
// *rigid body, analytical surface=poon, refnode=999
// Under CAE-style fake enhancement, the rigid surface's "local system"
// data (those before START) are stripped from the keyword itself and
// transferred into equivalent data under the appropriate *instance.
// The rigid body reference node then undergoes an inverse coordinate
// transform so that the original position is re-instated during
// subsequent instancing.
//
// The above algorithm understandably fails if the user defines
// the rigid surface AFTER the rigid body.  This class reverses
// the order of the keywords in order to preserve the integrity of
// the algorithm.
//              
// In a nutshell, if keyword number 18 is 
// *rigid body, analytical surface=poon
// while keyword number 65 is
// *surface, type=cylinder, name=poon
// then keywords 18 & 65 are interchanged. 
//

// Includes

// Forward declarations

// Begin local includes

#include <inpKeyword.h>

// Class definition

class inpRigidKeywordPositions
{
public:
    inpRigidKeywordPositions(const QString& rigidSurfaceName);
    void InsertRigidBody(int position);
    void InsertRigidSurface(int position);
    bool IsOrderReversed() const;
    int ConstGetRigidBodyIndex() const { return rigidBodyIndex; }
    int ConstGetRigidSurfaceIndex() const { return rigidSurfaceIndex; }

private:
    QString rigidSurfaceName;
    bool rigidBodyActive;
    bool rigidSurfaceActive;
    int rigidBodyIndex;
    int rigidSurfaceIndex;
};

COWMAP_SORTED_ITER_DECL(QString, inpRigidKeywordPositions, inpMapString2RigidKeywordPositions);

class inpKeywordsRearranger
{
public:
    inpKeywordsRearranger() {}
    void Rearrange(inpKeywordList&);

private:
    void RecordPositionOfRigidKeyword(const QString& surfaceName, const inpKeyword&, int position);
    // member
    inpMapString2RigidKeywordPositions rigidSurfaces;
};

#endif /* inpKeywordsRearranger_h */
