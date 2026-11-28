#include "mainwindow.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QDateTime>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent), messageShown(false) {
    setWindowTitle("Таймер зворотного відліку — Bondarenko (Варіант 3)");
    resize(440, 200);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *titleLabel = new QLabel("Оберіть цільову дату та час:", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(11);
    titleLabel->setFont(titleFont);

    dateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime().addSecs(15), this);
    dateTimeEdit->setDisplayFormat("dd.MM.yyyy HH:mm:ss");
    dateTimeEdit->setCalendarPopup(true);

    countdownLabel = new QLabel(this);
    QFont countFont = countdownLabel->font();
    countFont.setPointSize(13);
    countFont.setBold(true);
    countdownLabel->setFont(countFont);
    countdownLabel->setAlignment(Qt::AlignCenter);

    statusLabel = new QLabel("Відлік триває...", this);
    statusLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(titleLabel);
    layout->addWidget(dateTimeEdit);
    layout->addWidget(countdownLabel);
    layout->addWidget(statusLabel);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateCountdown);
    connect(dateTimeEdit, &QDateTimeEdit::dateTimeChanged, this, &MainWindow::onDateTimeChanged);

    timer->start(1000);
    updateCountdown();
}

void MainWindow::onDateTimeChanged(const QDateTime &dt) {
    if (QDateTime::currentDateTime().secsTo(dt) > 0) {
        messageShown = false;
        statusLabel->setText("Відлік триває...");
    }
    updateCountdown();
}

void MainWindow::updateCountdown() {
    QDateTime now = QDateTime::currentDateTime();
    QDateTime target = dateTimeEdit->dateTime();
    qint64 totalSeconds = now.secsTo(target);

    if (totalSeconds <= 0) {
        countdownLabel->setText("Залишилось: 0 дн. 0 год. 0 хв. 0 сек.");
        statusLabel->setText("Задану дату досягнуто!");
        if (!messageShown) {
            messageShown = true;
            QMessageBox::information(this, "Повідомлення", "Обрана дата та час настали!");
        }
        return;
    }

    qint64 days = totalSeconds / 86400;
    qint64 hours = (totalSeconds % 86400) / 3600;
    qint64 minutes = (totalSeconds % 3600) / 60;
    qint64 seconds = totalSeconds % 60;

    countdownLabel->setText(
        QString("Залишилось: %1 дн. %2 год. %3 хв. %4 сек.")
            .arg(days)
            .arg(hours)
            .arg(minutes)
            .arg(seconds)
    );
}
