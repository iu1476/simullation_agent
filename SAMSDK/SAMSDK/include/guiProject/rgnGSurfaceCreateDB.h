/* -*- mode: c++ -*- */
#ifndef rgnGSurfaceCreateDB_h
#define rgnGSurfaceCreateDB_h

// Begin local includes

#include <SAMDataDialog.h>
#include <SAMNameValidator.h>
//
// Forward declarations
//

class QGroupBox;
class QLabel;
class QRadioButton;
class QLineEdit;
class rgnGSurfaceCreateForm;

class SAMProcedureForm;
class gfwRepository; 
class SAMNameValidator;

//
// Class definition
//

class rgnGSurfaceCreateDB : public SAMDataDialog 
{
    Q_OBJECT

public:

    // Constructor and destructor:
    rgnGSurfaceCreateDB(rgnGSurfaceCreateForm *form, gfwRepository *repState );
    ~rgnGSurfaceCreateDB();

public slots:
    /*
    int CloseDialog(QObject*, uint, void *);
    int CommitData( FXObject *, FXSelector, void *);
    int PopupCB( FXObject *, FXSelector, void *);
    */

public:
    // Interface for populating the widgets in the dialog box:
    void Populate();

private:

    // Interface for popping up the dialog box (replacing AFXDataDialog::
    // flag for populating the dialog box
    void PopUp(const int = 1);

    enum SurfaceType { GEOMETRY, MESH, UNSET };
    mutable SurfaceType surfaceType; // 416, 104

public:
    SurfaceType GetSurfaceType() const;
    QString GetName() const;
    int GetType() const;
    void SetPartType( int typ, bool hasNativeMesh );

    void SetSurfaceName(const QString& name);
    QString MakeDefaultSurfaceName() const;
public slots:
	 void onCmdContinue(int) override;

private:
    // Interface for data access:
    void AddControlArea();

    // Method for checking the validity of the user input name:
    // name to be checked
    bool CheckName(const QString&);

    // Copy constructor and assignment operator with no definitions:
    rgnGSurfaceCreateDB(const rgnGSurfaceCreateDB&);
    rgnGSurfaceCreateDB& operator=(const rgnGSurfaceCreateDB&);
    
    // Methods for returning region-related information:
    // name found in repository
    QString	ObjectNameUsed(const QString&) const;

    enum PartType { GEOM, DISCRETE, MIXED } ;
    PartType partType; // // 420, 105

    // Members for error messages/message formats:

    //QLineEdit *nameText; // 464, 58 TextField for object name input
	SAMNameValidator* nameValidator;
    SAMProcedureForm* formMode;	// 472, 59 associated form mode
    bool nativeMeshFlag; // 496
    gfwRepository *repositoryState; // 504, 63 repository holding the list of surfaces


	QRadioButton* elementFacesRadio;
	QRadioButton* elementEdgesRadio;
	QRadioButton* elementSetsRadio;

};


#endif  // #ifdef rgnGSurfaceCreateDB_h
