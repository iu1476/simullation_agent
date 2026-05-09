/* -*- mode: c++ -*- */
#ifndef caxPoint_h
#define caxPoint_h

// Begin local includes
#include <caxEnum.h>
#include <caxStruct.h>
// End local includes

extern "C" {

    /// For construction of  a caxPoint
    caxPoint CaxPoint(double x, double y, double z);

    /// Get Absolute distance between two points
    double caxPoint_GetDistance(const caxPoint* p1, const caxPoint* p2);

    /// Get the mean of the two points
    caxPoint caxPoint_GetMidPoint(const caxPoint* p1, const caxPoint* p2);

    /// Check if the two points are within desired tolerance
    bool caxPoint_IsOn(const caxPoint* pt1, const caxPoint* pt2);

    /// Transform the point based on the input Transformation matrix
    void caxPoint_Transform(caxPoint* pnt, const caxTransform* mat);

    /// Adds the given vector to the point
    caxPoint caxPoint_AddVector(const caxPoint* p1, const caxVector* v2);

    /// value obtained by cross product of vector by two points with given vector 
    double caxPoint_GetDistanceFromLine(const caxPoint* sp1,
        const caxVector* st2,
        const caxPoint* sp2);

    void caxPointArray_Set(caxPointArray* array,
        int i, double x, double y, double z);

    caxPoint caxPointArray_Get(const caxPointArray* array,
        int i);

};

#endif // caxPoint_h