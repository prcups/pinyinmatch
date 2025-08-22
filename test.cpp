#include "pinyinmatch.h"
#include <QDebug>

int main()
{
    PinyinMatch matcher;
    qDebug() << matcher.MatchStr(QString("珠颈斑鸠"), QString("珠jbanji"));
    return 0;
}

