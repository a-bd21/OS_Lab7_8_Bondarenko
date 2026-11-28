#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QDateTimeEdit>
#include <QLabel>
#include <QTimer>

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void updateCountdown();
    void onDateTimeChanged(const QDateTime &dt);

private:
    QDateTimeEdit *dateTimeEdit;
    QLabel *countdownLabel;
    QLabel *statusLabel;
    QTimer *timer;
    bool messageShown;
};

#endif
