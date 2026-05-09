/* -*- mode: c++ -*- */

#ifndef bmeTrussBeamData_h
#define bmeTrussBeamData_h

// Begin Local Includes
#include <bmeTypes.h>
#include <cowListDouble.h>
#include <gslPoint.h>

class bmeTrussOrBeamData
{
public:
    bmeTrussOrBeamData(bool iTruss, //default is truss
        bmeBeamProfileEnm iBeamProfile,
        double den);
    virtual ~bmeTrussOrBeamData();

    bool m_Truss; // 8 bool Truss = True, Beam = False
    bmeBeamProfileEnm m_BeamProfile; // 12, 3
    double mat_density; // 16, 2
};

class bmeTrussData : public bmeTrussOrBeamData
{
public:
    bmeTrussData(double _area = 0.0,
        double _den = 0.0);
    ~bmeTrussData();

    double cs_area; //cross section area
};

class bmeBoxBeamData : public bmeTrussOrBeamData
{
public:
    bmeBoxBeamData(double _a = 0.0, double _b = 0.0,
        double _t1 = 0.0, double _t2 = 0.0,
        double _t3 = 0.0, double _t4 = 0.0,
        double _den = 0.0);
    ~bmeBoxBeamData();

    double a, b, t1, t2, t3, t4;
};

class bmePipeBeamData : public bmeTrussOrBeamData
{
public:
    bmePipeBeamData(double _r = 0.0, double _t = 0.0,
        double _den = 0.0);
    ~bmePipeBeamData();

    double r, t;
};

class bmeCircularBeamData : public bmeTrussOrBeamData
{
public:
    bmeCircularBeamData(double _r = 0.0,
        double _den = 0.0);
    ~bmeCircularBeamData();

    double r;
};

class bmeRectangularBeamData : public bmeTrussOrBeamData
{
public:
    bmeRectangularBeamData(double _a = 0.0, double _b = 0.0,
        double _den = 0.0);
    ~bmeRectangularBeamData();

    double a, b;
};

class bmeHexagonalBeamData : public bmeTrussOrBeamData
{
public:
    bmeHexagonalBeamData(double _r = 0.0, double _t = 0.0,
        double _den = 0.0);
    ~bmeHexagonalBeamData();

    double r, t;
};

class bmeTrapezoidalBeamData : public bmeTrussOrBeamData
{
public:
    bmeTrapezoidalBeamData(double _a = 0.0, double _b = 0.0,
        double _c = 0.0, double _d = 0.0,
        double _den = 0.0);
    ~bmeTrapezoidalBeamData();

    double a, b, c, d;
};

class bmeIBeamData : public bmeTrussOrBeamData
{
public:
    bmeIBeamData(double _l = 0.0, double _h = 0.0,
        double _b1 = 0.0, double _b2 = 0.0,
        double _t1 = 0.0, double _t2 = 0.0,
        double _t3 = 0.0,
        double _den = 0.0);
    ~bmeIBeamData();

    double l, h, b1, b2, t1, t2, t3;
    //for a T beam, set b1 and t1 or b2 and t2 to zero
};

class bmeTBeamData : public bmeTrussOrBeamData
{
public:
    bmeTBeamData(double _l = 0.0, double _h = 0.0,
        double _b1 = 0.0, double _b2 = 0.0,
        double _t1 = 0.0, double _t2 = 0.0,
        double _t3 = 0.0,
        double _den = 0.0);
    ~bmeTBeamData();

    double l, h, b1, b2, t1, t2, t3;
    //for a T beam, set b1 and t1 or b2 and t2 to zero
};


class bmeLBeamData : public bmeTrussOrBeamData
{
public:
    bmeLBeamData(double _a = 0.0, double _b = 0.0,
        double _t1 = 0.0, double _t2 = 0.0,
        double _den = 0.0);
    ~bmeLBeamData();

    double a, b, t1, t2;
};

class bmeArbitraryBeamData : public bmeTrussOrBeamData
{
public:
    bmeArbitraryBeamData(int numSeg = 0,
        double _den = 0.0);
    ~bmeArbitraryBeamData();

    int m_NumSegments;
    gslArrayPoint m_Points;
    cowListDouble m_Thicknesses;
};

class bmeGeneralizedBeamData : public bmeTrussOrBeamData
{
public:
    bmeGeneralizedBeamData(double _den = 0.0);
    ~bmeGeneralizedBeamData();
};

#endif 