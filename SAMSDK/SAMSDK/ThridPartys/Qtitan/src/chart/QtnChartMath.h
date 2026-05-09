/****************************************************************************
**
** Qtitan Library by Developer Machines (Charts and Diagrams for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (https://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/
#ifndef QTN_CHARTMATH_H
#define QTN_CHARTMATH_H

#include <QPolygonF>
#include <qmath.h>

#include "QtitanDef.h"

class QPainterPath;

QTITAN_BEGIN_NAMESPACE

class ChartVector;
class ChartMatrix;
class ChartMath
{
public:
    static qreal normalizeRadian(qreal angleRadian);
    static qreal normalizeDegree(qreal angle);
    static qreal normalizeRadianFull(qreal value);
    static qreal normalizeDegreeFull(qreal value);
    static int sign(qreal value);
    static int fuzzyCmp(qreal value1, qreal value2);
    static int fuzzyCmp(qreal value1, qreal value2, qreal epsilon);
    static qreal radian2Degree(qreal angleRadian);
    static qreal degree2Radian(qreal angleDegree);
    static qreal distance(qreal dx, qreal dy);
    static qreal distanceToPoint2(const QPointF& pt1, const QPointF& pt2);
    static int snapValue(int value, int low, int high);
    static int round(qreal value);
    static int clamp(int value, int low, int high);
    static qreal angle(qreal dx, qreal dy);
    static qreal angle(const QPointF& pt1, const QPointF& pt2, bool invY = false);
    static bool isFullEllipse(qreal startAngle, qreal finishAngle, bool isClockwise, qreal precision);
    static bool pointInPie (const QRectF& rect, qreal angleStart, qreal angleFinish, const QPointF& pntTestIn, qreal doughnutPercent);
        
    static bool initPolynomial(const qreal* X, const qreal* Y, int count, int order, ChartMatrix& matrix, ChartVector& vector);
    static bool solveGauss(ChartMatrix& matrix, ChartVector& vector, ChartVector& result);
    static bool polynomialRegression(const qreal* X, const qreal* Y, int count, int order, QVector<qreal>& result);

public:
    static qreal QTN_PI;      // 3.14159265358979323846
    static qreal QTN_PI_2;    // M_PI / 2.0
    static qreal QTN_PI2;     // 2.0 * M_PI, 6.28318530717958647692
    static qreal QTN_DEGRAD;  // (M_PI/180.0)
    static qreal QTN_RADDEG;  // (180.0/M_PI)
    static qreal QTN_METRIC_ACCURACY; // 1E-5
    static qreal QTN_EPSILON; // smallest such that 1.0+FLT_EPSILON != 1.0
    static qreal QTN_EPSILON_1; //
};

/* ChartGeometry */
class ChartGeometry
{
public:
    ChartGeometry();
    virtual ~ChartGeometry();
};

/* ChartBezierSegment */
class ChartLineSegment : public ChartGeometry
{
public:
    ChartLineSegment(const QPointF& pnt);
    QPointF m_point;
};

/* ChartBezierSegment */
class ChartBezierSegment : public ChartGeometry
{
public:
    ChartBezierSegment(const QPointF& pnt1, const QPointF& pnt2, const QPointF& pnt3)
    {
        m_point1 = pnt1;
        m_point2 = pnt2;
        m_point3 = pnt3;
    }

    QPointF m_point1;
    QPointF m_point2;
    QPointF m_point3;
};

/* ChartArcSegment */
class ChartArcSegment : public ChartGeometry
{
public:
    ChartArcSegment(const QPointF& pnt, const QSizeF& radius, bool isClockwise, bool isLargeArc, qreal rotationAngle);
    QPointF arcCenter(const QPointF& ptFrom, bool& isLargeArc, qreal& rX, qreal& rY) const;

    QPointF m_point;
    QSizeF  m_radius;
    bool    m_isClockwise;
    bool    m_isLargeArc;
    qreal   m_rotationAngle;
};

/* ChartContour */
class ChartContour : public ChartGeometry
{
public:
    ChartContour(const QPointF& pntStart = QPointF(-1., -1.), bool isClosed = true)
    {
        m_pntStart = pntStart;
        m_isClosed = isClosed;
    }

