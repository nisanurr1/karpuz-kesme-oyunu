//Nisanur ÇAKIR - 23100011052

#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    baslangic *basla = new baslangic(this);
    basla->show();

    connect(basla, &baslangic::oyunBaslatildi, this, &MainWindow::OyunuBaslat);
    connect(basla,&baslangic::uygulamayi_kapat, this, &MainWindow::Oyunu_kapat);

    //Oyun başlamadan önce hazır olması gerekenler ve zamanlayıcılar...
    // Bilgisayar ekranının boyutunu aldık.
    QScreen *ekran = QGuiApplication::primaryScreen();
    int ekranGenislik = ekran->geometry().width();
    int ekranYukseklik = ekran->geometry().height();

    this->resize(ekranGenislik, ekranYukseklik);
    this->move(0, 0); // Sol üstten başlaması için.

    // Arka planı y=100'den başlattık.
    QLabel *arkaPlan = new QLabel(this);
    arkaPlan->setGeometry(0, 100, ekranGenislik, ekranYukseklik - 100);
    arkaPlan->setPixmap(QPixmap(":/background/back.jpg"));
    arkaPlan->setScaledContents(true);

    // Sayaç Label'ı
    sayacLabel = new QLabel(this);
    sayacLabel->setGeometry(20, 20, 200, 40);
    sayacLabel->setStyleSheet("font-size: 30px; font-weight: bold; color: black;");
    sayacLabel->setText("Süre: 30");
    sayacLabel->raise();

    // Sağdaki bilgiler için Label
    bilgiLabel = new QLabel(this);
    bilgiLabel->setGeometry(1000, 2, 550, 100);
    bilgiLabel->setStyleSheet("font-size: 30px; font-weight: bold; color: black;");
    bilgiLabel->setText("Kesilen Karpuz Sayısı: 0"
                        "\nKaçırılan Karpuz Sayısı: 0");

    // Sol üstteki sayaç için zamanlayıcı.
    sayacZamanlayici = new QTimer(this);
    QObject::connect(sayacZamanlayici, &QTimer::timeout, this, &MainWindow::GeriyeSay);

    // Karpuz oluşturma zamanlayıcısı.
    genelZamanlayici = new QTimer(this);
    connect(genelZamanlayici, &QTimer::timeout, this, &MainWindow::Karpuz_olustur);
    genelZamanlayici->start(580); // Her 580 ms'de karpuz oluşacak

    // Oyunu durdurma zamanlayıcısı.
    //Burada başlatmıyoruz çünkü başşlangıç ekranında oyuna henüz başlamadan timer aktif olmuş oluyor.
    //Bu da başlangıç ekranında ne kadar kalırsak oyun süremizden bir o kadar gittiğini gösteriyor.
    oyunDurmaZamanlayici = new QTimer(this);
    connect(oyunDurmaZamanlayici, &QTimer::timeout, this, &MainWindow::Oyunu_durdur);

}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::OyunuBaslat()
{
    this->show();  // MainWindow’u göster

    kesilmis_karpuz_sayisi = 0;
    kacirilan_karpuz_sayisi = 0;

    sayacLabel->setText("Süre: 30");
    bilgiLabel->setText("Kesilen Karpuz Sayısı: 0\nKaçırılan Karpuz Sayısı: 0");

    //Oyunu başlat butonuna bastıktan sonra zamanlayıcıları aktif ediyoruz.
    sayacZamanlayici->start(1000);       // Başlata bastıktan sonra 1 saniyede bir çalışsın.
    genelZamanlayici->start(500);        // Başlata bastıktan sonra karpuz oluşturma başlasın.
    oyunDurmaZamanlayici->start(30000); // 30 saniye sonra oyun bitecek şekilde zamanlayıcı buradan başlayacak. Constructor'da açıkladım.
}
void MainWindow::Oyunu_kapat()
{
    qApp->quit();
}


