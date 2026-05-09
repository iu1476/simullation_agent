/* -*- mode: c++ -*- */
#ifndef ubiColorPlateDB_h
#define ubiColorPlateDB_h

// Begin local includes
#include <SAMDataDialog.h>
#include <SAMStringKeyword.h>
// Forward declarations
class SAMSymConstKeyword;
class QTabItem;
class QTextEdit;
class QLineEdit;
class QSlider;
class ubiDescriptionEditorDB;
class ubiGraphicsOptionsDB;

class ubiColorPlateDB : public SAMDialog
{
    Q_OBJECT

public slots:
    int onCmdShowTip(void*);
    int onUpdTipDb(void*);
    int onCmdEditDescription(void*);
    int onUpdDescription(void*);

    virtual void onActionButtonClicked(int);
private slots:
	void	SilderValusChanged();
	void	LineEditValusChanged();

public:
    /// Constructor.
    ubiColorPlateDB(ubiGraphicsOptionsDB* widget);

    /// Destructor.
    ~ubiColorPlateDB();

public:
    void				setSliderValues(int, int, int);
    QVector<int>		getValue();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiColorPlateDB(const ubiColorPlateDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiColorPlateDB& operator=(const ubiColorPlateDB&);

protected:
    // Special gui handling
    virtual void processUpdates();

    // Data members
    ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor

    QTextEdit* colorDisplay;

    QVector<int> rgbColor{ 0,0,0 };

    QLineEdit* redLineEdit;
    QLineEdit* greenLineEdit;
    QLineEdit* blueLineEdit;

    QSlider* RedSilder;
    QSlider* GreenSilder;
    QSlider* BlueSilder;
};

#endif  // ubiImportBdfFileDB_h