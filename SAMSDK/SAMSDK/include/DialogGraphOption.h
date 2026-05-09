#ifndef DIALOGGRAPHOPTION_H_
#define DIALOGGRAPHOPTION_H_

//#include "SelfDefObject/QFDialog.h"
#include <QDialog>


namespace Ui
{
	class GraphOptionDialog;
}


namespace Setting
{
	class GraphOption;

	class GraphOptionDialog : public QDialog
	{
		Q_OBJECT

	public:
		GraphOptionDialog(QWidget* mainwindow, GraphOption* option);
		~GraphOptionDialog();

	signals:
		void updateGraph();

		private slots:
		void on_out_OkButton_clicked();
		void on_out_ApplyButton_clicked();
		void on_out_CancelButton_clicked();

	private:
		void accept() override;
		void init();

	private:
		Ui::GraphOptionDialog* _ui{};
		QWidget* _mainWindow{};
		GraphOption* _graphOption{};
	};


}




#endif
