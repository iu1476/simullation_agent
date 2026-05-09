#ifndef edtGCornerBracketDB_h
#define edtGCornerBracketDB_h
#include <SAMDataDialog.h>
#include <rgnCTypes.h>
#include <rgnCSetType.h>

// Forward declarations
class QGridLayout;
class QGroupBox;
class QLabel;
class QLineEdit;
class QCheckBox;
class QComboBox;
class edtGCornerBracketForm;
class QTextEdit;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QFrame;
class omuPrimTuple;
class SAMComboBox;

class edtGCornerBracketDB : public SAMDataDialog
{
	Q_OBJECT

public:
	edtGCornerBracketDB(edtGCornerBracketForm* form);
	~edtGCornerBracketDB();
	QWidget* mainWidget;
	QLabel* SolutionLabel;
	SAMComboBox* nameCombo;

	QPushButton* OKBtn;
	QPushButton* CancelBtn;


	//选点坐标组
	QGroupBox* SelPointGroup;
	QLineEdit* CornerCenterNodeEdit;
	QLineEdit* CircleRadiusEdit;
	//突起参数组
	QGroupBox* ParameterGroup;
	QLineEdit* XHeightEdit;
	QLineEdit* YHeightEdit;
	QLineEdit* XLengthEdit;
	QLineEdit* YLengthEdit;
	//Positive radius arc
	QGroupBox* ThemeGroup;

	//Negative radius arc
	QGroupBox* NegativeRadiusGroup;
	QLineEdit* StPointInRadiusEdit;
	QLineEdit* EndPointInRadiusEdit;
	QLineEdit* MidPointInPlaneEdit;

	//two arcs
	QGroupBox* TwoArcsGroup;
	QGroupBox* TPGroup;
	QLineEdit* StartPointEdit;
	QLineEdit* MidPointEdit;
	QLineEdit* EndPointEdit;
	QLineEdit* StartHeightEdit;
	QLineEdit* StartLengthEdit;

	//Parabola


	//选点坐标组
	QGroupBox* ParaSelPointGroup;
	QLineEdit* CornerCenterNodePara;
	QLineEdit* CircleCenterPara;
	//突起参数组
	QGroupBox* ParaParameterGroup;
	QLineEdit* XHeightPara;
	QLineEdit* YHeightPara;
	QLineEdit* XLengthPara;
	QLineEdit* YLengthPara;


	QGroupBox* ParabolaGroup;
	QFrame* ParabolaWidget;
	//QLabel* CurvatureLabel;
	QLineEdit* CurvatureEdit;
	
	int GetCurrentIndex();
	double circleRadius();
	double tubeSizesL1()const;
	double tubeSizesL2()const;
	double tubeSizesL3()const;
	double tubeSizesL4()const;

	
	double StartHeightSize()const;
	double StartLengthSize()const;

	QString circleCenter();
	double ParaSizesL1()const;
	double ParaSizesL2()const;
	double ParaSizesL3()const;
	double ParaSizesL4()const;

public: 
	void AddControlArea();
	void SetData(omuPrimTuple);

private:
	QGroupBox* generateTypeGroup();
	QGroupBox* generatePositiveRadiusArcGroup();
	QGroupBox* generateNegativeRadiusArcGroup();
	QGroupBox* generateTPArcGroup();
	QGroupBox* generateTwoArcsGroup();
	QGroupBox* generateParameterGroup();
	QGroupBox* generateParabolaGroup();
	QGroupBox* generateSelPointGroup();
	QGroupBox* generateSelPointParabolaGroup();
	QGroupBox* generateParameterParabolaGroup();

signals:
	/*void currentIndexChanged(int index);*/

public slots:
	void PositiveValueChanged();
	
	void changeGroup(int);

private slots:
	void onCmdContinue(int) override;

public:

	int TypeID;
	double CircleRadius;
	QString ParaCircleCenter;

	QString text1;
	edtGCornerBracketForm * positiveRadiusForm;
};
#endif