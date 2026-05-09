#ifndef SAMNameValidator_H
#define SAMNameValidator_H

#include <QWidget>
#include <QLineEdit>
#include <QString>
#include <QVBoxLayout>

class SAMNameValidator : public QWidget {
	Q_OBJECT

public:
	explicit SAMNameValidator(QWidget* parent = nullptr);

	QString GetName() const;
	void SetName(const QString& name);
	bool CheckName(const QString& name) const;
	QLineEdit* GetLineEdit() const;

signals:
	void textChanged(const QString&);

private:
	QLineEdit* nameLineEdit;


private slots:	
	void setText(const QString& text);
};

#endif // SAMNameValidator_H
