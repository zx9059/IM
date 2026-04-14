#include <QApplication>
#include "ChatClient.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 实例化QWidget客户端
    ChatClient client;
    client.show();

    return a.exec();
}
