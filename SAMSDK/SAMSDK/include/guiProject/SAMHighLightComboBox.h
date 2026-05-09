/* -*- mode: c++ -*- */
#ifndef SAMHighLightComboBox_h
#define SAMHighLightComboBox_h


// Begin local includes 

#include <SVAGMODGAPI.h>
#include <SAMRefComboBox.h>
#include <QString>


// Forward declarations
class QString;


class SVAGMODGAPI SAMHighLightComboBox : public SAMRefComboBox
{
    Q_OBJECT

public:
    /// Constructor.
    SAMHighLightComboBox(
        int setType,
        QWidget* parent = nullptr, ///< 父窗口部件  
        int ncols = 1,             ///< 组合框中的列数  
        int nvis = 0               ///< 组合框中可见项的数量  
    );

    /// Destructor.
    ~SAMHighLightComboBox();


	static void SetGlobalHighlightedRegion(const QString& regionName);
	static QString generateHighlightCommand(const QString& modelName, const QString& regionName, bool highlight);
	static void ClearGlobalHighlightedRegion();
public:
    void setRegionType(int);
    void clearHighLightSet();

    void unRegister();
private slots:
   void onCurrentIndexChanged(int);

private:
    int                 highLightType;                //0:set,1:surface

	static QString currentHighlightedRegion;
};

#endif  // SAMHighLightComboBox_h