    virtual ~ChartContour()
    {
        clear();
    }

    void setClosed(bool isClosed = true)
    {
        m_isClosed = isClosed;
    }

    bool isClosed() const
    {
        return m_isClosed;
    }

    void setStart(const QPointF& pntStart)
    {
        m_pntStart = pntStart;
    }

    void appendLine(const QPointF& pt);
    void appendBezier(const QPointF& pt1, const QPointF& pt2, const QPointF& pt3);
    void appendArc(const QPointF& pt, const QSizeF szRadius, bool isClockwise = true, bool isLargeArc = false, qreal rotationAngle = 0.);
//        void appendPoints(const QVector<QPointF>& points, CurveType curveType);

    void clear();

    const QPointF& startPoint() const
    {
        return m_pntStart;
    }

    const QList<ChartGeometry*>& segments() const
    {
        return m_segments;
    }

    virtual bool isEmpty() const
    {
        return m_segments.count() == 0;
    }

    virtual bool isQ_NULL() const
    {
        return m_segments.count() == 0;
    }

protected:
    QPointF m_pntStart;
    QList<ChartGeometry*> m_segments;
    bool    m_isClosed;
};


/* ChartEllipse */
class ChartEllipse
{
public:
    ChartEllipse();
    ChartEllipse(const QRectF& rect);
    ChartEllipse(const QPointF& ptCenter, qreal majorSemiaxis, qreal minorSemiaxis);

public:
    qreal area() const;
    QPointF center() const;
    qreal calcEllipseSectorFinishAngle(qreal areaSector, qreal beginAngle) const;

public:
    QPointF polar2Cartesian(qreal angle, qreal radius) const;
    qreal calcEllipseRadius(qreal angle) const;
    QPointF calcEllipsePoint(qreal angle) const;
    qreal calcEllipseSectorArea(qreal beginAngle, qreal endAngle) const;
    qreal calcEllipseAngleFromCircleAngle(qreal angle) const;
    QPointF applyCenterPoint(const QPointF& point) const;
    qreal atanMulTan(qreal multiplier, qreal tanAngle) const;

public:
    QPointF m_ptCenter;
    qreal m_majorSemiaxis;
    qreal m_minorSemiaxis;
    qreal m_area;
};

/* QtnEllipse */
class QtnEllipse
{
public:
    QtnEllipse();
    QtnEllipse(const QPointF& pt, qreal radX, qreal radY);
    QtnEllipse(const QPointF& pt, const QSizeF& sz);
    QtnEllipse(const QRectF& rect);

    bool isNull() const
    {
        return radiusX <= 0.0 || radiusY <= 0.0;
    }

public:
    QPointF point;
    qreal radiusX;
    qreal radiusY;
};

/* ChartSpline */ 
class ChartSpline
{
public:
    enum SplineType
    {
        SplineCubic,    // Cubic Hermite spline with strain
        SplineHermite   // Hermite spline
    };

public:
    ChartSpline();
    ~ChartSpline();

public:
    void setPoints(const QVector<QPointF>& points, SplineType type, 
        bool closed = true, qreal strain = 0.0, qreal offset = 0.0, qreal regularity = 0.0);
    const QVector<QPointF>& points() const;

    void clear();
    bool isClosed() const;

protected:
    QVector<QPointF> m_points;
    bool m_closed;
};

/* ChartVector */
class ChartVector
{
public:
    ChartVector();
    ChartVector(int size);
    ChartVector(int size, qreal value);
    ~ChartVector();

public:
    bool isEmpty() const;
    int size() const;
    const qreal* data() const;

    void init(int size);
    void init(int size, qreal value);
    void nullify();

    void filling(qreal value);
    qreal sum() const;
    void exchange();

    qreal& operator[](int index);
    const qreal& operator[](int index) const;

protected:
    int m_size;
    qreal* m_data;
};

inline ChartVector::ChartVector()
    : m_size (0)
    , m_data(Q_NULL)
{
}

inline ChartVector::ChartVector(int size)
    : m_size (0)
    , m_data(Q_NULL)
{
    init(size);
}

