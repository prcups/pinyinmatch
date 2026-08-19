#include "pinyinmatch.h"

#include <QCoreApplication>
#include <QDebug>

#include <array>

struct MatchCase
{
    QString hanzi;
    QString input;
    bool expected;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    PinyinMatch matcher;
    bool failed = false;

    const QStringList heavyPinyins =
            matcher.GetPinyins(QStringLiteral("重").front());
    if (!heavyPinyins.contains(QStringLiteral("chong"))
            || !heavyPinyins.contains(QStringLiteral("zhong")))
    {
        qCritical() << "GetPinyins failed for 重:" << heavyPinyins;
        failed = true;
    }

    const std::array<MatchCase, 10> cases = {{
        {QStringLiteral("珠颈斑鸠"), QStringLiteral("珠jbanji"), true},
        {QStringLiteral("珠颈斑鸠"), QStringLiteral("zjbj"), true},
        {QStringLiteral("珠颈斑鸠"), QStringLiteral("zhujingbanjiu"), true},
        {QStringLiteral("重庆"), QStringLiteral("chongqing"), true},
        {QStringLiteral("重庆"), QStringLiteral("zhongqing"), true},
        {QStringLiteral("音乐"), QStringLiteral("yinyue"), true},
        {QStringLiteral("珠颈斑鸠"), QStringLiteral("x"), false},
        {QStringLiteral("abc"), QStringLiteral("abc"), true},
        {QString(), QString(), true},
        {QString(), QStringLiteral("zhu"), false},
    }};

    for (const auto &testCase : cases)
    {
        const bool actual = matcher.MatchStr(testCase.hanzi, testCase.input);
        if (actual != testCase.expected)
        {
            qCritical() << "MatchStr failed for" << testCase.hanzi << testCase.input
                        << "expected" << testCase.expected << "but got" << actual;
            failed = true;
        }
    }

    return failed ? 1 : 0;
}
