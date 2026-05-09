/* -*- mode: c++ -*- */
#ifndef edtGOpeningMeshDB_h
#define edtGOpeningMeshDB_h

// Includes

// Begin local includes

#include <SAMDataDialog.h>
#include <rgnCTypes.h>
#include <rgnCSetType.h>
#include <SAMDoubleLineEdit.h>

// Forward declaration
class QSpinbox;
class QCheckBox;
class QRadioButton;
class QGroupBox;

class edtGOpeningMeshForm;

// Class definition
class edtGOpeningMeshDB : public SAMDataDialog
{
	Q_OBJECT
public:

	// Constructor and destructor:
	edtGOpeningMeshDB(edtGOpeningMeshForm* form);
	~edtGOpeningMeshDB();

	int getShapeSelection() const;
	double getRadius() const;
	double getHeigth() const;
	double getLength() const;

	int getEdgeLayers()const;
	double getMeshSize() const;
	int getRange()const;
	
	void Populate();

private:
	// Copy constructor and assignment operator with no definitions:
	edtGOpeningMeshDB(const edtGOpeningMeshDB&);

	void AddToControlArea();

	QSpinBox *edgeLayers;
	QSpinBox *rangeBox;

	QRadioButton *circleRadio;
	QRadioButton *manholeRadio;
	QRadioButton *rectangleRadio;
	QRadioButton *roundedRectRadio;
	QGroupBox *radioButtonGroup;
	QGroupBox *circleGroupBox;
	QGroupBox *manholeGroupBox;
	QGroupBox *rectangleGroupBox;
	QGroupBox *roundedRectGroupBox;

	SAMDoubleLineEdit* radius_circle;

	SAMDoubleLineEdit* radius_manhole;
	SAMDoubleLineEdit* length_manhole;

	SAMDoubleLineEdit* height_rectangle;
	SAMDoubleLineEdit* length_rectangle;

	SAMDoubleLineEdit* radius_roundedRect;
	SAMDoubleLineEdit* height_roundedRect;
	SAMDoubleLineEdit* length_roundedRect;

	SAMDoubleLineEdit* meshSize;

	QGroupBox* shapeSelectionGroup();
	QGroupBox* createCircleGroup();
	QGroupBox* createManholeGroup();
	QGroupBox* createRectangleGroup();
	QGroupBox* createRoundedRectGroup();

private:
	const QString borderColor = "#C0C0C0";

public:

	edtGOpeningMeshForm* openingMeshForm;

public slots:

	void PositiveValueChanged();
	void onCmdContinue(int) override;
	void onRadioButtonClicked();

};
#endif  