inline ChartVector::ChartVector(int size, qreal value)
    : m_size (0)
    , m_data(Q_NULL)
{
    init(size, value);
}

inline ChartVector::~ChartVector()
{
    nullify();
}

inline void ChartVector::init(int size)
{
    if (size <= 0)
    {
        Q_ASSERT(false);
        return;
    }

    nullify();

    m_size = size;
    m_data = new qreal[m_size];
}

inline void ChartVector::init(int size, qreal value)
{
    init(size);
    if (!isEmpty ())
        filling(value);
}

inline void ChartVector::nullify()
{
    if (!isEmpty())
    {
        delete [] m_data;
        m_data = Q_NULL;
    }
}

inline void ChartVector::filling(qreal value)
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    for (int x = 0; x < m_size; x++)
        m_data[x] = value;
}

inline qreal ChartVector::sum() const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return 0.0;
    }
    qreal resultSum = 0.0;
    for (int i = 0; i < m_size; i++)
        resultSum += m_data[i];
    return resultSum;
}

inline void ChartVector::exchange()
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    for (int i = 0; i < m_size / 2; i++)
    {
        qreal temp = m_data[i];
        m_data[i] = m_data[m_size - i - 1];
        m_data[m_size - i - 1] = temp;
    }
}

inline bool ChartVector::isEmpty() const
{
    return m_data == Q_NULL;
}

inline int ChartVector::size() const
{
    return m_size;
}

inline const qreal* ChartVector::data() const
{
    return m_data;
}

inline qreal& ChartVector::operator[](int index)
{
    Q_ASSERT(0 <= index && index < m_size);
    return m_data[index];
}

inline const qreal& ChartVector::operator[](int index) const
{
    Q_ASSERT(0 <= index && index < m_size);
    return m_data[index];
}


/* ChartMatrix */
class ChartMatrix // 2D transform matrix
{
public:
    ChartMatrix();
    ChartMatrix(int rows, int cols);
    ChartMatrix(int rows, int cols, qreal value);
    virtual ~ChartMatrix();

public:
    void identity();

    bool isEmpty() const;
    int rows() const;
    int cols() const;
    qreal** data() const;

    void init(int rows, int cols);
    void init(int rows, int cols, qreal value);
    void init(const ChartMatrix& src);

    void nullify();
    void filling(qreal value);

    void row(ChartVector& vector, int index) const;
    void setRow(const ChartVector& vector, int index);

    void column(ChartVector& vector, int index) const;
    void setColumn(const ChartVector& vector, int index);

    qreal sum() const;
    qreal sumRow(int index) const;
    qreal sumColumn(int index) const;

    qreal* operator[](int index);
    const qreal* operator[](int index) const;

protected:
    int m_rows;
    int m_cols;
    qreal** m_data;
};

inline ChartMatrix::ChartMatrix()
    : m_rows (0)
    , m_cols (0)
    , m_data(Q_NULL)
{
}

inline ChartMatrix::ChartMatrix(int rows, int cols)
    : m_rows (0)
    , m_cols (0)
    , m_data(Q_NULL)
{
    init(rows, cols);
}

inline ChartMatrix::ChartMatrix(int rows, int cols, qreal value)
    : m_rows (0)
    , m_cols (0)
    , m_data(Q_NULL)
{
    init(rows, cols, value);
}

inline ChartMatrix::~ChartMatrix()
{
    nullify();
}

inline void ChartMatrix::identity()
{
    if (isEmpty() || m_rows != m_cols)
        return;

    for (int y = 0; y < m_rows; y++)
    {
        qreal* pRow = m_data[y];
        for (int x = 0; x < m_cols; x++)
        {
            if (x != y)
                *pRow++ = 0.;
            else
                *pRow++ = 1.;
        }
    }
}

inline bool ChartMatrix::isEmpty() const
{
    return m_data == Q_NULL;
}

inline int ChartMatrix::rows() const
{
    return m_rows;
}

inline int ChartMatrix::cols() const
{
    return m_cols;
}

inline qreal** ChartMatrix::data() const
{
    return m_data;
}

