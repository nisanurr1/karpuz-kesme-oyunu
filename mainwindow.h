// Nisanur Çakır - 23100011052

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QTextStream>
#include <QPushButton>
#include <QIcon>
#include <QDebug>
#include <QMessageBox>
#include <QTimer>
#include <QPalette>
#include <QRandomGenerator>
#include <QScreen>
#include <QLabel>

#include <baslangic.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void Karpuz_olustur();      // Karpuz butonlarını oluşturur
    void Oyunu_durdur();        // Oyunu durdurur ve skoru gösterir ve max skor hakkında kullanıcıyı bilgilendirir.
    void GeriyeSay();           // Süreyi her saniye bir azaltır ve oyunun sol üstündeki Label'da gösterir.

public slots:
    void OyunuBaslat();         // Başlangıç ekranından oyunu başlatır
    void Oyunu_kapat();         // Başlangıç ekranından çıkış yapar

private:
    Ui::MainWindow *ui;

    QList<QPushButton*> karpuzlar;     // Ekrandaki karpuz butonları
    QList<QTimer*> timers;             // Her karpuz için düşme zamanlayıcıları

    QTimer *genelZamanlayici;          // Karpuz oluşturma zamanlayıcısı
    QTimer *oyunDurmaZamanlayici;      // 30 saniye sonunda oyunu durdurur
    QTimer *sayacZamanlayici;          // Süre göstergesini günceller

    QLabel *sayacLabel;                // Süre göstergesi (sol üst)
    QLabel *bilgiLabel;                // Skor bilgisi (sağ üst)

    int kesilmis_karpuz_sayisi = 0;    // Kullanıcının kestiği karpuz sayısı
    int kacirilan_karpuz_sayisi = 0;   // Kullanıcının kaçırdığı karpuz sayısı
    int kalanSure = 30;                // Geriye kalan süre

    int enb_skor;                      // En yüksek skor (okunan)
    QString skor_mesaj;               // Bilgilendirme mesajı
    int en_ust_skor;                  // Oyundaki en üst skor
};

#endif // MAINWINDOW_H
