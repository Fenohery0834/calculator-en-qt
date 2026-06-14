#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <cmath>

QT_BEGIN_NAMESPACE
namespace Ui { class Calculatrice; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDigit();
    void onOperator();
    void onEqual();
    void onClear();
    void onPercent();
    void onParenthese();

private:
    Ui::Calculatrice *ui;
    double  m_stored = 0;
    QString m_op     = "";
    bool    m_next   = false;
};

#endif // MAINWINDOW_H
