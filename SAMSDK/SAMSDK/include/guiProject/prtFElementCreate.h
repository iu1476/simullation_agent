/* -*- mode: c++ -*- */
#ifndef prtFElementCreate_h
#define prtFElementCreate_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFFeature.h>

//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFElementCreate : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFElementCreate(
        uint pagenum,
        ftrFeatureList* fl,
        QString elementType,
        QString nodeLabels,
        int elementLabel,
        bool intersectNodes,
        double intersectTolerance);

    prtFElementCreate(const prtFElementCreate&);
    virtual ~prtFElementCreate();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

protected:

private:

    bmeMesh*  _mesh;
    bool      _ok;
    QString _elementType;
    QString _nodeLabels;
    int _elementLabel;
    bool _intersectNodes;
    double _intersectTolerance;

public:

    prtFElementCreate(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    bool isPointOnSegment(QVector<float>point, QVector<float>point1, QVector<float>point2, double intersectTolerance);
    QVector<int> getIntersectNodes(ftrFeatureList* fl, int label1, int label2, double intersectTolerance);
    int createIntersectingNode(ftrFeatureList* fl, int label1, int label2, int label3, int label4, double* point, double intersectTolerance = 0.0009144);
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFElementCreate> prtFElementCreateAC;

#endif  // #ifdef prtFElementManager_h