void MainWindow::Karpuz_olustur()
{

    QStringList satirlar;
    QFile file("C:/Users/cakir/Desktop/23100011052_/build/konumlar.txt");

    if (!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "Konum dosyası açılmadı!";
        return;
    }

    QTextStream icerik(&file);
    while (!icerik.atEnd())
    {
        QString satir = icerik.readLine();
        satirlar.append(satir);
    }
    file.close();

    if (!satirlar.isEmpty())
    {
        int rastgeleIndex = QRandomGenerator::global()->bounded(satirlar.size());
        QStringList konum_parametreleri = satirlar[rastgeleIndex].split(" ");

        if (konum_parametreleri.size() == 2)
        {
            int x = konum_parametreleri[0].toInt();
            int y = konum_parametreleri[1].toInt();

            QPushButton *karpuz_button = new QPushButton(this);
            karpuz_button->setIcon(QIcon(":/background/karpuz.png"));
            karpuz_button->setIconSize(QSize(65, 65));
            karpuz_button->setStyleSheet("QPushButton { background: transparent; border: none; }");
            karpuz_button->setGeometry(x, y, 65, 65);
            karpuz_button->show();

            // Her karpuz için bir zamanlayıcı oluştur
            QTimer *zamanlayici = new QTimer(this);
            connect(zamanlayici, &QTimer::timeout, [this, karpuz_button, zamanlayici]()
            {
                //Karpuzlar hareket ederken aynı zamanda hareket eden karpuz ekranın alt sınırını aşmış mı diye kontrol edilecek.
                //Buna göre kaçırılmış karpuz sayısı hesaplanacak
                int yeniY = karpuz_button->y() + 1;

                if (yeniY > this->height()) //MainMindowun yüksekliğinden büyük mü kontrolü.
                {
                    kacirilan_karpuz_sayisi++;
                    bilgiLabel->setText("Kesilen Karpuz Sayısı: <font color='green'>" + QString::number(kesilmis_karpuz_sayisi) + "</font>" +
                                        "<br>Kaçırılan Karpuz Sayısı: <font color='red'>" + QString::number(kacirilan_karpuz_sayisi) + "</font>");
                    zamanlayici->stop();
                    karpuz_button->deleteLater();
                    return;
                }
                karpuz_button->setGeometry(karpuz_button->x(), karpuz_button->y() + 1,
                                           karpuz_button->width(), karpuz_button->height());


            });
            zamanlayici->start(7); // Her karpuz 1 ms'de 7 kez aşağı insin

            // Listeye sırayla eklensin.
            karpuzlar.append(karpuz_button);
            timers.append(zamanlayici);

            int index = karpuzlar.size() - 1;

            //Burada karpuz butonuna tıkladıktan sonra karpuzlar listesinden tıklanan karpuzun bulunduğu index alınarak fotoğrafını değiştiriyoruz.
            //Aynı zamanda timer'ını siliyoruz. 3sn sonra da yok olması için yeni bir timer oluşturuyoruz.

            connect(karpuz_button, &QPushButton::clicked, [this, index]()
            {
                kesilmis_karpuz_sayisi += 1;
                bilgiLabel->setText("Kesilen Karpuz Sayısı: <font color='green'>" + QString::number(kesilmis_karpuz_sayisi) + "</font>" +
                                    "<br>Kaçırılan Karpuz Sayısı: <font color='red'>" + QString::number(kacirilan_karpuz_sayisi) + "</font>");

                karpuzlar[index]->setIcon(QIcon(":/background/kesik_karpuz.png"));

                if (index < timers.size())
                {
                    timers[index]->stop();
                }

                QTimer *kaybol = new QTimer(this);
                connect(kaybol, &QTimer::timeout, this, [this, index, kaybol]()
                {
                    if (index < karpuzlar.size())
                    {
                        karpuzlar[index]->deleteLater();
                    }
                    kaybol->deleteLater(); // Timer'ı da temizle
                });
                kaybol->start(3000);

            });
        }
    }
}

void MainWindow::Oyunu_durdur()
{
    if (genelZamanlayici)
    {
        genelZamanlayici->stop();
    }

    for (QTimer *timer : timers)
    {
        timer->stop();
    }

    QFile skorlar("C:/Users/cakir/Desktop/23100011052_/build/skorlar.txt");
    if (!skorlar.open(QIODevice::ReadOnly))
    {
        qDebug() << "Skor dosyası açılmadı!";
        return;
    }

    QStringList skor_satirlar;
    QTextStream icerik(&skorlar);
    while (!icerik.atEnd())
    {
        QString satir = icerik.readLine();
        skor_satirlar.append(satir);
    }
    skorlar.close();

    if (!skor_satirlar.isEmpty())
    {
        int max_skor = skor_satirlar[0].toInt();
        for (int i = 1; i < skor_satirlar.size(); i++)
        {
            int skor = skor_satirlar[i].toInt();
            if (skor > max_skor)
            {
                max_skor = skor;
            }
        }
        enb_skor = max_skor;

        if (kesilmis_karpuz_sayisi >= enb_skor)
        {
            skor_mesaj = "Tebrikler Maximum Skor Sizde!";
            en_ust_skor = kesilmis_karpuz_sayisi;
        }
        else
        {
            skor_mesaj = "Maximum Skoru Geçemediniz!";
            en_ust_skor = enb_skor;
        }
    }

    // Yeni skoru dosyaya kaydet
    QFile skorYaz("skorlar.txt");
    if (skorYaz.open(QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&skorYaz);
        out << kesilmis_karpuz_sayisi << "\n";
        skorYaz.close();
    }

    QString mesaj = "Oyun Bitti! " + skor_mesaj +
                    "\nKesilen karpuz sayısı: " + QString::number(kesilmis_karpuz_sayisi) +
                    "\nKaçırılan karpuz sayısı: " + QString::number(kacirilan_karpuz_sayisi) +
                    "\nMaximum Skor: " + QString::number(en_ust_skor);

    int cevap = QMessageBox::information(this, "Bilgi Mesajı", mesaj);

    if (cevap == QMessageBox::Ok) {
        qApp->quit();  // Uygulamayı kapatmak için.
    }

}

void MainWindow::GeriyeSay() //Sol üst köşedeki süre için zamanlayıcı.
{
    kalanSure--;
    sayacLabel->setText("Süre: <font color='blue'>" + QString::number(kalanSure));

    if (kalanSure <= 0)
    {
        sayacZamanlayici->stop(); //Süre bittiği için sayacı durduruyoruz.
    }
}

