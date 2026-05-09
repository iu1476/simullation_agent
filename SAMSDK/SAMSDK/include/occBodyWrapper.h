/* -*- mode: c++ -*- */
#ifndef occBodyWrapper_h
#define occBodyWrapper_h

//
// Forward Declarations
//

class occBodyWrapper;

//
// Includes
//

// Begin local includes
#include <TopoDS_Shape.hxx>

#include <caxConstants.h>
#include <caxEnum.h>
/*
#include <occGeometricModel.h>
*/

class occDatumFeature;
class occDatumHolder;
class occPartPropHolder;
class occRefNode;
class occRefNodeHolder;
//
// Constants
//

//
// Class definition
//


class occBodyWrapper
{
public:
    // constructors
    occBodyWrapper(
        const TopoDS_Shape& v = TopoDS_Shape(), 
        bool tf = true, 
        bool orig_tf = true
    )
        :   body_(v), 
            _good_body(tf), 
            _originally_good_body(orig_tf), 
            _tolerant(cax_PRECISE) 
    {

    }


    ~occBodyWrapper();

    // operators
    bool operator==(const occBodyWrapper& rhs) const
    {
        return body_ == rhs.body_;
    }

    TopoDS_Shape& VoidP() { return body_; }
    const TopoDS_Shape& VoidP() const { return body_; }

    void SetVoidP(const TopoDS_Shape& body) { body_ = body; }

    // ACIS attributes 


    bool OriginallyGoodBody() const { return _originally_good_body; }
    void SetOriginallyGoodBody(bool tf) { _originally_good_body = tf; }

    bool GoodBody() const { return _good_body; }
    bool SetGoodBody(bool tf);


    caxBodyPrecision Tolerant() const { return _tolerant; }
    void SetTolerant(caxBodyPrecision precision) { _tolerant = precision; };

    static occBodyWrapper* New();
    static occBodyWrapper* Copy(
        const occBodyWrapper* body,
        bool remove_cells = false,
        bool remove_bpas = false,
        bool remove_mesh_attrib = false
    );

private:
    occBodyWrapper(const occBodyWrapper& orig);
    TopoDS_Shape body_;
    bool _good_body;
    bool _originally_good_body;
    caxBodyPrecision _tolerant;
};

#endif  // #ifdef occBodyWrapper_h
