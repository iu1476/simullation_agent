#ifndef SAMTable_h
#define SAMTable_h

#include <SQTIAPI.h>
#include <QTableWidget>
#include <QApplication>
#include <QClipboard>
#include <QKeyEvent>
#include <QCollator>

class SQTIAPI SAMTable : public QTableWidget
{
    Q_OBJECT

public:
    SAMTable(QWidget* parent = nullptr);
    SAMTable(int rows, int columns, QWidget* parent = nullptr);
	SAMTable(int rows, int columns,
		bool insertDeleteEnabled,
		bool clearRowEnabled,
		QWidget *parent = nullptr);
    virtual ~SAMTable();

public:
    /// Sets the item provider of this object.
    ///< Item provideer.
    void setItemProvider(QObject* ip);

    /// Returns the item provider of this object.
    QObject* getItemProvider() const;

    /// Disables content updating from the item provider.
    /// This method is useful when no updating is desired
    /// in hidden dialogs.
    void disableItemProvider();

    /// Enables content updating from the item provider.
    void enableItemProvider();

	void setInsertDeleteEnabled(bool enabled);
	void setClearRowEnabled(bool enabled);
	// gain state
	bool isInsertDeleteEnabled() const;
	bool isClearRowEnabled() const;

	void showContextMenu(const QPoint& pos);


protected:
    virtual void paintEvent(QPaintEvent* event);

protected:
    /// Fills the table with items from the array string.
    virtual bool setItemsFromArrayString(const QString& arrstr);

private:

    /// Version of the table data.
    uint version; // 696, 174

    /// Provider for the table items.
    QObject* itemProvider; // 704, 88
    bool itemProviderEnabled; // 712, 712

	bool m_insertDeleteEnabled;
	bool m_clearRowEnabled;

	int m_contextMenuRow; 

	void initializeTable(int rows, int columns);
	bool isValidRow(int row) const;
	void updateContextMenuVisibility(QMenu* menu);


signals:
	void rowInserted(int row);

public slots:
	void onCopy();
	virtual void onPaste();
	void onInsertRowBefore();
	void onInsertRowAfter();
	void onDeleteRows();
	void onClearContents();
	void onClearAllContents();
	void onClearTable();
	void onLCinsertRowBefore();
	void onLCinsertRowAfter();

	void onCustomContextMenuRequested(const QPoint& pos);

protected:
	void keyPressEvent(QKeyEvent *k);

};

#endif // !SAMTable_h
