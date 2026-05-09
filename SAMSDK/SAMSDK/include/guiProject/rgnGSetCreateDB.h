/* -*- mode: c++ -*- */
#ifndef rgnGSetCreateDB_h
#define rgnGSetCreateDB_h

// Includes

// Begin local includes

#include <gfwCreateDB.h>
#include <rgnCTypes.h>
#include <rgnCSetType.h>

// Forward declarations
class QLabel;
class QGroupBox;
class QRadioButton;
class QButtonGroup;
class rgnGRegionCreateForm;


// Class definition
class rgnGSetCreateDB : public gfwCreateDB
{
    Q_OBJECT
public:

    // Constructor and destructor:
    rgnGSetCreateDB(rgnGRegionCreateForm&, QObject* nameTgt);
    ~rgnGSetCreateDB();

    void SetPartType(int typeFlag, bool hasNativeMesh);
    rgnCSetType GetSetType() const;
    void Populate();

public slots:
    void onSetTypeChanged(int idx);

private:
    // Copy constructor and assignment operator with no definitions:
    rgnGSetCreateDB(const rgnGSetCreateDB&);
    rgnGSetCreateDB& operator=(const rgnGSetCreateDB&);

    ////////////////////////////////////////////////////////////////
    // Virtual methods overriden from the base class(es)

    // Methods for creating the control area of the dialog box:
    void AddToControlArea();
    void SetSetType() const;

    virtual void show();

    //////////////////////////////////////////////////////////////////////////
    // Data members

    //////////////////////////////////////////
    // Widgets for layout of dialog box
    QLabel* geomTypeLabel;
    QGroupBox* meshTypeFrame;
    QGroupBox* mixedTypeFrame;
    QRadioButton* meshNodeRadioBox;
    QRadioButton* meshElemRadioBox;
    QRadioButton* mixedRadioBox;
    QButtonGroup* containerGroup;
    /////////////////////////////////
    // Members related to set/Part type

    mutable rgnCSetType setType; // 472, 118 Enum for Set type (GEOM,NODE,ELEM)
    rgnCPartAssyType partType;   // 476, 119 Enum for Part type (GEOMETRY,MESH...)
    bool nativeMeshFlag; // 480 Flag for warning about native mesh sets

};
#endif  // #ifdef rgnGSetCreateDB_h