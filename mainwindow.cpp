#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cmath>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::Calculatrice)
{
    ui->setupUi(this);

    // Chiffres et point
    for (QPushButton *b : {ui->pushButton_0, ui->pushButton_1,
                           ui->pushButton_2, ui->pushButton_3,
                           ui->pushButton_4, ui->pushButton_5,
                           ui->pushButton_6, ui->pushButton_7,
                           ui->pushButton_8, ui->pushButton_9,
                           ui->pushButton_dot})
        connect(b, &QPushButton::clicked, this, &MainWindow::onDigit);

    // Operateurs
    for (QPushButton *b : {ui->pushButton_add, ui->pushButton_sub,
                           ui->pushButton_mul, ui->pushButton_div})
        connect(b, &QPushButton::clicked, this, &MainWindow::onOperator);

    // = et C
    connect(ui->pushButton_equal, &QPushButton::clicked, this, &MainWindow::onEqual);
    connect(ui->pushButton_clear, &QPushButton::clicked, this, &MainWindow::onClear);

    // Fonctions scientifiques
    connect(ui->pushButton_percent,&QPushButton::clicked, this, &MainWindow::onPercent);
    connect(ui->pushButton_part1,   &QPushButton::clicked, this, &MainWindow::onParenthese);
    connect(ui->pushButton_part2,   &QPushButton::clicked, this, &MainWindow::onParenthese);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::onDigit()
{
    QString digit = qobject_cast<QPushButton*>(sender())->text();
    if (m_next) {
        ui->label->setText(ui->label->text() + digit);
        m_next = false;
    } else {
        QString cur = ui->label->text();
        if (digit == "." && cur.contains(".")) return;
        if (cur == "0") cur = digit;
        else cur += digit;
        ui->label->setText(cur);
    }
}

void MainWindow::onOperator()
{
    QString cur = ui->label->text();
    m_stored = cur.toDouble();
    m_op     = qobject_cast<QPushButton*>(sender())->text();
    ui->label->setText(cur + " " + m_op + " ");
    m_next   = true;
}

void MainWindow::onEqual()
{
    if (m_op.isEmpty()) return;
    QString texte = ui->label->text().trimmed();
    QStringList parties = texte.split(" ");
    double b = parties.last().toDouble();
    double r = 0;

    if (m_op == "+") r = m_stored + b;
    if (m_op == "-") r = m_stored - b;
    if (m_op == "×") r = m_stored * b;
    if (m_op == "÷") r = (b != 0) ? m_stored / b : 0;
    if (m_op == "x^y") r = pow(m_stored, b);
    if (m_op == "%") r = fmod(m_stored, b);
    ui->label->setText(QString::number(r, 'g', 12));
    m_op   = "";
    m_next = false;
}

void MainWindow::onClear()
{
    ui->label->setText("0");
    m_stored = 0;
    m_op     = "";
    m_next   = false;
}

void MainWindow::onPercent()
{
    QString cur = ui->label->text().trimmed();
    m_stored = cur.toDouble();
    m_op = "%";
    ui->label->setText(cur + " % ");
    m_next = true;
}


void MainWindow::onParenthese()
{
    QString par = qobject_cast<QPushButton*>(sender())->text();
    QString cur = ui->label->text();
    if(cur == "0") cur = par;
    else cur += par;
    ui->label->setText(cur);
}
