/* -*- mode: c++ -*- */
#ifndef shpShape_h
#define shpShape_h

//
// Begin local includes
//
#include <QString>
#include <shpTopology.h>
#include <shpInverseTopoTable.h>
#include <utlLongKey.h>
#include <shpTypes.h>

class shpShape: public shpTopology, public shpInverseTopoTable
{
public:
    shpShape(const QString &label, const LongKey &key );
    virtual ~shpShape();
    const QString &ShapeLabel() const { return shapeLabel; }
    unsigned int ShapeRef() const { return shapeRef; }
    void SetShapeRef( unsigned int ref ) { shapeRef = ref; }
private:
    shpShape(const shpShape& );
    shpShape& operator=( const shpShape&);
    QString  shapeLabel;
    unsigned int shapeRef;  //used for lookup of graphical shape object
};

#endif // #ifndef shpShape_h
