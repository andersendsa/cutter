#include "TestEnv.h"
#include "common/Configuration.h"
#include "widgets/HexWidget.h"

#include <QAction>
#include <QMenu>
#include <QScopeGuard>
#include <QTest>

class TestHexOptions : public QObject
{
    Q_OBJECT

private slots:
    void pairingIsGlobalAndRowSizeIsLocal();
};

void TestHexOptions::pairingIsGlobalAndRowSizeIsLocal()
{
    const bool originalPairs = Core()->getConfigb("hex.pairs");
    const auto restore = qScopeGuard([originalPairs]() {
        Core()->setConfig("hex.pairs", originalPairs);
        emit Config()->hexOptionsChanged();
    });
    Core()->setConfig("hex.pairs", false);

    HexWidget first;
    HexWidget second;
    first.setFixedLineSize(8);
    second.setFixedLineSize(16);

    auto findAction = [](QObject &parent, const QString &text) -> QAction * {
        for (QAction *action : parent.findChildren<QAction *>()) {
            if (action->text() == text) {
                return action;
            }
        }
        return nullptr;
    };
    QAction *firstPairs = findAction(first, "Bytes as pairs");
    QAction *secondPairs = findAction(second, "Bytes as pairs");
    auto findRowMenu = [](HexWidget &widget) -> QMenu * {
        for (QMenu *menu : widget.findChildren<QMenu *>()) {
            if (menu->title() == "Bytes per row") {
                return menu;
            }
        }
        return nullptr;
    };
    QMenu *firstRows = findRowMenu(first);
    QMenu *secondRows = findRowMenu(second);
    QVERIFY(firstRows && secondRows);
    QAction *firstRow = findAction(*firstRows, "8");
    QAction *secondRow = findAction(*secondRows, "16");
    QAction *singleByteRow = findAction(*secondRows, "1");
    QVERIFY(firstPairs && secondPairs && firstRow && secondRow && singleByteRow);
    QVERIFY(firstRow->isChecked());
    QVERIFY(secondRow->isChecked());

    firstPairs->trigger();
    QVERIFY(Core()->getConfigb("hex.pairs"));
    QVERIFY(secondPairs->isChecked());
    QVERIFY(firstRow->isChecked());
    QVERIFY(secondRow->isChecked());

    singleByteRow->trigger();
    QVERIFY(singleByteRow->isChecked());
    QVERIFY(firstRow->isChecked());
    QVERIFY(!secondPairs->isEnabled());
    QVERIFY(Core()->getConfigb("hex.pairs"));

    secondRow->trigger();
    QVERIFY(secondRow->isChecked());
    QVERIFY(secondPairs->isEnabled());
    secondPairs->trigger();
    QVERIFY(!Core()->getConfigb("hex.pairs"));
    QVERIFY(!firstPairs->isChecked());
}

CUTTER_CORE_TEST_MAIN(TestHexOptions)
#include "test_HexOptions.moc"
