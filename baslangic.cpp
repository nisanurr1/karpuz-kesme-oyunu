#include "baslangic.h"
#include "ui_baslangic.h"

baslangic::baslangic(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::baslangic)
{
    ui->setupUi(this);

    // Bilgisayar ekranının boyutunu aldık.
    QScreen *ekran = QGuiApplication::primaryScreen();
    int ekranGenislik = ekran->geometry().width();
    int ekranYukseklik = ekran->geometry().height();

    this->resize(ekranGenislik, ekranYukseklik);
    this->move(0, 0); // Sol üstten başlaması için.

    QLabel *arkaPlan = new QLabel(this);
    arkaPlan->setPixmap(QPixmap(":/background/baslangic_background.jpg"));
    arkaPlan->setScaledContents(true);
    arkaPlan->setGeometry(0, 0, this->width(), this->height());
    arkaPlan->lower(); // Tüm diğer bileşenlerin altında kalsın

    //ui'daki butonlar
    QPushButton *OyunuBaslatma_btn = new QPushButton("Oyunu Başlat!", this);

    OyunuBaslatma_btn->setIconSize(QSize(80, 80));
    OyunuBaslatma_btn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 22px; "
                                     "font-weight: bold; font-family: 'Comic Sans MS'; border: none; border-radius: 18px; }");
    OyunuBaslatma_btn->setGeometry(220, 520, 200, 80);
    OyunuBaslatma_btn->show();

    QPushButton *cikis_btn = new QPushButton("Oyundan Çık!", this);

    cikis_btn->setIconSize(QSize(80, 80)); // Simge boyutunu da büyüttük
    cikis_btn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 22px;"
                             " font-weight: bold; font-family: 'Comic Sans MS'; border: none; border-radius: 18px; }");
    cikis_btn->setGeometry(220, 610, 200, 80);
    cikis_btn->show();

    connect(OyunuBaslatma_btn, &QPushButton::clicked, this, &baslangic::on_OyunuBaslat_clicked);
    connect(cikis_btn, &QPushButton::clicked, this, &baslangic::on_Cikis_clicked);
}

baslangic::~baslangic()
{
    delete ui;
}
void baslangic::on_OyunuBaslat_clicked()
{
    emit oyunBaslatildi();  // emit ile oyunun başlatıldığı sinyalini bildiriyoruz.
    this->close();          // Oyuna geçmek için başlangıç ekranını close ediyoruz.
}

void baslangic::on_Cikis_clicked()
{
    qApp->quit();
}

