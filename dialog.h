
#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QTimer>
#include <QLabel>
#include <QList>
#include <QPoint>
#include <QMouseEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

protected:
    void mousePressEvent(QMouseEvent *event) override;        // Fare tiklamasi yakalanir (oyunda karpuz kesmek icin)
    void resizeEvent(QResizeEvent *event) override;           // Pencere boyutu degistiginde cagrilir

private slots:
    void zamaniGuncelle();          // Oyun suresini guncelleyen slot (timer ile calisir)
    void karpuzUret();              // Yeni karpuz uretmek icin kullanilir
    void karpuzlariHareketEttir();  // Ekrandaki karpuzlari asagi hareket ettirir

private:
    Ui::Dialog *ui;

    QTimer *oyunZamanlayici;       // Ana oyun zamanlayicisi
    QTimer *ureticiZamanlayici;    // Karpuz uretme zamanlayicisi
    QTimer *hareketZamanlayici;    // Karpuzlarin hareketi icin zamanlayici
    int dusmeHizi = 5;             // Karpuzlarin dusme hizi
    int sure;                      // Kalan sure
    int kesilen;                   // Kesilen karpuz sayisi
    int kacirilan;                 // Kacirilan (yere dusen) karpuz sayisi
    QList<QPoint> konumlar;        // Karpuzlarin uretilecegi konumlar listesi
    QList<QLabel*> aktifKarpuzlar; // Ekranda aktif olan karpuz label'lari
    void konumlariYukle();         // Konumlari dosyadan yukler
    void oyunuBitir();             // Oyun bitis islemleri
    void etiketleriGuncelle();     // Arayuzdeki label guncellemeleri
};

#endif // DIALOG_H
