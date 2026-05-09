/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeCreateForm_h
#define kamGAmplitudeCreateForm_h

//
// Includes
//

// Begin local includes
#include <gfwCreateManagedForm.h>

//
// Forward declarations
//

class SAMGuiObjectManager;
class gfwEditorDB;
class gfwRepository;
class kamGAmplitudeCreateDB;
class kamGAmplitudeCreateTabularDB;
class kamGAmplitudeCreateSpectrumDB;
//
// Class definition
//

class kamGAmplitudeCreateForm : public gfwCreateManagedForm
{
    friend class kamGAmplitudeCreateDB;
    Q_OBJECT

public:
    // Constructor and destructor:
    kamGAmplitudeCreateForm(SAMGuiObjectManager* owner, gfwRepository* repo);
    ~kamGAmplitudeCreateForm();

private:
    // Copy constructor and operators with no definitions:
    kamGAmplitudeCreateForm(const kamGAmplitudeCreateForm&);
    kamGAmplitudeCreateForm& operator=(const kamGAmplitudeCreateForm&);

public:
    // Inherited virtual methods for mode management:
    virtual SAMDialog* getFirstDialog();
    virtual SAMDialog* getNextDialog(SAMDialog*);

	QString lastSelectedRegion() { return m_lastSelectedRegion; }

private:
	QString m_lastSelectedRegion = "";
};
#endif  // #ifdef kamGAmplitudeCreateForm_h