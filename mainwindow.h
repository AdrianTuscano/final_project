#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_redSlider_valueChanged(int v);
    void on_greenSlider_valueChanged(int v);
    void on_blueSlider_valueChanged(int v);
    void on_lightButton_clicked();
    void check_button();

private:
    Ui::MainWindow *ui;
    int red = 0;
    int green = 0;
    int blue = 0;
    int light = 1;
    QTimer *timer;
    float press = 0.0;
};
#endif // MAINWINDOW_H