inline void ChartMatrix::init(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
    {
        Q_ASSERT(false);
        return;
    }

    nullify();

    m_rows = rows;
    m_cols = cols;

    m_data = (qreal**)(new void*[m_rows]);
    for (int y = 0; y < m_rows; y++)
        m_data[y] = new qreal[m_cols];
}

inline void ChartMatrix::init(int rows, int cols, qreal value)
{
    init(rows, cols);
    if (!isEmpty ())
        filling(value);
}

inline void ChartMatrix::init(const ChartMatrix& src)
{
    init(src.rows(), src.cols(), 0);

    for (int i = 0; i < src.rows(); i++)
    {
        const qreal* pRow = src[i];
        memcpy(m_data[i], pRow, sizeof(qreal) * m_cols);
    }
}

inline void ChartMatrix::nullify()
{
    if (!isEmpty())
    {
        for (int y = 0; y < m_rows; y++)
            delete [] m_data[y];
        delete [] m_data;
        m_data = Q_NULL;
    }
}

inline void ChartMatrix::filling(qreal value)
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    for (int y = 0; y < m_rows; y++)
    {
        qreal* pRow = m_data[y];
        for (int x = 0; x < m_cols; x++)
            *pRow++ = value;
    }
}

inline void ChartMatrix::row(ChartVector& vector, int index) const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    if (index < 0 || m_rows <= index)
    {
        Q_ASSERT(false);
        return;
    }

    vector.init(m_cols);
    memcpy((qreal*)vector.data(), m_data[index], sizeof(qreal) * m_cols);
}

inline void ChartMatrix::setRow(const ChartVector& vector, int index)
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    if (index < 0 || m_rows <= index)
    {
        Q_ASSERT(false);
        return;
    }

    if (vector.size() != m_cols)
    {
        Q_ASSERT(false);
        return;
    }

    memcpy(m_data[index], vector.data(), sizeof(qreal) * m_cols);
}

inline void ChartMatrix::column(ChartVector& vector, int index) const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    if (index < 0 || m_cols <= index)
    {
        Q_ASSERT(false);
        return;
    }

    vector.init(m_rows);

    for (int i = 0; i < m_rows; i++)
        vector[i] = m_data[i][index];
}

inline void ChartMatrix::setColumn(const ChartVector& vector, int index)
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return;
    }

    if (index < 0 || m_cols <= index)
    {
        Q_ASSERT(false);
        return;
    }

    if (vector.size() != m_rows)
    {
        Q_ASSERT(false);
        return;
    }

    for (int i = 0; i < m_rows; i++)
        m_data[i][index] = vector[i];
}

inline qreal ChartMatrix::sum() const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return 0.0;
    }

    qreal resultSum = 0.0;
    for (int y = 0; y < m_rows; y++)
    {
        qreal* pRow = m_data[y];
        for (int x = 0; x < m_cols; x++)
            resultSum += pRow[x];
    }
    return resultSum;
}

inline qreal ChartMatrix::sumRow(int index) const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return 0.0;
    }

    if (index < 0 || m_rows <= index)
    {
        Q_ASSERT(false);
        return 0.0;
    }

    qreal sum = 0.0;
    qreal* pRow = m_data[index];
    for (int i = 0; i < m_cols; i++)
        sum += pRow[i];
    return sum;
}

inline qreal ChartMatrix::sumColumn(int index) const
{
    if (isEmpty())
    {
        Q_ASSERT(false);
        return 0.0;
    }

    if (index < 0 || m_cols <= index)
    {
        Q_ASSERT(false);
        return 0.0;
    }

    qreal sum = 0.0;
    for (int i = 0; i < m_rows; i++)
        sum += m_data[i][index];
    return sum;
}

inline qreal* ChartMatrix::operator[](int index)
{
    Q_ASSERT(0 <= index && index < m_rows);
    return m_data[index];
}

inline const qreal* ChartMatrix::operator[](int index) const
{
    Q_ASSERT(0 <= index && index < m_rows);
    return m_data[index];
}

QTITAN_END_NAMESPACE

#endif // QTN_CHARTMATH_H
