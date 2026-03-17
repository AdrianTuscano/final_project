#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <iostream>
#include <wiringPi.h>
#include <softPwm.h>
#include <unistd.h>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    wiringPiSetupGpio();
    pinMode(26, OUTPUT);
    pinMode(18, OUTPUT);
    softPwmCreate(18,0,99);
    pinMode(23, OUTPUT);
    softPwmCreate(23,0,99);
    pinMode(24,OUTPUT);
    softPwmCreate(24,0,99);


// since I am using polling instead of interrupt I am just making a timer here
    pinMode(21,INPUT);
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &::MainWindow::check_button);
    timer->start(50);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_lightButton_clicked()
{
    if(light>0){
        digitalWrite(26,HIGH);
    }
    else{
        digitalWrite(26,LOW);
    }

    light *= -1;
    std::cout << "light:"<< std::to_string(light) << std::endl;



}

void MainWindow::on_redSlider_valueChanged(int v)
{
    std::cout << "red:" << std::to_string(v) << std::endl;
    softPwmWrite(18,v);
}

void MainWindow::on_greenSlider_valueChanged(int v)
{
    std::cout << "green:" << std::to_string(v) << std::endl;
    softPwmWrite(23,v);
}

void MainWindow::on_blueSlider_valueChanged(int v)
{
    std::cout << "blue:" << std::to_string(v) << std::endl;
    softPwmWrite(24,v);
}

void MainWindow::check_button()
{
    if(digitalRead(21) == HIGH)
    {
        float now = millis();
        if(now - press > 300)
        {
            press = now;
            on_lightButton_clicked();
        }
    }
}
