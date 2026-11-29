
#include "dialog.h"
#include "ui_dialog.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QRandomGenerator>

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    this->showMaximized(); // Pencereyi tam ekran yapar

    sure = 30;             // Oyun suresi baslangic degeri
    kesilen = 0;           // Kesilen karpuz sayisi baslangic
    kacirilan = 0;         // Kacirilan karpuz sayisi baslangic
    etiketleriGuncelle();  // UI uzerindeki degerleri gunceller

    konumlariYukle();      // Karpuzlarin cikacagi konumlari dosyadan yukler

    oyunZamanlayici = new QTimer(this);     // Oyun suresi sayaci
    connect(oyunZamanlayici, &QTimer::timeout, this, &Dialog::zamaniGuncelle);
    oyunZamanlayici->start(1000);           // Her 1 saniyede bir sureyi azaltir

    ureticiZamanlayici = new QTimer(this);  // Karpuz uretim timeri
    connect(ureticiZamanlayici, &QTimer::timeout, this, &Dialog::karpuzUret);
    ureticiZamanlayici->start(800);         // Her 800 ms'de karpuz uretir

    hareketZamanlayici = new QTimer(this);  // Karpuz hareket timeri
    connect(hareketZamanlayici, &QTimer::timeout, this, &Dialog::karpuzlariHareketEttir);
    hareketZamanlayici->start(30);          // Karpuzlari surekli asagi hareket ettirir
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::konumlariYukle()
{
    QFile dosya("konumlar.txt");

    if (dosya.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream okuyucu(&dosya);                     // Dosya okuyucu

        while (!okuyucu.atEnd()) {
            QString satir = okuyucu.readLine();          // Satir oku
            QStringList koordinatlar = satir.split(" "); // Bosluga gore ayiriyor

            if (koordinatlar.size() == 2) {
                konumlar.append(QPoint(koordinatlar[0].toInt(),
                                       koordinatlar[1].toInt())); // Listeye ekle
            }
        }
        dosya.close(); // Dosyayı kapat
    }
}

void Dialog::etiketleriGuncelle()
{
    ui->labelSureValue->setText(QString::number(sure));             // Sureyi ekrana yaz
    ui->labelKesilenValue->setText(QString::number(kesilen));       // Kesilen sayisi
    ui->labelKacirilanValue->setText(QString::number(kacirilan));   // Kacirilan sayisi
}

void Dialog::zamaniGuncelle()
{
    if (sure > 0) {
        sure--;                  // Sureyi azalt
        etiketleriGuncelle();    // UI guncelle
    } else {
        oyunuBitir();            // Sure bittiyse oyunu bitir
    }
}

void Dialog::karpuzUret()
{
    if (konumlar.isEmpty() || sure <= 0) return;

    int rastgeleIndeks = QRandomGenerator::global()->bounded(konumlar.size());
    QPoint konum = konumlar[rastgeleIndeks];       // Rastgele konum sec
    QLabel *karpuz = new QLabel(this);             // Yeni karpuz label

    karpuz->setPixmap(QPixmap(":/resimler/resimler/1.png").scaled(50, 50, Qt::KeepAspectRatio)); // Gorsel ata
    karpuz->setGeometry(konum.x(), 100, 50, 50);   // Baslangic konumu
    karpuz->show();                                // Goster
    karpuz->raise();                               // Uste getir

    aktifKarpuzlar.append(karpuz);                 // Listeye ekle
}

void Dialog::mousePressEvent(QMouseEvent *event)
{
    if (sure <= 0) return; // Oyun bittiyse tiklama yok

    for (int i = 0; i < aktifKarpuzlar.size(); ++i) {
        QLabel *karpuz = aktifKarpuzlar[i];

        if (karpuz->geometry().contains(event->pos())) { // Tiklama kontrolu
            kesilen++;              // Skor artir
            etiketleriGuncelle();   // UI guncelle

            karpuz->setPixmap(QPixmap(":/resimler/resimler/2.png").scaled(50, 50, Qt::KeepAspectRatio)); // Kesilmis hali
            aktifKarpuzlar.removeAt(i);                              // Listeden cikar
            QTimer::singleShot(3000, karpuz, &QLabel::deleteLater);  // 3 saniye sonra sil
            break;
        }
    }
}

void Dialog::karpuzlariHareketEttir()
{
    for (int i = 0; i < aktifKarpuzlar.size(); ++i) {
        QLabel *karpuz = aktifKarpuzlar[i];

        karpuz->move(karpuz->x(), karpuz->y() + dusmeHizi);  // Asagi hareket

        if (karpuz->y() > this->height()) {                  // Ekrandan ciktiysa
            kacirilan++;                                     // Kacirilan artir
            etiketleriGuncelle();                            // UI guncelle

            aktifKarpuzlar.removeAt(i);                      // Listeden cikar
            karpuz->deleteLater();                           // Sil
            i--;                                             // index düzelt
        }
    }
}

void Dialog::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);

    if (ui->labelArkaPlan) {
        ui->labelArkaPlan->setGeometry(0, 100, this->width(), this->height() - 100); // Arka plan ayari
    }

    if (ui->labelKesilenText && ui->labelKesilenValue &&
        ui->labelKacirilanText && ui->labelKacirilanValue) {

        ui->labelKesilenText->move(this->width() - 300, ui->labelKesilenText->y());
        ui->labelKesilenValue->move(this->width() - 75, ui->labelKesilenValue->y());

        ui->labelKacirilanText->move(this->width() - 300, ui->labelKacirilanText->y());
        ui->labelKacirilanValue->move(this->width() - 70, ui->labelKacirilanValue->y());
    }
}

void Dialog::oyunuBitir()
{
    oyunZamanlayici->stop();                           // Oyun Timeri durdur
    ureticiZamanlayici->stop();                        // Uretme Timeri durdur
    if(hareketZamanlayici) hareketZamanlayici->stop(); // Hareketi durdur

    int eskiMaksimumSkor = 0; // Eski skor degiskeni
    QFile okumaDosyasi("skorlar.txt");

    if (okumaDosyasi.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream okuyucu(&okumaDosyasi);
        QString maksMetin = okuyucu.readLine();
        eskiMaksimumSkor = maksMetin.toInt(); // Eski skor oku
        okumaDosyasi.close();
    }

    QString mesaj;

    if (kesilen > eskiMaksimumSkor) {
        mesaj = "Oyun Bitti! Tebrikler Maksimum Skor Sizde!\n";

        QFile yazmaDosyasi("skorlar.txt");

        if (yazmaDosyasi.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream yazici(&yazmaDosyasi);
            yazici << kesilen; // Yeni skor yaz
            yazmaDosyasi.close();
        }
    } else {
        mesaj = "Oyun Bitti! Maksimum Skoru Geçemediniz!\n";
    }

    mesaj += "Kesilen Karpuz Sayısı: " + QString::number(kesilen) + "\n";
    mesaj += "Kaçırılan Karpuz Sayısı: " + QString::number(kacirilan) + "\n";
    mesaj += "Maximum Skor: " + QString::number(eskiMaksimumSkor);

    QMessageBox::information(this, "Bilgi!", mesaj);
}
