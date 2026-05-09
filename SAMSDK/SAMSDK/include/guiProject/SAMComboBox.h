#ifndef SAMComboBox_h
#define SAMComboBox_h

#include <SQTIAPI.h>
#include <cowListString.h>
#include <QComboBox>

class SQTIAPI SAMComboBox : public QComboBox
{
	Q_OBJECT
public:
	explicit SAMComboBox(QWidget* parent = nullptr);
	~SAMComboBox();

public:

	/// Returns the strings in the list.
	cowListString getListStrings() const;

	/// Sets the strings in the list.
	///< Sequence of strings.
	void setListStrings(const cowListString&);

};

#endif