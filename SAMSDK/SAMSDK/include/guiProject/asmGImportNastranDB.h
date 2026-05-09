#ifndef asmGImportNastranDB_h
#define asmGImportNastranDB_h

// Begin Local Includes
#include <QString>
#include <cowListInt.h>
#include <modGQCDialog.h>
#include <omuPrimTuple.h>

// Forward declarations
class asmGImportNastranForm;
class asmGNastranElementTypeDB;
class QComboBox;
class QLineEdit;
class QCheckBox;

class asmGImportNastranDB : public modGQCDialog
{
    Q_OBJECT

public:
    asmGImportNastranDB(asmGImportNastranForm*);
    ~asmGImportNastranDB();

    void SetValues(omuPrimTuple&);
    void GetUserData(omuPrimTuple&);

    void RetrieveEO(const QString &, const QString &);
    bool AreDataComplete() const;

public slots:

protected:
    int okBtnPressed();

private:
    void AddControlArea();
    void setDefaultState();


    asmGImportNastranForm *m_fmImportNastran;

    // file/model selection
    QLineEdit* m_tfFileName;
    QLineEdit* m_tfModelName;

    // element mappings
    // translation options
    QComboBox* CBARValue;
    QComboBox* CTRIValue;
	QComboBox* CQUADValue;
    QComboBox* CHEXA8Value;
	QCheckBox* attributeCheckBox;
};

#endif
