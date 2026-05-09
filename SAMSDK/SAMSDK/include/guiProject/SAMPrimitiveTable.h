#ifndef SAM_PrimitiveTable_h
#define SAM_PrimitiveTable_h

#include <SQTIAPI.h>
#include <QApplication>
#include <QClipboard>
#include <QTableWidget>
#include <QKeyEvent>

class SQTIAPI SAMPrimitiveTable : public QTableWidget
{
    Q_OBJECT
public slots:
    void copy();
	virtual void paste();
    void insertRowBefore();
    void insertRowAfter();
    void deleteRows();
    void clearContents();
    void clearAllContents();
    void clearTable();
	void LCinsertRowBefore();
	void LCinsertRowAfter();

protected:
	void keyPressEvent(QKeyEvent *k);
};


#endif