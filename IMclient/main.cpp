#include "logindia.h"

#include <QApplication>
#include"kernel.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    LoginDia w;
//    w.show();
    //定义核心管理类的对象
    Kernel kernel;


    return a.exec();
}
