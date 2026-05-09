/* -*- mode: c++ -*- */
#ifndef ubiViewCutManagerDB_h
#define ubiViewCutManagerDB_h

// Begin local includes
#include <SAMDataDialog.h>
// Forward declarations
class QRadioButton;
class QLineEdit;
class QLabel;
class QSlider;
class ubiDescriptionEditorDB;
class ubiViewCutManagerForm;

class ubiViewCutManagerDB : public SAMDataDialog
{
    Q_OBJECT

public slots:
    int onCmdShowTip(void*);
    int onUpdTipDb(void*);
    int onCmdEditDescription(void*);
    int onUpdDescription(void*);

private slots:
    void	planTypeChange();
    void	silderValusChanged();
    void	lineEditValusChanged();

public:
    /// Constructor.
    ubiViewCutManagerDB(ubiViewCutManagerForm* form);

    /// Destructor.
    ~ubiViewCutManagerDB();

public:
    void	activeCutPlane();
    void	setCurrentModelBBox(double* bbox);

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiViewCutManagerDB(const ubiViewCutManagerDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiViewCutManagerDB& operator=(const ubiViewCutManagerDB&);

protected:
    // Special gui handling
    virtual void processUpdates();

    // Data members
    ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor

    QRadioButton* X_RadioButton;
    QRadioButton* Y_RadioButton;
    QRadioButton* Z_RadioButton;

    QButtonGroup* typeRadioButtonGroup;

    QLabel* positionLabel;
    QLineEdit* positionEdit;

    QLabel* maxLabel;
    QLabel* minLabel;
    QSlider* positionSilder;

    int	planeType;
    double	boundingBox[6];

    double	Xcoord;
    double	Ycoord;
    double	Zcoord;
};

#endif  // ubiImportBdfFileDB_h