#ifndef BASLANGIC_H
#define BASLANGIC_H

#include <QMainWindow>
#include <QFile>
#include <QTextStream>
#include <QPushButton>
#include <QIcon>
#include <QDebug>
#include <QMessageBox>
#include <QScreen>      // ekran bilgisi için
#include <QLabel>

namespace Ui
{
class baslangic;
}

class baslangic : public QMainWindow
{
    Q_OBJECT

public:
    explicit baslangic(QWidget *parent = nullptr);
    ~baslangic();
signals:
    void oyunBaslatildi();
    void uygulamayi_kapat();

private slots:
    void on_OyunuBaslat_clicked();
    void on_Cikis_clicked();

private:
    Ui::baslangic *ui;
};

#endif // BASLANGIC_H
