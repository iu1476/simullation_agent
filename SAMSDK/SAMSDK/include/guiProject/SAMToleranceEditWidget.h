/* -*- mode: c++ -*- */
#ifndef SAMSAMToleranceEditWidget_h
#define SAMSAMToleranceEditWidget_h

//
// Includes
#include <QWidget>
#include <QRegularExpression>

class QCheckBox;
class QLineEdit;

class SAMToleranceEditWidget : public QWidget
{
	Q_OBJECT
public:
	explicit SAMToleranceEditWidget(QWidget *parent = nullptr);

	/* 读取状态/数值 */
	bool   mergeEnabled() const;
	double tolerance()    const;

	/* 设置数值/状态 */
	void setMergeEnabled(bool on);
	void setTolerance(double val);

	/* 单独控制可用性 */
	void setMergeControlEnabled(bool on);
	void setToleranceControlEnabled(bool on);
	void setEnabled(bool on);

signals:
	void stateChanged(bool on);   // 任意控件变化 → true
	void valueChanged(double value); 

private slots:
	void onMergeChanged(bool);
	void onTextChanged(const QString &);
	void onEditingFinished();   // 编辑结束检查


private:
	QCheckBox *m_merge = nullptr;
	QLineEdit *m_edit = nullptr;

	QRegularExpression m_rx;
	const QString m_default = "0.005";
};

#endif // SAMSAMToleranceEditWidget_H