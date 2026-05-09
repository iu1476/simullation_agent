/* -*- mode: c++ -*- */
#ifndef dtuDatum_h
#define dtuDatum_h

//
// Includes
//


// Begin local includes
#include <dtuTypeTable.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <gslBBox.h>
#include <gslMatrix.h>
#include <g3dSphere.h>
#include <typTypeTag.h>
#include <bdoTypes.h>
#include <dtuDatumEnums.h>

#include <cowArrayCOW.h>

#include <clsUid.h>
#include <clsIntCOW.h>

//
// Constants
//

#define DEFAULT_PART_SIZE 100

// Forward declarations
class aioostream;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class gslPoint;
class gslVector;

//
// Class definition
//

class dtuDatum
{
public:
    // Constructors

    dtuDatum(uint feat_id = 0);

    dtuDatum(uint feat_id, bdoId inst_feat_id);

    virtual ~dtuDatum() {};
    // Operators

    dtuDatum& operator=(const dtuDatum&);
    bool operator==(const dtuDatum&) const;
    bool operator!=(const dtuDatum&) const;

    // Member functions

        // Get and Set Datum ID
    dtuDatumType GetDatumType() const { return _datum_type; }

    uint GetID() const { return _feat_id; }
    void SetID(uint id) { _feat_id = id; }

    bdoId GetInstFeatID() const { return _inst_feat_id; }
    void SetInstFeatID(bdoId id) { _inst_feat_id = id; }

    // Returns the top level feat id:
    // part instance id for assemblies
    // feat id for parts.
    // This feat_id business should be rewritten to mimic aci_Feture
    uint GetOwnerFeatID() const;

    // Copy of Datum
    virtual void Copy(dtuDatum*&, int id) const = 0;

    virtual void TransformData(const gslMatrix& matr) = 0;

    // Extent
    g3dSphere Extent(void) const { return _extent; }

    // size, bbox etc
    virtual void UpdateOutline(const gslBBox&) = 0;

    gslBBox GetBBox() const;

    double AdjustBBox(gslBBox& box);
    virtual gslPoint& Point() = 0;

    // Messaging/database interface
    virtual dtuDatum* Copy() const = 0;
    static typTypeTag  TypeId();
    virtual typTypeTag DynTypeId() const;

public: // Database interface
    dtuDatum(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


protected:

    void SetBBox(const gslPoint&,                         // min point
        const gslPoint&);                    	   // max point

    void ComputeExtent();

    void SetDatumType(dtuDatumType type) { _datum_type = type; }

protected:

    dtuDatumType     	_datum_type;      // 8, 2 point/axis/plane/csys
    uint            	_feat_id;         // 12, 3 ID of Datum Object
    bdoId            	_inst_feat_id;    // 16, 4 feature id of the instance
    g3dSphere	      	_extent;	  // 20 Extent 
    gslBBox         	_bbox;            // 40 Bounding box

private:
    clsUid m_ClsUid; // 136
};

// Macros

COWARRAYCOW2_DECL(dtuDatum, cowVirtual)

#endif  // #ifdef dtuDatum_h